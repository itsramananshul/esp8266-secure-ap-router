/*
 * ESP8266 Secure AP + NAT Router with Web Configuration Portal
 *
 * Joins an upstream network (open or secured) on the station interface and
 * re-broadcasts it as your own WPA2-protected SSID, routing traffic between
 * the two with lwIP NAPT. Everything is configurable from a web page served
 * on the AP interface.
 *
 * Build: esp8266:esp8266:nodemcuv2 with lwIP variant "v2 Higher Bandwidth"
 *        (ip=hb2f). NAPT is compiled out of the "no features" variants.
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <DNSServer.h>
#include <LittleFS.h>
#include <Updater.h>
#include <user_interface.h>
#include <lwip/napt.h>
#include <lwip/dns.h>

#include "webui.h"

#define CFG_PATH    "/config.bin"
#define CFG_MAGIC   0x52545238UL
#define CFG_VERSION 1

/* ------------------------------------------------------------------ config */

struct Config {
  uint32_t magic;
  uint16_t version;

  char     apSsid[33];
  char     apPass[65];
  uint8_t  apChannel;
  uint8_t  apHidden;
  uint8_t  apMaxConn;
  uint8_t  apOpen;
  uint32_t apIp, apGw, apMask;

  uint8_t  staEnabled;
  char     staSsid[33];
  char     staPass[65];
  uint8_t  staDhcp;
  uint32_t staIp, staGw, staMask, staDns;

  uint8_t  naptEnabled;
  uint16_t naptEntries;
  uint16_t naptPorts;

  char     hostname[33];
  uint8_t  cpu160;
  uint8_t  phyMode;    /* 1=B 2=G 3=N */
  uint8_t  txPowerQ;   /* quarter-dBm, 0..82 */
  uint8_t  sleepMode;  /* 0=none 1=light 2=modem */
  uint8_t  mdnsEnabled;
  uint8_t  portalEnabled;

  uint8_t  authEnabled;
  char     adminUser[33];
  char     adminPass[33];

  uint32_t crc;
};

static Config           cfg;
static ESP8266WebServer server(80);
static DNSServer        dnsServer;

static bool          naptReady   = false;
static String        naptMsg     = "disabled";
static uint8_t       pendingAct  = 0;   /* 1=wifi 2=reboot 3=factory */
static unsigned long pendingAt   = 0;
static bool          lastStaUp   = false;

/* ----------------------------------------------------------------- helpers */

static uint32_t crc32(const uint8_t *d, size_t n) {
  uint32_t c = 0xFFFFFFFFUL;
  while (n--) {
    c ^= *d++;
    for (uint8_t k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320UL & (-(int32_t)(c & 1)));
  }
  return ~c;
}

static void setStr(char *dst, size_t cap, const String &s) {
  strncpy(dst, s.c_str(), cap - 1);
  dst[cap - 1] = 0;
}

static uint32_t ip4(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
  return (uint32_t)IPAddress(a, b, c, d);
}

static uint32_t strToIp(const String &s, uint32_t fallback) {
  IPAddress a;
  return a.fromString(s) ? (uint32_t)a : fallback;
}

static String ipToStr(uint32_t v) { return IPAddress(v).toString(); }

static String jesc(const char *s) {
  String o;
  for (const char *p = s; *p; ++p) {
    char c = *p;
    if (c == '"' || c == 92) { o += (char)92; o += c; }
    else if (c == 10)        { o += (char)92; o += 'n'; }
    else if ((uint8_t)c < 32) { char b[8]; snprintf(b, sizeof(b), "\\u%04x", c); o += b; }
    else                      { o += c; }
  }
  return o;
}

static String macToStr(const uint8_t *m) {
  char b[18];
  snprintf(b, sizeof(b), "%02X:%02X:%02X:%02X:%02X:%02X", m[0], m[1], m[2], m[3], m[4], m[5]);
  return String(b);
}

/* ------------------------------------------------------------ config store */

