# HTTP API reference

The portal page is static; all state moves over this small JSON API. Anything the web UI can
do, `curl` can do.

- Base URL: `http://192.168.4.1` (or `http://<hostname>.local`)
- Writes take `application/x-www-form-urlencoded`
- If portal auth is enabled, every endpoint requires HTTP basic auth
- Writes reply `{"ok":true,"msg":"...","reboot":bool}` or **HTTP 400** with
  `{"ok":false,"msg":"reason"}`

`reboot: true` means the change is stored but needs a restart to take effect.

---

## GET /api/status

Live runtime state. Safe to poll; the UI polls it every 5 s.

```json
{
  "uptime": 9312, "heap": 29624, "frag": 2, "maxblock": 28900, "cpu": 160,
  "chipid": "c8df23", "flash": 4194304, "sketch": 431120, "freesketch": 1662976,
  "sdk": "2.2.2-dev(38a443e)", "core": "3.1.2", "reset": "Power on",
  "staUp": true, "staStatus": 3, "staSsid": "Deacon", "staIp": "100.69.36.16",
  "staGw": "100.69.36.1", "staMask": "255.255.240.0", "staDns": "10.0.0.53",
  "staMac": "EC:FA:BC:C8:DF:23", "rssi": -61, "bssid": "2C:AB:46:46:EC:10",
  "channel": 1, "apIp": "192.168.4.1", "apMac": "EE:FA:BC:C8:DF:23",
  "apSsid": "ESP-Secure", "clients": 2, "napt": "active", "naptReady": true
}
```

| Field | Meaning |
|---|---|
| `heap` | Free bytes. Below ~8000 the module is close to reboot-looping |
| `frag` | Heap fragmentation percent. High values with plenty of free heap still cause allocation failures |
| `staStatus` | Raw `WiFi.status()`: `0` idle, `1` no SSID, `3` connected, `4` connect failed, `6` wrong password, `7` disconnected |
| `napt` | Human-readable NAT state: `active`, `disabled`, `init failed, err N`, or `unsupported build` |
| `naptReady` | `true` only when the translation table allocated and forwarding is on |
| `reset` | Last restart reason. `Exception`/`Soft WDT` point at a firmware crash; `Power on` and `External System` are normal |

## GET /api/config

Everything currently stored in flash. Field names match the POST parameters exactly.

```json
{
  "apSsid": "ESP-Secure", "apPass": "changeme123", "apChannel": 1, "apHidden": 0,
  "apMaxConn": 8, "apOpen": 0, "apIp": "192.168.4.1", "apGw": "192.168.4.1",
  "apMask": "255.255.255.0", "staEnabled": 1, "staSsid": "Deacon", "staPass": "",
  "staDhcp": 1, "staIp": "192.168.1.50", "staGw": "192.168.1.1",
  "staMask": "255.255.255.0", "staDns": "1.1.1.1", "naptEnabled": 1,
  "naptEntries": 512, "naptPorts": 10, "hostname": "esp-router", "cpu160": 1,
  "phyMode": 3, "txPowerQ": 82, "sleepMode": 0, "mdnsEnabled": 1,
  "portalEnabled": 0, "authEnabled": 0, "adminUser": "admin"
}
```

> Passwords are returned in plaintext. The endpoint is only reachable from the module's own
> network, and is behind basic auth when that is enabled — but do not expose this to a wider
> network.

`adminPass` is deliberately never returned.

## GET /api/scan

Scans for 2.4 GHz networks. **Blocks for roughly 2.5 seconds** and briefly interrupts the AP.

```json
{"nets":[{"ssid":"Deacon","rssi":-61,"ch":1,"open":true,"bssid":"2C:AB:46:46:EC:10"}]}
```

An empty `ssid` is a hidden network. 5 GHz networks never appear — the radio cannot see them.

## GET /api/clients

Stations currently associated with the access point.

```json
{"clients":[{"mac":"48:45:E6:F7:F9:13","ip":"192.168.4.100"}]}
```

