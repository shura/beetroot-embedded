# Flashing & Debugging the STM32 Black Pill (USB DFU vs. SWD)

## 1. USB DFU Flashing (No ST-Link Required)

USB DFU (**Device Firmware Upgrade**) uses the STM32's built-in factory ROM bootloader to flash firmware directly over a data-capable USB cable.

### Entering DFU Mode
1. Connect the Black Pill via a **data-capable USB cable**.
2. Press and hold **BOOT0** (pulls `BOOT0` high; `BOOT1`/`PB2` remains low).
3. Press and release **NRST / RESET**.
4. Release **BOOT0**.

* **Flash Start Address:** `0x08000000` (standard factory ROM bootloader). Custom DFU bootloaders may use a different button sequence and start address (commonly `0x08008000`).
* **Clock Requirement:** The STM32F411's 25 MHz external HSE crystal satisfies the ROM bootloader's 4–26 MHz USB clock requirement.

### Flashing Tools
* **STM32CubeProgrammer:** Select **USB**, refresh/select the DFU port, click **Connect**, load your `.bin` or `.hex` at `0x08000000`, and enable verify/run-after-programming.
* **`dfu-util` / PlatformIO:** Useful for command-line scripting or setting `upload_protocol = dfu` in `platformio.ini`.

### Common Gotchas & Fixes
* **USB Enumeration / Driver Issues:** Try another cable or USB port first. Ensure ST's DFU driver is installed (on Windows, Zadig/WinUSB swaps are sometimes used for `dfu-util`, whereas STM32CubeProgrammer expects ST's official driver).
* **Floating `PA10` (`USART1_RX`):** Noise on `PA10` can interfere with bootloader detection on breadboard setups; grounding `PA10` during boot entry is a common workaround.
* **Clone Board Quirks:** Third-party Black Pill variants occasionally exhibit DFU erase/write failures; switching to SWD with an ST-Link is the cleanest fallback.

---

## 2. USB DFU vs. SWD (with ST-Link)

| Feature | USB DFU | SWD (via ST-Link) |
|---|---|---|
| **Extra Hardware** | None (standard USB cable only) | Requires an ST-Link (or J-Link / CMSIS-DAP) |
| **Connection** | Board's USB port | 4-pin debug header (`GND`, `SWDIO`, `SWCLK`, `3V3`) |
| **Live Debugging** | **No** — firmware flashing only | **Yes** — breakpoints, step-through, live variable/register inspection |
| **Boot / Reset Pins** | Requires manual `BOOT0` + `NRST` button sequence | Automated by the debugger; no `BOOT0` button pressing needed |
| **Clock Dependency** | Requires a working external HSE crystal (25 MHz) | Works off internal oscillators even if the external crystal fails |
| **Unbricking / Recovery** | Can fail if `PA11`/`PA12` USB pins are misconfigured | Can recover almost any misconfigured firmware (especially with `NRST` wired) |
| **Serial Console** | Shares the USB cable if firmware implements USB CDC | Separate from UART unless using a probe with a built-in Virtual COM Port |

### When to Use Which
* **Use USB DFU:** Minimal desk setup, single-cable flashing, or deploying firmware updates without a debug probe.
* **Use SWD + ST-Link:** Active development in PlatformIO or STM32CubeIDE for one-click uploads and live hardware debugging.

---

## 3. Wiring an ST-Link V2 to the Black Pill

Connect the ST-Link V2 to the Black Pill's 4-pin debug header (located at the bottom edge opposite the USB port) using female-to-female DuPont jumper wires. Always verify the pinout printed on your specific ST-Link V2 enclosure.

| ST-Link V2 Pin | Black Pill 4-Pin Header | STM32 MCU Pin | Notes |
|---|---|---|---|
| **GND** | **GND** | `VSS` | Required common ground |
| **SWDIO** | **SWDIO** | `PA13` | Data line (straight connection, do not cross) |
| **SWCLK** | **SWCLK** | `PA14` | Clock line (straight connection, do not cross) |
| **3.3V** | **3V3** | `VDD` | **Connect ONLY if the Black Pill is NOT plugged into USB** |

### Important Wiring Safety Rules
* **Avoid Dual Power:** Disconnect the ST-Link `3.3V` wire whenever the Black Pill is powered via USB to avoid contention between two 3.3V regulators. Keep `GND`, `SWDIO`, and `SWCLK` connected.
* **Never Connect 5V:** Do not connect the ST-Link's `5.0V` pin to the Black Pill's `3V3` debug header pin—it bypasses the onboard voltage regulator and will damage the MCU.
* **Optional `NRST` Connection:** The 4-pin debug header does not include reset (`NRST`), which is located on the main side header labeled **`R`**. Wiring ST-Link `RST` to pin `R` enables hardware reset recovery if firmware puts the MCU into deep sleep or repurposes `PA13`/`PA14`.