static void setDefaults() {
  memset(&cfg, 0, sizeof(cfg));
  cfg.magic = CFG_MAGIC;
  cfg.version = CFG_VERSION;

  strcpy(cfg.apSsid, "ESP-Secure");
  strcpy(cfg.apPass, "changeme123");
  cfg.apChannel = 1;
  cfg.apHidden  = 0;
  cfg.apMaxConn = 4;
  cfg.apOpen    = 0;
  cfg.apIp   = ip4(192, 168, 4, 1);
  cfg.apGw   = ip4(192, 168, 4, 1);
  cfg.apMask = ip4(255, 255, 255, 0);

  cfg.staEnabled = 0;
  cfg.staDhcp    = 1;
  cfg.staIp   = ip4(192, 168, 1, 50);
  cfg.staGw   = ip4(192, 168, 1, 1);
  cfg.staMask = ip4(255, 255, 255, 0);
  cfg.staDns  = ip4(1, 1, 1, 1);

  cfg.naptEnabled = 1;
  cfg.naptEntries = 512;
  cfg.naptPorts   = 10;

  strcpy(cfg.hostname, "esp-router");
  cfg.cpu160        = 1;
  cfg.phyMode       = 3;
  cfg.txPowerQ      = 82;
  cfg.sleepMode     = 0;
  cfg.mdnsEnabled   = 1;
  cfg.portalEnabled = 0;

  cfg.authEnabled = 0;
  strcpy(cfg.adminUser, "admin");
  strcpy(cfg.adminPass, "admin");
}

static bool loadConfig() {
  if (!LittleFS.exists(CFG_PATH)) return false;
  File f = LittleFS.open(CFG_PATH, "r");
  if (!f) return false;
  Config tmp;
  size_t n = f.read((uint8_t *)&tmp, sizeof(tmp));
  f.close();
  if (n != sizeof(tmp)) return false;
  if (tmp.magic != CFG_MAGIC || tmp.version != CFG_VERSION) return false;
  uint32_t want = tmp.crc;
  tmp.crc = 0;
  if (crc32((const uint8_t *)&tmp, sizeof(tmp)) != want) return false;
  memcpy(&cfg, &tmp, sizeof(cfg));
  cfg.crc = want;
  return true;
}

static bool saveConfig() {
  cfg.magic = CFG_MAGIC;
  cfg.version = CFG_VERSION;
  cfg.crc = 0;
  cfg.crc = crc32((const uint8_t *)&cfg, sizeof(cfg));
  File f = LittleFS.open(CFG_PATH, "w");
  if (!f) return false;
  size_t n = f.write((const uint8_t *)&cfg, sizeof(cfg));
  f.close();
  return n == sizeof(cfg);
}

/* -------------------------------------------------------------- radio/wifi */

static void applyRadio() {
  WiFi.setSleepMode(cfg.sleepMode == 1 ? WIFI_LIGHT_SLEEP
                  : cfg.sleepMode == 2 ? WIFI_MODEM_SLEEP
                                       : WIFI_NONE_SLEEP);
  WiFi.setPhyMode(cfg.phyMode == 1 ? WIFI_PHY_MODE_11B
                : cfg.phyMode == 2 ? WIFI_PHY_MODE_11G
                                   : WIFI_PHY_MODE_11N);
  WiFi.setOutputPower(cfg.txPowerQ / 4.0f);
  system_update_cpu_freq(cfg.cpu160 ? 160 : 80);
}

static void startSTA() {
  if (!cfg.staEnabled || cfg.staSsid[0] == 0) return;
  if (cfg.staDhcp) {
    WiFi.config(IPAddress(0U), IPAddress(0U), IPAddress(0U));
  } else {
    WiFi.config(IPAddress(cfg.staIp), IPAddress(cfg.staGw),
                IPAddress(cfg.staMask), IPAddress(cfg.staDns));
  }
  WiFi.begin(cfg.staSsid, cfg.staPass[0] ? cfg.staPass : nullptr);
}