---

## POST /api/ap

Access point settings. **Restarts the radio ~1.2 s after replying**, so the response reaches
your browser before you get disconnected.

| Parameter | Type | Validation |
|---|---|---|
| `apSsid` | string | 1–32 chars, required |
| `apPass` | string | 8–64 chars unless `apOpen=1` |
| `apOpen` | `0`/`1` | `1` disables encryption entirely |
| `apChannel` | int | 1–13 |
| `apMaxConn` | int | 1–8 |
| `apHidden` | `0`/`1` | Suppresses beacon SSID |
| `apIp`, `apGw`, `apMask` | IPv4 | Invalid strings keep the previous value |

```bash
curl -X POST http://192.168.4.1/api/ap \
  -d "apSsid=MyNet&apPass=supersecret&apOpen=0&apChannel=6&apMaxConn=4&apHidden=0&apIp=192.168.4.1&apGw=192.168.4.1&apMask=255.255.255.0"
```

> Send the full parameter set. Omitted IP fields keep their old values, but omitted
> `apSsid`/`apPass` fail validation.

## POST /api/sta

Uplink settings. Also restarts the radio after replying.

| Parameter | Type | Validation |
|---|---|---|
| `staEnabled` | `0`/`1` | `0` leaves the module a standalone AP |
| `staSsid` | string | ≤32 chars, required when enabled |
| `staPass` | string | ≤64 chars, empty for an open network |
| `staDhcp` | `0`/`1` | `1` ignores the four fields below |
| `staIp`, `staGw`, `staMask`, `staDns` | IPv4 | Used only when `staDhcp=0` |

## POST /api/nat

| Parameter | Type | Validation |
|---|---|---|
| `naptEnabled` | `0`/`1` | Off means clients are isolated |
| `naptEntries` | int | 64–2048. ~24 bytes of heap each |
| `naptPorts` | int | 2–64 |

Replies with `reboot: true` — the table is allocated once at boot, so a resize needs a restart.

## POST /api/system

| Parameter | Type | Validation |
|---|---|---|
| `hostname` | string | 1–32 chars, used for mDNS |
| `cpu160` | `0`/`1` | 80 or 160 MHz |
| `phyMode` | `1`/`2`/`3` | 802.11 b / g / n |
| `txPowerQ` | int | 0–82, quarter-dBm. `82` = 20.5 dBm |
| `sleepMode` | `0`/`1`/`2` | none / light / modem. Anything but `0` disrupts the AP |
| `mdnsEnabled` | `0`/`1` | |
| `portalEnabled` | `0`/`1` | Captive portal. **Breaks DNS for NAT clients** |

## POST /api/auth

| Parameter | Type | Validation |
|---|---|---|
| `authEnabled` | `0`/`1` | |
| `adminUser` | string | 1–32 chars, required when enabling |
| `adminPass` | string | 4–32 chars, required when enabling |

Credentials are only written when `authEnabled=1`, so disabling does not wipe them.

## POST /api/reboot

Restarts, keeping settings. Replies first, restarts ~0.6 s later.

## POST /api/factory

Deletes `/config.bin`, restores defaults, restarts. The AP returns to `ESP-Secure` /
`changeme123` at `192.168.4.1`.

## POST /update

OTA firmware upload, `multipart/form-data` with the `.bin` as the file part.

```bash
curl -F "firmware=@build/esp8266-portal.ino.bin" http://192.168.4.1/update
```

Restarts on success. An interrupted upload can leave the module unbootable and needing USB
recovery.

---

## Error handling

Validation failures return HTTP 400 and change nothing:

```json
{"ok":false,"msg":"WPA2 password must be 8-64 characters"}
```

A write that fails at the flash layer returns `Could not write config to flash` — usually a
full or corrupt LittleFS partition. A factory reset reformats it.

**Expect writes to `/api/ap` and `/api/sta` to look like network failures from the client
side.** The radio restarts right after the reply, so a client that keeps the connection open
sees a reset. The write has already been committed.
