# Troubleshooting

Work top-down: the Status page answers most questions before you change anything.

---

## Clients connect but have no internet

The most common problem, and almost always one of four things. Check in this order:

1. **Status → Routing → Working.** If it says devices are isolated, the fault is below.
2. **Is the uplink connected?** Status → Internet should show a real IP address. If it shows
   `none`, the uplink is down — wrong password, out of range, or a 5 GHz SSID.
3. **Is NAT enabled?** NAT Routing → Enable NAT routing.
4. **Is the captive portal on?** System → Captive portal. It answers every DNS query with the
   module's own address, which deliberately breaks name resolution for everything else. Turn
   it off unless you are running without an uplink.

If all four look right, check for a **subnet collision**: if the upstream network also uses
`192.168.4.x`, routing cannot work. Change the module's AP address to `192.168.5.1` under
Wireless.

### Captive-portal networks upstream

Many public networks (hotels, airports, campus guest) require a browser login before passing
traffic. The module cannot complete those — they use JavaScript and HTTPS form flows. If the
upstream network shows you a login page when you connect a laptop directly, this project will
associate but never actually route.

---

## Status says `unsupported build`

You compiled with the wrong lwIP variant. NAPT is compiled out of the "no features" builds.

- **arduino-cli:** use `ip=hb2f` in the FQBN
- **Arduino IDE:** Tools → lwIP Variant → **v2 Higher Bandwidth**

Rebuild and reflash.

---

## Everything dropped right after I saved

Expected. Saving Wireless or Internet settings restarts the radio about 1.2 seconds after the
reply is sent. Wait ~20 seconds and rejoin. If you changed the SSID or password, use the new
ones.

The web UI will often show a "no reply" message at this point. The setting was still saved —
the reply just could not reach a connection that the radio restart tore down.

---

## I can't see my network in the scan

**The ESP8266 is 2.4 GHz only.** It physically cannot see or join 5 GHz networks. Many routers
broadcast both bands under similar names — join the 2.4 GHz one.

If a 2.4 GHz network is genuinely missing, it may be hidden. Type the SSID manually.

---

## It keeps restarting on its own

Check Status → Last restart:

| Value | Meaning |
|---|---|
| `Exception` / `Soft WDT reset` | Firmware crash, usually out of memory |
| `Power on` | It lost power — supply or cable |
| `External System` | Reset pin, normal after flashing |

**If it is memory:** lower the NAT translation table to 256 and reboot. Watch free heap on
Status; below ~8 KB is trouble. Fragmentation above ~40% causes failures even when free heap
looks adequate.

**If it is power:** the ESP8266 draws ~300 mA peaks when transmitting. Laptop USB ports,
unpowered hubs, and thin cables all cause brownout resets that look exactly like firmware
crashes. Try a phone charger and a short, thick cable.

---

## It is slow

Partly unavoidable. Realistic throughput is **1–3 Mbps**, often less.

The single radio time-shares between the access point and the station — it must hop between
serving your clients and talking upstream, roughly halving available airtime before NAT
overhead. This is architectural and cannot be fixed in firmware.

What helps:

- Fewer connected devices (throughput degrades sharply past 3–4)
- 160 MHz processor speed under System
- Moving the module closer to the upstream router — check Signal on Status; worse than
  −75 dBm hurts badly
- 802.11n rather than b or g

---

## I am locked out of the portal

You enabled login and forgot the credentials, or set an AP password you cannot reproduce.

Recovery requires physical access:

```bash
esptool --port COM7 erase-flash
arduino-cli compile --upload --fqbn "esp8266:esp8266:nodemcuv2:ip=hb2f,eesz=4M2M,xtal=160" --port COM7 esp8266-portal
```

`erase-flash` is the important part — a plain reflash does **not** clear the LittleFS
partition where settings live, so the old credentials would survive.

---

## The portal page will not load

1. Confirm you are actually joined to the module's network, not your normal one
2. Type `http://192.168.4.1` with the `http://` explicitly — browsers otherwise search
3. **Turn mobile data off.** Phones silently fall back to cellular when a Wi-Fi network has no
   internet, and then never reach `192.168.4.1`
4. Try the IP rather than the `.local` name; mDNS is unreliable on some Android versions

If the API responds but the page does not, you are likely fetching during a radio restart.
Wait and retry.

---

## Uploads fail or the board is not detected

| Symptom | Fix |
|---|---|
| No COM port at all | Missing USB-serial driver — see [SETUP.md](SETUP.md) |
| Port exists, `esptool` times out | Bad cable (many are charge-only), or the board needs manual flash mode |
| Upload starts then fails partway | Lower the upload baud to `115200` |
| `espcomm_sync failed` | Hold FLASH/GPIO0 while tapping RESET, then retry |

---

## Settings did not reset after reflashing

By design. Configuration lives in LittleFS, which sketch uploads do not touch. Use the Factory
reset button in the portal, or `esptool erase-flash` to wipe everything.

---

## Reporting a bug

Include the whole Status page. Free heap, fragmentation, last restart reason, core version,
and whether the uplink is connected answer most questions immediately. Serial output at
115200 from boot is even better.