static void startAP() {
  /* Hand clients a usable resolver: upstream DNS when we have one, else us. */
  IPAddress dns = (WiFi.status() == WL_CONNECTED && WiFi.dnsIP(0).isSet())
                      ? WiFi.dnsIP(0)
                      : IPAddress(cfg.apIp);
  WiFi.softAPDhcpServer().setDns(dns);

  WiFi.softAPConfig(IPAddress(cfg.apIp), IPAddress(cfg.apGw), IPAddress(cfg.apMask));
  if (cfg.apOpen) {
    WiFi.softAP(cfg.apSsid, nullptr, cfg.apChannel, cfg.apHidden, cfg.apMaxConn);
  } else {
    WiFi.softAP(cfg.apSsid, cfg.apPass, cfg.apChannel, cfg.apHidden, cfg.apMaxConn);
  }
}

static void setupNapt() {
#if LWIP_FEATURES && !LWIP_IPV6
  if (!cfg.naptEnabled) { naptMsg = F("disabled"); return; }
  err_t r = ip_napt_init(cfg.naptEntries, cfg.naptPorts);
  if (r == ERR_OK) {
    r = ip_napt_enable_no(SOFTAP_IF, 1);
    if (r == ERR_OK) { naptReady = true; naptMsg = F("active"); return; }
  }
  naptMsg = String(F("init failed, err ")) + (int)r + F(" (try fewer entries)");
#else
  naptMsg = F("unsupported build - needs lwIP v2 with features");
#endif
}

static void bringUpWiFi() {
  applyRadio();
  WiFi.persistent(false);
  WiFi.mode(cfg.staEnabled ? WIFI_AP_STA : WIFI_AP);
  WiFi.hostname(cfg.hostname);

  if (cfg.staEnabled) {
    startSTA();
    unsigned long t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) {
      delay(100);
      yield();
    }
  }
  startAP();
  lastStaUp = (WiFi.status() == WL_CONNECTED);
}

/* ------------------------------------------------------------ http helpers */

static bool guard() {
  if (!cfg.authEnabled) return true;
  if (server.authenticate(cfg.adminUser, cfg.adminPass)) return true;
  server.requestAuthentication();
  return false;
}

static void sendJson(int code, const String &body) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json", body);
}

static void ok(const String &msg, bool reboot = false) {
  sendJson(200, String(F("{\"ok\":true,\"msg\":\"")) + jesc(msg.c_str()) +
                    F("\",\"reboot\":") + (reboot ? F("true") : F("false")) + F("}"));
}

static void fail(const String &msg) {
  sendJson(400, String(F("{\"ok\":false,\"msg\":\"")) + jesc(msg.c_str()) + F("\"}"));
}

static void defer(uint8_t act, unsigned long ms) {
  pendingAct = act;
  pendingAt  = millis() + ms;
}

/* --------------------------------------------------------------- endpoints */

static void handleRoot() {
  if (!guard()) return;
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html", INDEX_HTML);
}

