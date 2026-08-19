# ESP8266 Secure AP & NAT Router

Turn a $3 ESP8266 into a small Wi-Fi router with a real web configuration portal.

It joins an existing network (open or secured) on its station interface and rebroadcasts it
as your own WPA2-protected SSID, routing traffic between the two with lwIP NAPT. Everything
is configured from a browser — no recompiling to change a setting.

![Status page](docs/images/status.png)

---

## Contents

- [What it does](#what-it-does)
- [Read this before you rely on it](#read-this-before-you-rely-on-it)
- [Hardware](#hardware)
- [Flashing](#flashing)
- [First run](#first-run)
- [The web portal](#the-web-portal)
- [HTTP API](#http-api)
- [How it works](#how-it-works)
- [Performance and limits](#performance-and-limits)
- [Troubleshooting](#troubleshooting)
- [License](#license)

---

## What it does

The module has two sides, and nearly all confusion about this project comes from mixing
them up:

| Side | Role | Analogy |
|---|---|---|
| **Station (uplink)** | The existing network the module *joins* | The WAN cable going into a router |
| **Access point** | The new network the module *creates* | The Wi-Fi your devices connect to |

Between them sits NAT, which does the actual forwarding.

```
   your phone / laptop                    ESP8266                      existing network
  ┌──────────────────┐            ┌──────────────────────┐            ┌────────────────┐
  │                  │   WPA2     │  softAP   ┆   STA    │   joins    │                │
  │  192.168.4.100   │ ─────────► │ 192.168.  ┆ 100.69.  │ ─────────► │   the router   │
  │                  │            │    4.1    ┆  36.16   │            │                │
  └──────────────────┘            └───────────┴──────────┘            └────────────────┘
                                        └── lwIP NAPT ──┘
```

**Features**

- WPA2-PSK access point with configurable SSID, password, channel, client limit, hidden mode
- Station uplink with network scanner, DHCP or static addressing
- lwIP NAPT routing with a tunable translation table
- Web portal covering every setting, with plain-English explanations on each one
- Quick Setup wizard for first-time configuration
- Live status: uplink state, signal, connected clients, free heap, fragmentation, uptime
- Optional HTTP basic auth on the portal
- OTA firmware updates from the browser
- Settings persist in LittleFS with a CRC, so a corrupt write falls back to defaults instead
  of bricking the portal
- mDNS (`http://esp-router.local`) and an optional captive portal

---

## Read this before you rely on it

**The WPA2 password on your access point only encrypts the hop between your device and the
module.** Once traffic leaves the module toward the upstream network, it travels exactly as
it would have without the module — in the clear, if that network is open.

What you **do** get:

- A private address range for your devices
- Isolation from other clients on the upstream network
- Your real MAC addresses hidden behind the module's

What you **do not** get:

- Any protection from someone monitoring the upstream network

If end-to-end security on an untrusted network is your goal, you need a VPN tunnel. The
ESP8266 cannot run one — it has neither the RAM nor the crypto throughput. An ESP32 can run
[WireGuard-ESP32](https://github.com/ciniml/WireGuard-ESP32-Arduino), and a travel router
running OpenWrt does the job properly at real speeds.

Also worth knowing: sharing one connection to several devices this way violates the terms of
service of many public, campus, and hotel networks.

---

## Hardware

- Any ESP8266 board with at least **4 MB flash** — NodeMCU v2/v3, Wemos D1 Mini, etc.
- A USB-serial bridge, usually onboard (CP2102 or CH340)
- A power supply that can actually deliver ~300 mA peaks. Underpowered USB ports cause
  random reboots that look like firmware bugs.

2.4 GHz only. The ESP8266 radio physically cannot see or join 5 GHz networks.

---

## Flashing

### Critical build setting

NAPT is compiled **out** of the "no features" lwIP variants. If you build with the wrong one
the firmware runs fine but clients get no internet, and the Status page will say
`unsupported build`.

- **Arduino IDE:** Tools → lwIP Variant → **v2 Higher Bandwidth**
- **arduino-cli:** `ip=hb2f` in the FQBN

### With arduino-cli

```bash
arduino-cli config add board_manager.additional_urls https://arduino.esp8266.com/stable/package_esp8266com_index.json
arduino-cli core update-index
arduino-cli core install esp8266:esp8266

arduino-cli compile --upload \
  --fqbn "esp8266:esp8266:nodemcuv2:ip=hb2f,eesz=4M2M,xtal=160,baud=921600" \
  --port COM7 \
  esp8266-portal
```

Replace `COM7` with your port (`/dev/ttyUSB0` on Linux, `/dev/cu.SLAB_USBtoUART` on macOS).

### With the Arduino IDE

1. Add the ESP8266 board URL above under File → Preferences
2. Install **esp8266** via Boards Manager
3. Open `esp8266-portal/esp8266-portal.ino`
4. Set Board to **NodeMCU 1.0**, lwIP Variant to **v2 Higher Bandwidth**, CPU to **160 MHz**,
   Flash Size to **4MB (FS:2MB OTA:~1019KB)**
5. Upload

### Driver not showing a COM port?

A CP2102 with no driver appears in Device Manager as an error with **Code 28**. Install the
[Silicon Labs CP210x VCP driver](https://www.silabs.com/developer-tools/usb-to-uart-bridge-vcp-drivers).
CH340 boards need the [WCH driver](https://www.wch-ic.com/downloads/CH341SER_EXE.html).

See [docs/SETUP.md](docs/SETUP.md) for a full walkthrough from a bare machine.

---

## First run

Defaults on a fresh flash:

| | |
|---|---|
| Network name | `ESP-Secure` |
| Password | `changeme123` |
| Portal address | `http://192.168.4.1` (or `http://esp-router.local`) |
| Portal login | disabled |
| Uplink | disabled |

Join `ESP-Secure`, open `http://192.168.4.1`, and use the **Quick Setup** tab. It walks you
through picking the network to share and naming your own.

> Settings live in LittleFS, which a normal sketch upload does **not** erase. Reflashing keeps
> your configuration. Use the Factory reset button to actually clear it.

---

## The web portal

Layout follows the familiar router-admin shape: top tabs switch between Quick Setup / Basic /
Advanced, the sidebar switches pages, and status is presented as label/value cards.

Every setting carries a one-line explanation of what it does and what breaks if you change it.

### Quick Setup

![Quick Setup](docs/images/quick.png)

### Wireless

![Wireless settings](docs/images/wireless.png)

### NAT routing

![NAT settings](docs/images/nat.png)

### Built-in user guide

![User guide](docs/images/guide.png)

### Pages

| Page | What it covers |
|---|---|
| **Status** | Uplink state, signal, IP addressing, connected devices, free heap, fragmentation, uptime, chip and firmware info |
| **Internet** | Which existing network to join, its password, DHCP or static addressing, network scanner |
| **Wireless** | Your SSID, password, channel, client limit, hidden mode, open mode, AP subnet |
| **Clients** | Devices currently associated, with MAC and IP |
| **NAT Routing** | Enable/disable forwarding, translation table size, port block per host |
| **System** | Hostname, CPU 80/160 MHz, PHY mode b/g/n, TX power, sleep mode, mDNS, captive portal, reboot, factory reset |
| **Security** | HTTP basic auth on the portal itself |
| **Firmware** | OTA `.bin` upload |
| **User Guide** | Concepts, setup walkthrough, page reference, troubleshooting |

Full reference: [docs/WEB-UI.md](docs/WEB-UI.md)

---

## HTTP API

The portal is a static page driving a small JSON API. Every endpoint honours the optional
basic auth. Writes take `application/x-www-form-urlencoded` bodies.

| Method | Endpoint | Purpose |
|---|---|---|
| `GET` | `/` | The portal page |
| `GET` | `/api/status` | Live runtime state |
| `GET` | `/api/config` | Current stored configuration |
| `GET` | `/api/scan` | Scan for nearby 2.4 GHz networks (blocks ~2.5 s) |
| `GET` | `/api/clients` | Associated stations |
| `POST` | `/api/ap` | Access point settings |
| `POST` | `/api/sta` | Uplink settings |
| `POST` | `/api/nat` | NAT settings |
| `POST` | `/api/system` | System settings |
| `POST` | `/api/auth` | Portal credentials |
| `POST` | `/api/reboot` | Restart, keeping settings |
| `POST` | `/api/factory` | Erase settings and restart |
| `POST` | `/update` | OTA firmware upload (multipart) |

```bash
curl http://192.168.4.1/api/status
curl -X POST http://192.168.4.1/api/nat -d "naptEnabled=1&naptEntries=512&naptPorts=10"
```

Writes reply `{"ok":true,"msg":"...","reboot":false}`, or HTTP 400 with `ok:false` and a
reason if validation fails.

Full schemas: [docs/API.md](docs/API.md)

---

## How it works

**Configuration storage.** A packed struct is written to `/config.bin` on LittleFS with a
magic number, version, and CRC32. On boot, a failed check of any of the three falls back to
compiled-in defaults, so a torn write cannot lock you out of the portal.

**Bringing up the radios.** The station connects first (15 s timeout) so a real upstream DNS
server is available, then that resolver is handed to the softAP's DHCP server, then the AP
starts. The AP comes up regardless of whether the uplink succeeded — you can always reach the
portal to fix a wrong password.

**NAT.** `ip_napt_init()` allocates the translation table once at boot, then
`ip_napt_enable_no(SOFTAP_IF, 1)` turns on forwarding. Resizing the table requires a reboot
because the allocation happens once.

**Applying settings without locking yourself out.** Changing AP or uplink settings would drop
the HTTP connection mid-response. Instead the handler saves, replies immediately, and schedules
the radio restart ~1.2 s later, so the confirmation reaches your browser first.

**Serving the UI.** The page lives in PROGMEM and is streamed with `send_P`, so a ~48 KB page
costs flash rather than the ~30 KB of free heap.

---

## Performance and limits

Honest numbers, not marketing:

| | |
|---|---|
| Throughput | roughly **1–3 Mbps** at best, often less |
| Concurrent clients | 8 maximum, degrades noticeably past 3–4 |
| Free heap in service | ~30 KB with a 512-entry NAT table |
| Channel | forced to the uplink's channel — one radio, one channel |
| Bands | 2.4 GHz only |

The single radio time-shares between the AP and the station, which is the main throughput
ceiling. It is fine for IoT devices and light browsing; it is not a replacement for a real
router.

Raising the NAT table costs about 24 bytes of heap per entry. Push it too far and the module
runs out of memory and reboot-loops. If free heap drops below ~8 KB, lower it.

---

## Troubleshooting

| Symptom | Cause |
|---|---|
| Clients connect but have no internet | NAT disabled, uplink down, or captive portal left on — it deliberately breaks DNS |
| `unsupported build` on Status | Wrong lwIP variant. Rebuild with `ip=hb2f` |
| Everything drops right after saving | Expected. The radio restarts; wait ~20 s and rejoin |
| Can't see a 5 GHz network in the scan | The chip is 2.4 GHz only. Join the 2.4 GHz SSID |
| Random reboot loops | Memory — lower the NAT table to 256. Or an underpowered USB supply |
| Locked out of the portal | Factory reset over USB |
| Page won't load | Confirm you're on the module's network, type `http://` explicitly, and turn mobile data off |

More detail: [docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md)

---

## Repository layout

```
esp8266-portal/
  esp8266-portal.ino    firmware: config store, radio control, NAPT, HTTP API
  webui.h               the portal page as a PROGMEM string
docs/
  SETUP.md              flashing from a bare machine
  WEB-UI.md             every setting explained
  API.md                endpoint reference
  TROUBLESHOOTING.md    failure modes
  images/               screenshots
```

---

## Contributing

Issues and pull requests are welcome. If you're reporting a bug, include the Status page
values — free heap, fragmentation, core version, and last restart reason answer most
questions immediately.

---

## License

[MIT](LICENSE) © 2026 Anshul Raman
