# ESP Board Manager Example

This native ESP-IDF example draws RGB565 color bars and sets the PWM backlight.
It also cycles the onboard RGB LED and logs touch coordinates on boards with
those features. Select the board with `idf.py bmgr`.

| Board name | Hardware | Target | Display | Touch |
| --- | --- | --- | --- | --- |
| `cyd_esp32_2432s028r` | 2.8-inch ESP32-2432S028R CYD, Micro-USB | `esp32` | 240 × 320 ILI9341 | XPT2046, resistive |
| `cyd_esp32_2432s028r_2usb` | 2.8-inch ESP32-2432S028R CYD, dual USB | `esp32` | 240 × 320 ST7789 | XPT2046, resistive |
| `cyd_esp32_1732s019n` | 1.9-inch ESP32-1732S019N | `esp32s3` | 170 × 320 ST7789 IPS | None |
| `cyd_esp32_1732s019c` | 1.9-inch ESP32-1732S019C | `esp32s3` | 170 × 320 ST7789 IPS | GT911, capacitive |

The 2.8-inch boards use 4 MB flash. The 1.9-inch boards use 16 MB QIO flash
and octal PSRAM, both at 80 MHz.

## Build and run

The example requires ESP Board Manager 0.7.6 or later. On ESP-IDF 5.5,
install the `bmgr` extension helper in the active ESP-IDF environment with
`python -m pip install esp-bmgr-assist`.

Run the commands from this directory. Use `idf.py bmgr -l` to list the boards
after setting the target, then choose one `bmgr -b` command for your board.

### ESP32 (2.8-inch CYD)

```sh
idf.py set-target esp32
idf.py bmgr -b cyd_esp32_2432s028r         # Micro-USB, ILI9341
# idf.py bmgr -b cyd_esp32_2432s028r_2usb  # Dual USB, ST7789
idf.py build
```

### ESP32-S3 (1.9-inch variants)

```sh
idf.py set-target esp32s3
idf.py bmgr -b cyd_esp32_1732s019n     # No touch
# idf.py bmgr -b cyd_esp32_1732s019c   # GT911 capacitive touch
idf.py build
```

After building, run `idf.py flash monitor`. On touch-equipped boards, touch
the screen to see `Touch x=... y=...` in the serial monitor.

## 1.9-inch display and touch

Both ST7789 panels use a 35 px X gap to align the LCD's 170-pixel active area
with the controller's column addresses. On the ESP32-1732S019C, BMGR probes the
GT911 at `0x5D` and then `0x14`. The touch factory uses the detected address
when it resets the controller through RST (GPIO3) and INT (GPIO8).

## SPI buses and the SD slot on the 2.8-inch CYD

The ESP32 has two general-purpose SPI hosts. This example uses SPI2 for the LCD
and SPI3 for touch. The SD slot has its own SCLK, MOSI, and MISO pins. To use it
with hardware SPI, disable touch and assign SPI3 to the SD slot, or use software
SPI for the SD slot while keeping touch enabled. See the [pin reference](../../../PINS.md).

For other Sunton or Guition display boards on ESP-IDF 6.1 or later, check the
supported board list in the official [Guition board component on the ESP Component Registry](https://components.espressif.com/components/guition/guition_boards).
