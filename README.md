# HTMTEQ209A C library

Portable C89 library for the Xiamen Hualian **HTMTEQ209A**, a 5 V I²C floor projection module that shows three 7-segment digits and a colon. It is meant for small microcontrollers: no dynamic memory, no global variables.

For Arduino, see [HTMTEQ209A-Arduino](https://github.com/BoraKilerci/HTMTEQ209A-Arduino).

## Wiring

| Connector P2 | Signal |
| --- | --- |
| 1 | 5 V (100 mA max) |
| 2 | SDA |
| 3 | SCL |
| 4 | GND |

SDA and SCL are pulled up to 5 V inside the module (10 kΩ), so no extra resistors are needed. Use a level shifter with 3.3 V boards. The module's ESD rating is only 200 V (HBM): wear a grounded wrist strap.

## Usage

1. Add `htmteq209a.c` and `htmteq209a.h` to your project.
2. Write `htm_i2c_write()` for your board. If your MCU has no I²C peripheral, add `port/htm_port_softi2c.c` and define its six pin macros.

```c
#include "htmteq209a.h"

htm_time(65);     /* 1:05 */
htm_error(2);     /* E2   */
```

| Function | Shows |
| --- | --- |
| `htm_number(n)` | -99 … 999, right-aligned |
| `htm_time(seconds)` | M:SS, capped at 9:59 |
| `htm_error(no)` | `E2`, `E12` |
| `htm_text("AC")` | Up to 3 characters, right-aligned; `"1:05"` works too |
| `htm_leds("A1 B5 DP")` | Single LEDs, by their names in the datasheet |
| `htm_loading(style, step)` | Animation around the outer frame, 4 styles; you advance `step` |
| `htm_show(left, mid, right)` | Raw segment bits |
| `htm_clear()` | Nothing |

All of these return 1 if the module ACKed the frame. See `example/example.c`.

## Protocol

The manufacturer's specification does not describe the protocol. This was found by experiment on a module, so other firmware versions may behave differently.

- 7-bit I²C address `0x2D`. One write of 4 bytes: left digit, middle digit, right digit, checksum.
- Digit bits: segments a b c d e f g = bit 7 … bit 1. Bit 0 of the left digit is the colon.
- Checksum: two's complement of the sum of the first 3 bytes, so all 4 bytes add up to 0. Example: "123" = `60 DA F2 D4`.
- Send the 4 bytes without pauses. A frame sent with 5 ms gaps between bytes was not displayed.
- The module ACKs frames with a wrong checksum too, but ignores them. An ACK does not prove that the image changed.
- The LEDs are wired in pairs (A1 + A2, B1 + B2, …), so one segment is the smallest unit you can light.

Not known yet: brightness control, the meaning of the bytes the module returns on a read (`01 11 00 00`), and which bit controls blinking. The frame `02 FF FF 00` blinks, so keep bit 0 of the middle and right digits at 0.

## Status

The protocol was verified on a real module. The library compiles without warnings with GCC and SDCC (8051) and passes the simulated-bus test in `test/` (`sh test/run.sh`). It has not been run on hardware yet. Keil C51 is supported in the headers but has not been tried.

## License

MIT. This project is not affiliated with Xiamen Hualian Electronics.