static void handleStatus() {
  if (!guard()) return;
  bool up = (WiFi.status() == WL_CONNECTED);
  String j = "{";
  j += F("\"uptime\":");     j += String(millis() / 1000);
  j += F(",\"heap\":");      j += String(ESP.getFreeHeap());
  j += F(",\"frag\":");      j += String(ESP.getHeapFragmentation());
  j += F(",\"maxblock\":");  j += String(ESP.getMaxFreeBlockSize());
  j += F(",\"cpu\":");       j += String(ESP.getCpuFreqMHz());
  j += F(",\"chipid\":\"");  j += String(ESP.getChipId(), HEX);
  j += F("\",\"flash\":");   j += String(ESP.getFlashChipRealSize());
  j += F(",\"sketch\":");    j += String(ESP.getSketchSize());
  j += F(",\"freesketch\":");j += String(ESP.getFreeSketchSpace());
  j += F(",\"sdk\":\"");     j += jesc(ESP.getSdkVersion());
  j += F("\",\"core\":\"");  j += jesc(ESP.getCoreVersion().c_str());
  j += F("\",\"reset\":\""); j += jesc(ESP.getResetReason().c_str());

  j += F("\",\"staUp\":");   j += up ? F("true") : F("false");
  j += F(",\"staStatus\":"); j += String((int)WiFi.status());
  j += F(",\"staSsid\":\""); j += jesc(WiFi.SSID().c_str());
  j += F("\",\"staIp\":\"");  j += WiFi.localIP().toString();
  j += F("\",\"staGw\":\"");  j += WiFi.gatewayIP().toString();
  j += F("\",\"staMask\":\"");j += WiFi.subnetMask().toString();
  j += F("\",\"staDns\":\""); j += WiFi.dnsIP(0).toString();
  j += F("\",\"staMac\":\""); j += WiFi.macAddress();
  j += F("\",\"rssi\":");     j += String(up ? WiFi.RSSI() : 0);
  j += F(",\"bssid\":\"");    j += up ? WiFi.BSSIDstr() : String("");
  j += F("\",\"channel\":");  j += String(WiFi.channel());

  j += F(",\"apIp\":\"");     j += WiFi.softAPIP().toString();
  j += F("\",\"apMac\":\"");  j += WiFi.softAPmacAddress();
  j += F("\",\"apSsid\":\""); j += jesc(cfg.apSsid);
  j += F("\",\"clients\":");  j += String(WiFi.softAPgetStationNum());

  j += F(",\"napt\":\"");     j += jesc(naptMsg.c_str());
  j += F("\",\"naptReady\":");j += naptReady ? F("true") : F("false");
  j += F("}");
  sendJson(200, j);
}

static void handleGetConfig() {
  if (!guard()) return;
  String j = "{";
  j += F("\"apSsid\":\"");   j += jesc(cfg.apSsid);
  j += F("\",\"apPass\":\"");j += jesc(cfg.apPass);
  j += F("\",\"apChannel\":");   j += String(cfg.apChannel);
  j += F(",\"apHidden\":");      j += String(cfg.apHidden);
  j += F(",\"apMaxConn\":");     j += String(cfg.apMaxConn);
  j += F(",\"apOpen\":");        j += String(cfg.apOpen);
  j += F(",\"apIp\":\"");        j += ipToStr(cfg.apIp);
  j += F("\",\"apGw\":\"");      j += ipToStr(cfg.apGw);
  j += F("\",\"apMask\":\"");    j += ipToStr(cfg.apMask);

  j += F("\",\"staEnabled\":");  j += String(cfg.staEnabled);
  j += F(",\"staSsid\":\"");     j += jesc(cfg.staSsid);
  j += F("\",\"staPass\":\"");   j += jesc(cfg.staPass);
  j += F("\",\"staDhcp\":");     j += String(cfg.staDhcp);
  j += F(",\"staIp\":\"");       j += ipToStr(cfg.staIp);
  j += F("\",\"staGw\":\"");     j += ipToStr(cfg.staGw);
  j += F("\",\"staMask\":\"");   j += ipToStr(cfg.staMask);
  j += F("\",\"staDns\":\"");    j += ipToStr(cfg.staDns);

  j += F("\",\"naptEnabled\":"); j += String(cfg.naptEnabled);
  j += F(",\"naptEntries\":");   j += String(cfg.naptEntries);
  j += F(",\"naptPorts\":");     j += String(cfg.naptPorts);

  j += F(",\"hostname\":\"");    j += jesc(cfg.hostname);
  j += F("\",\"cpu160\":");      j += String(cfg.cpu160);
  j += F(",\"phyMode\":");       j += String(cfg.phyMode);
  j += F(",\"txPowerQ\":");      j += String(cfg.txPowerQ);
  j += F(",\"sleepMode\":");     j += String(cfg.sleepMode);
  j += F(",\"mdnsEnabled\":");   j += String(cfg.mdnsEnabled);
  j += F(",\"portalEnabled\":"); j += String(cfg.portalEnabled);

  j += F(",\"authEnabled\":");   j += String(cfg.authEnabled);
  j += F(",\"adminUser\":\"");   j += jesc(cfg.adminUser);
  j += F("\"}");
  sendJson(200, j);
}

