# Web portal reference

Every setting, what it does, and what breaks if you change it.

The portal is one page. Top tabs (**Quick Setup / Basic / Advanced**) swap which pages the
sidebar offers; Basic hides the pages you rarely need.

---

## Status

Read-only. Four cards plus a hardware summary, refreshed every 5 seconds.

### Internet (uplink)

| Row | Meaning |
|---|---|
| Network joined | The upstream SSID, or `none` |
| IP address | What the upstream network gave the module. A `100.64.x.x` address means carrier-grade NAT, common on campus and guest networks |
| Gateway / DNS server | Upstream router and resolver. The resolver is passed to your clients via DHCP |
| Signal | RSSI with a plain-English rating. Better than −67 dBm is comfortable; worse than −75 will hurt throughput badly |
| MAC address | The module's station-side hardware address — this is what the upstream network sees |

### Wireless (your network)

Your SSID, the portal address, the current channel, how many devices are connected, and the
AP-side MAC. **Channel is reported, not chosen**, whenever the uplink is connected.

### Routing

`Working: Yes, devices have internet` requires both NAT active *and* the uplink connected.
If either is missing it says devices are isolated, which is the fastest way to tell whether a
"no internet" complaint is a routing problem or an uplink problem.

### Device health

| Row | What to watch for |
|---|---|
| Free memory | Below ~8 KB means reboot loops are imminent. Lower the NAT table |
| Memory fragmentation | High percentages cause allocation failures even with free heap available |
| Processor | 80 or 160 MHz |
| Running for | Uptime. Unexpectedly small values mean it is restarting on its own |
| Last restart | `Power on` and `External System` are normal. `Exception` or `Soft WDT` indicate a crash |

---

## Internet

The network the module **joins**. This is not the network your phone connects to.

| Setting | Notes |
|---|---|
| **Enable uplink** | Off makes the module a standalone island: devices can join and reach the portal, but there is no internet |
| **Network name** | Exact SSID, case sensitive. Use the scanner rather than typing it |
| **Password** | Leave empty for an open network |

**The scanner** lists 2.4 GHz networks only, sorted by signal. Tap a row to fill in the name.
Hidden networks show as *hidden network* and must be typed manually.

### Uplink IP address

Leave **DHCP** on unless the upstream network requires a fixed address. With it on, the four
static fields are ignored and greyed out.

> **The channel follows the uplink.** One radio means one channel. When the uplink connects,
> your AP is forced onto the upstream channel and connected devices drop briefly. This is
> physics, not a bug.

---

## Wireless

The network the module **creates**.

| Setting | Notes |
|---|---|
| **Network name** | 1–32 characters |
| **Password** | 8–64 characters, WPA2 |
| **Channel** | 1–13. Use 1, 6, or 11 to avoid overlap. Ignored while the uplink is connected |
| **Maximum devices** | 1–8. The chip's hard ceiling is 8; throughput degrades noticeably past 3–4 |
| **Hide the network name** | Suppresses the SSID in beacons. You must type it manually on every device afterwards. This is inconvenience, not security — the name is still trivially recoverable |
| **No password (open)** | Anyone in range can join, use your uplink, and see other clients' traffic |

### Addresses handed to your devices

Module IP, gateway, and subnet mask for the AP side.

> **Keep this on a different subnet from the upstream network.** If the upstream router is
> also on `192.168.4.x`, routing breaks. Change the module to `192.168.5.1` in that case.

Any change here disconnects everything, including the browser you are using. Expected —
just rejoin.

---

## Clients

Devices currently associated, with MAC and IP. Refreshes every 8 seconds. Your own browser
appears in this list.

---

## NAT Routing

The forwarding engine. **With it off, devices associate but reach nothing.**

| Setting | Notes |
|---|---|
| **Enable NAT routing** | Rewrites addresses so clients share the module's single upstream connection |
| **Translation table size** | 64–2048 simultaneous tracked connections. 512 is a sane default; one browser tab can consume a dozen. Costs ~24 bytes of heap each |
| **Port block per device** | 2–64. Ten is fine. Raise only if a device opens huge numbers of connections at once |

Table size only takes effect after a **reboot**, because the allocation happens once at boot.
Check free heap on Status afterwards.

---

## System

| Setting | Notes |
|---|---|
| **Device name** | Also the mDNS name — reachable at `http://thatname.local` |
| **Processor speed** | 160 MHz roughly doubles routing throughput and runs slightly warmer |
| **Wi-Fi standard** | `n` is fastest, `b` reaches furthest at low speed |
| **Power saving** | **Keep on None.** Light and modem sleep save a little power but make the AP unreliable or drop it entirely |
| **Transmit power** | 0–20.5 dBm. Maximum is almost always right. Lowering it deliberately shrinks coverage |
| **Enable mDNS** | Reach the portal by name instead of IP. Works on Apple devices and most modern Windows and Android |
| **Captive portal** | Pops the portal up automatically on connect, like hotel Wi-Fi. **Breaks internet for connected devices** — it answers every DNS query with its own address. Only use it when the uplink is off |

### Reboot and reset

**Reboot** restarts and keeps settings. **Factory reset** erases everything and returns to
`ESP-Secure` / `changeme123` / `192.168.4.1`.

---

## Security

Puts HTTP basic auth on the portal. Separate from your Wi-Fi password — this stops someone
already on your network from changing settings.

| Setting | Notes |
|---|---|
| **Require login** | Browser prompts on the next request |
| **Username** | 1–32 characters |
| **Password** | 4–32 characters |

> Write these down. If you forget them the only way back in is a factory reset, which needs
> physical access.

Basic auth is sent unencrypted over the local network. It stops casual meddling; it is not
strong protection.

---

## Firmware

Upload a compiled `.bin` to update over Wi-Fi instead of using USB. Progress is shown, and
the module restarts on success.

> **Do not interrupt this.** A cut-off upload can leave the module unbootable, needing a USB
> cable to recover. Stay close to the module while it uploads.

Build the `.bin` with:

```bash
arduino-cli compile --fqbn "esp8266:esp8266:nodemcuv2:ip=hb2f,eesz=4M2M,xtal=160" \
  --output-dir ./out esp8266-portal
```

---

## User Guide

The same material as this document, built into the firmware so it is available with no
internet connection — which matters, because you often need it precisely when the uplink is
not working.
