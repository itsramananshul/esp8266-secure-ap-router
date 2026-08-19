# Setup from a bare machine

Everything needed to go from an unplugged board to a working router.

---

## 1. Get the board a serial port

Plug the module in and check that a COM port (Windows) or tty device (Linux/macOS) appears.

### Windows

```powershell
Get-PnpDevice -Class Ports | Format-Table Status, FriendlyName
```

If you see the bridge listed with **Status: Error**, the driver is missing. Check the fault
code:

```powershell
Get-PnpDevice | Where-Object { $_.Status -ne 'OK' } | Format-List FriendlyName, Problem
```

`CM_PROB_FAILED_INSTALL` / **Code 28** means no driver is installed.

| Bridge chip | USB ID | Driver |
|---|---|---|
| CP2102 / CP2104 | `VID_10C4&PID_EA60` | [Silicon Labs CP210x VCP](https://www.silabs.com/developer-tools/usb-to-uart-bridge-vcp-drivers) |
| CH340 / CH341 | `VID_1A86&PID_7523` | [WCH CH341SER](https://www.wch-ic.com/downloads/CH341SER_EXE.html) |
| FTDI FT232 | `VID_0403&PID_6001` | [FTDI VCP](https://ftdichip.com/drivers/vcp-drivers/) |

Installing the Silicon Labs driver from the extracted archive, elevated:

```powershell
pnputil /add-driver "C:\path\to\silabser.inf" /install
```

A successful install prints `Driver package installed on device` and the port appears
immediately — no reboot needed.

### Linux

Ports show up as `/dev/ttyUSB0`. Both drivers are in-tree; the usual problem is permissions:

```bash
sudo usermod -aG dialout $USER    # log out and back in
```

If `brltty` is installed it will steal CH340 devices. Remove it or blacklist the device.

### macOS

CP210x appears as `/dev/cu.SLAB_USBtoUART`, CH340 as `/dev/cu.wchusbserial*`. Recent macOS
includes both drivers.

---

## 2. Confirm the chip responds

```bash
pip install esptool
esptool --port COM7 flash-id
```

Expected output:

```
Detected chip type... ESP8266
Chip type:          ESP8266EX
Crystal frequency:  26MHz
MAC:                ec:fa:bc:c8:df:23
Detected flash size: 4MB
```

If this fails, nothing else will work. Check the cable — a surprising number of USB cables are
charge-only and carry no data lines.

**Flash size matters.** This firmware needs 4 MB. A 1 MB board (ESP-01, many older modules)
does not have room for the OTA partition layout used here.

---

## 3. Install the toolchain

```bash
# arduino-cli: https://arduino.github.io/arduino-cli/latest/installation/
arduino-cli config init
arduino-cli config add board_manager.additional_urls https://arduino.esp8266.com/stable/package_esp8266com_index.json
arduino-cli core update-index
arduino-cli core install esp8266:esp8266
```

The core pulls the xtensa GCC toolchain, roughly 250 MB. It lands in `~/.arduino15` on
Linux/macOS or `%LOCALAPPDATA%\Arduino15` on Windows, where the Arduino IDE will also find it.

---

## 4. Build and flash

```bash
git clone https://github.com/itsramananshul/esp8266-secure-ap-router
cd esp8266-secure-ap-router

arduino-cli compile --upload \
  --fqbn "esp8266:esp8266:nodemcuv2:ip=hb2f,eesz=4M2M,xtal=160,baud=921600" \
  --port COM7 \
  esp8266-portal
```

### What each FQBN option means

| Option | Value | Why |
|---|---|---|
| `ip` | `hb2f` | **lwIP v2 Higher Bandwidth, with features.** NAPT only exists in the `*f` variants. Getting this wrong is the single most common cause of "clients connect but have no internet" |
| `eesz` | `4M2M` | 4 MB flash, 2 MB filesystem, ~1 MB OTA headroom |
| `xtal` | `160` | 160 MHz roughly doubles routing throughput |
| `baud` | `921600` | Upload speed. Drop to `115200` if uploads fail on a long or poor cable |

Other boards: `esp8266:esp8266:d1_mini` for a Wemos D1 Mini, same options otherwise. List
everything available with:

```bash
arduino-cli board listall esp8266
arduino-cli board details -b esp8266:esp8266:nodemcuv2
```

---

## 5. Verify it booted

Open the serial monitor at **115200**:

```bash
arduino-cli monitor -p COM7 -c baudrate=115200
```

Press reset. You should see:

```
=== ESP8266 Secure AP + NAT Router ===
AP  : ESP-Secure @ 192.168.4.1
STA : not connected
NAT : active
Heap: 34872
mDNS: http://esp-router.local
Web portal ready on port 80
```

Line-by-line:

- `NAT : active` — NAPT initialised. If it says `unsupported build`, you used the wrong lwIP
  variant; rebuild with `ip=hb2f`.
- `Heap:` — free memory after the NAT table is allocated. Below ~15 KB here means the
  translation table is too large for comfort.
- Garbled characters before the banner are the ROM bootloader printing at 74880 baud. Normal.

---

## 6. Configure

Join `ESP-Secure` with password `changeme123`, then open `http://192.168.4.1` and use the
**Quick Setup** tab.

---

## Notes

**Uploads do not erase your settings.** Configuration lives in the LittleFS partition, which a
sketch upload leaves alone. That is usually what you want, but it means a reflash will *not*
clear a bad configuration. Use the Factory reset button in the portal, or erase the whole chip:

```bash
esptool --port COM7 erase-flash
```

**Serial and Wi-Fi are independent.** You can keep the serial monitor open while the module
routes traffic. Note that opening the serial port asserts DTR/RTS and usually resets the
board — expected, not a fault.