static void handleScan() {
  if (!guard()) return;
  int n = WiFi.scanNetworks(false, true);
  String j = "{\"nets\":[";
  for (int i = 0; i < n; i++) {
    if (i) j += ',';
    j += F("{\"ssid\":\"");   j += jesc(WiFi.SSID(i).c_str());
    j += F("\",\"rssi\":");   j += String(WiFi.RSSI(i));
    j += F(",\"ch\":");       j += String(WiFi.channel(i));
    j += F(",\"open\":");     j += (WiFi.encryptionType(i) == ENC_TYPE_NONE) ? F("true") : F("false");
    j += F(",\"bssid\":\"");  j += WiFi.BSSIDstr(i);
    j += F("\"}");
  }
  j += "]}";
  WiFi.scanDelete();
  sendJson(200, j);
}

static void handleClients() {
  if (!guard()) return;
  String j = "{\"clients\":[";
  struct station_info *si = wifi_softap_get_station_info();
  bool first = true;
  while (si != nullptr) {
    if (!first) j += ',';
    first = false;
    j += F("{\"mac\":\"");  j += macToStr(si->bssid);
    j += F("\",\"ip\":\""); j += IPAddress(si->ip.addr).toString();
    j += F("\"}");
    si = STAILQ_NEXT(si, next);
  }
  wifi_softap_free_station_info();
  j += "]}";
  sendJson(200, j);
}

static void handleApPost() {
  if (!guard()) return;
  String ssid = server.arg("apSsid");
  String pass = server.arg("apPass");
  bool   open = server.arg("apOpen") == "1";
  int    ch   = server.arg("apChannel").toInt();
  int    mc   = server.arg("apMaxConn").toInt();

  if (ssid.length() < 1 || ssid.length() > 32) { fail(F("AP SSID must be 1-32 characters")); return; }
  if (!open && (pass.length() < 8 || pass.length() > 64)) {
    fail(F("WPA2 password must be 8-64 characters")); return;
  }
  if (ch < 1 || ch > 13) { fail(F("Channel must be 1-13")); return; }
  if (mc < 1 || mc > 8)  { fail(F("Max clients must be 1-8")); return; }

  setStr(cfg.apSsid, sizeof(cfg.apSsid), ssid);
  setStr(cfg.apPass, sizeof(cfg.apPass), pass);
  cfg.apOpen    = open ? 1 : 0;
  cfg.apChannel = (uint8_t)ch;
  cfg.apMaxConn = (uint8_t)mc;
  cfg.apHidden  = server.arg("apHidden") == "1" ? 1 : 0;
  cfg.apIp   = strToIp(server.arg("apIp"),   cfg.apIp);
  cfg.apGw   = strToIp(server.arg("apGw"),   cfg.apGw);
  cfg.apMask = strToIp(server.arg("apMask"), cfg.apMask);

  if (!saveConfig()) { fail(F("Could not write config to flash")); return; }
  ok(F("Access point saved. Restarting radio - rejoin using the new SSID/password."));
  defer(1, 1200);
}

static void handleStaPost() {
  if (!guard()) return;
  String ssid = server.arg("staSsid");
  if (server.arg("staEnabled") == "1" && ssid.length() < 1) {
    fail(F("Uplink SSID is required when the station is enabled")); return;
  }
  if (ssid.length() > 32) { fail(F("Uplink SSID too long")); return; }

  cfg.staEnabled = server.arg("staEnabled") == "1" ? 1 : 0;
  setStr(cfg.staSsid, sizeof(cfg.staSsid), ssid);
  setStr(cfg.staPass, sizeof(cfg.staPass), server.arg("staPass"));
  cfg.staDhcp = server.arg("staDhcp") == "1" ? 1 : 0;
  cfg.staIp   = strToIp(server.arg("staIp"),   cfg.staIp);
  cfg.staGw   = strToIp(server.arg("staGw"),   cfg.staGw);
  cfg.staMask = strToIp(server.arg("staMask"), cfg.staMask);
  cfg.staDns  = strToIp(server.arg("staDns"),  cfg.staDns);

  if (!saveConfig()) { fail(F("Could not write config to flash")); return; }
  ok(F("Uplink saved. Connecting - the AP follows the uplink channel, so you may drop briefly."));
  defer(1, 1200);
}

static void handleNatPost() {
  if (!guard()) return;
  int ent = server.arg("naptEntries").toInt();
  int prt = server.arg("naptPorts").toInt();
  if (ent < 64 || ent > 2048) { fail(F("NAT table must be 64-2048 entries")); return; }
  if (prt < 2  || prt > 64)   { fail(F("Port block must be 2-64")); return; }

  cfg.naptEnabled = server.arg("naptEnabled") == "1" ? 1 : 0;
  cfg.naptEntries = (uint16_t)ent;
  cfg.naptPorts   = (uint16_t)prt;
  if (!saveConfig()) { fail(F("Could not write config to flash")); return; }
  ok(F("NAT settings saved. Reboot required to resize the table."), true);
}

static void handleSystemPost() {
  if (!guard()) return;
  String hn = server.arg("hostname");
  if (hn.length() < 1 || hn.length() > 32) { fail(F("Hostname must be 1-32 characters")); return; }
  int tx = server.arg("txPowerQ").toInt();
  if (tx < 0 || tx > 82) { fail(F("TX power out of range")); return; }

  setStr(cfg.hostname, sizeof(cfg.hostname), hn);
  cfg.cpu160        = server.arg("cpu160") == "1" ? 1 : 0;
  cfg.phyMode       = (uint8_t)constrain(server.arg("phyMode").toInt(), 1, 3);
  cfg.txPowerQ      = (uint8_t)tx;
  cfg.sleepMode     = (uint8_t)constrain(server.arg("sleepMode").toInt(), 0, 2);
  cfg.mdnsEnabled   = server.arg("mdnsEnabled") == "1" ? 1 : 0;
  cfg.portalEnabled = server.arg("portalEnabled") == "1" ? 1 : 0;

  if (!saveConfig()) { fail(F("Could not write config to flash")); return; }
  ok(F("System settings saved. Reboot to apply all of them."), true);
}

static void handleAuthPost() {
  if (!guard()) return;
  bool en = server.arg("authEnabled") == "1";
  String u = server.arg("adminUser");
  String p = server.arg("adminPass");
  if (en) {
    if (u.length() < 1 || u.length() > 32) { fail(F("Username must be 1-32 characters")); return; }
    if (p.length() < 4 || p.length() > 32) { fail(F("Password must be 4-32 characters")); return; }
    setStr(cfg.adminUser, sizeof(cfg.adminUser), u);
    setStr(cfg.adminPass, sizeof(cfg.adminPass), p);
  }
  cfg.authEnabled = en ? 1 : 0;
  if (!saveConfig()) { fail(F("Could not write config to flash")); return; }
  ok(en ? F("Login enabled. Your browser will ask for credentials on the next request.")
        : F("Login disabled."));
}

static void handleReboot() {
  if (!guard()) return;
  ok(F("Rebooting."));
  defer(2, 600);
}

static void handleFactory() {
  if (!guard()) return;
  ok(F("Factory reset - reverting to defaults and rebooting."));
  defer(3, 800);
}

static void handleNotFound() {
  if (cfg.portalEnabled) {
    server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString(), true);
    server.send(302, "text/plain", "");
    return;
  }
  server.send(404, "text/plain", "Not found");
}

static void setupOta() {
  server.on("/update", HTTP_POST,
    []() {
      server.sendHeader("Connection", "close");
      bool bad = Update.hasError();
      server.send(200, "application/json",
                  bad ? "{\"ok\":false,\"msg\":\"Update failed\"}"
                      : "{\"ok\":true,\"msg\":\"Firmware written. Rebooting.\"}");
      delay(400);
      ESP.restart();
    },
    []() {
      if (cfg.authEnabled && !server.authenticate(cfg.adminUser, cfg.adminPass)) return;
      HTTPUpload &up = server.upload();
      if (up.status == UPLOAD_FILE_START) {
        WiFiUDP::stopAll();
        uint32_t space = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
        Update.begin(space);
      } else if (up.status == UPLOAD_FILE_WRITE) {
        Update.write(up.buf, up.currentSize);
      } else if (up.status == UPLOAD_FILE_END) {
        Update.end(true);
      }
      yield();
    });
}

/* -------------------------------------------------------------- setup/loop */

void setup() {
  Serial.begin(115200);
  delay(50);
  Serial.println(F("\n\n=== ESP8266 Secure AP + NAT Router ==="));

  if (!LittleFS.begin()) {
    Serial.println(F("LittleFS mount failed - formatting"));
    LittleFS.format();
    LittleFS.begin();
  }
  if (!loadConfig()) {
    Serial.println(F("No valid config - loading defaults"));
    setDefaults();
    saveConfig();
  }

  bringUpWiFi();
  setupNapt();

  Serial.printf("AP  : %s @ %s\n", cfg.apSsid, WiFi.softAPIP().toString().c_str());
  Serial.printf("STA : %s\n", WiFi.status() == WL_CONNECTED
                                  ? WiFi.localIP().toString().c_str() : "not connected");
  Serial.printf("NAT : %s\n", naptMsg.c_str());
  Serial.printf("Heap: %u\n", ESP.getFreeHeap());

  if (cfg.mdnsEnabled && MDNS.begin(cfg.hostname)) {
    MDNS.addService("http", "tcp", 80);
    Serial.printf("mDNS: http://%s.local\n", cfg.hostname);
  }
  if (cfg.portalEnabled) {
    dnsServer.setErrorReplyCode(DNSReplyCode::NoError);
    dnsServer.start(53, "*", WiFi.softAPIP());
  }

  server.on("/",             HTTP_GET,  handleRoot);
  server.on("/api/status",   HTTP_GET,  handleStatus);
  server.on("/api/config",   HTTP_GET,  handleGetConfig);
  server.on("/api/scan",     HTTP_GET,  handleScan);
  server.on("/api/clients",  HTTP_GET,  handleClients);
  server.on("/api/ap",       HTTP_POST, handleApPost);
  server.on("/api/sta",      HTTP_POST, handleStaPost);
  server.on("/api/nat",      HTTP_POST, handleNatPost);
  server.on("/api/system",   HTTP_POST, handleSystemPost);
  server.on("/api/auth",     HTTP_POST, handleAuthPost);
  server.on("/api/reboot",   HTTP_POST, handleReboot);
  server.on("/api/factory",  HTTP_POST, handleFactory);
  setupOta();
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println(F("Web portal ready on port 80"));
}

void loop() {
  server.handleClient();
  if (cfg.portalEnabled) dnsServer.processNextRequest();
  if (cfg.mdnsEnabled)   MDNS.update();

  /* Refresh the DHCP-advertised resolver when the uplink comes up. */
  bool up = (WiFi.status() == WL_CONNECTED);
  if (up != lastStaUp) {
    lastStaUp = up;
    if (up && WiFi.dnsIP(0).isSet()) WiFi.softAPDhcpServer().setDns(WiFi.dnsIP(0));
  }

  if (pendingAct && (long)(millis() - pendingAt) >= 0) {
    uint8_t act = pendingAct;
    pendingAct = 0;
    if (act == 1) {
      WiFi.softAPdisconnect(false);
      WiFi.disconnect(false);
      delay(100);
      bringUpWiFi();
    } else if (act == 2) {
      ESP.restart();
    } else if (act == 3) {
      LittleFS.remove(CFG_PATH);
      setDefaults();
      saveConfig();
      delay(200);
      ESP.restart();
    }
  }
}
