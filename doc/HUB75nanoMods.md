# HUB75nanoMods

## Purpose

This document records local modifications to the third-party **HUB75nano** library to provide **experimental Arduino UNO R4 WiFi support** for the TurryBoeing-SolarClock project.

The original adaptation started on **October 15, 2026**. Hardware tests on **October 17, 2026** confirmed that the adapted library can drive the project's HUB75 matrix. This is a working prototype, not a claim of complete board or panel compatibility.

## Original library

- **Project:** HUB75nano
- **Author / repository:** CamelCaseName — https://github.com/CamelCaseName/HUB75nano
- **Library version:** 2.4.4 (reported by PlatformIO)
- **License:** GNU General Public License v3.0 (GPL-3.0)

The original library supports the Arduino UNO R4 Minima but does not provide a dedicated Arduino UNO R4 WiFi implementation.

## Local library modifications

### 1. Added UNO R4 WiFi board selection

Modified:

- `src/boards/board.h`
- `src/boards/board_methods.h`

Added conditional branches using `ARDUINO_UNOWIFIR4` to select the WiFi-specific implementation.

### 2. Created WiFi-specific board files

Created `src/boards/uno_r4_wifi/` containing:

- `uno_r4_wifi.h`
- `uno_r4_wifi_methods.h`
- `uno_r4_wifi_pin_helpers.h`

These files were initially copied from the UNO R4 Minima implementation. Internal includes and header guards were adjusted for the WiFi-specific copies. The original Minima implementation was preserved.

### 3. Adapted Arduino pin mapping

In `uno_r4_wifi_pin_helpers.h`:

- Adapted `arduino_pin_to_avr_pin()` for the UNO R4 WiFi pin-to-port mapping.
- Changed its return type from `uint8_t` to `uint16_t`, including the explicit return cast, to accommodate hardware identifiers such as `P411`.
- Adapted port/bit extraction helpers to work with the wider pin identifiers.

Mapping and voltage-level tests were performed for the pins needed by the prototype. This does not constitute verification of every board pin.

### 4. Disabled incompatible color-output optimization

In `uno_r4_wifi_methods.h`, within `_set_color()`:

- Changed the optimized color-output conditional to `#if 0`.
- This selects the existing fallback implementation, which writes color signals individually instead of assuming consecutive port bits.

### 5. Disabled incompatible row-address optimization

In `uno_r4_wifi_methods.h`, within `_stepRow()`:

- Changed the optimized row-address conditional to `#if 0`.
- This selects the fallback implementation for row-address signals distributed across different ports.

The `#if 0` directives are temporary adaptation measures; they have not yet been replaced with clearer board-specific conditions.

### 6. Made GPIO register writes volatile

The WiFi-specific implementation accesses RA4M1 GPIO registers using a `volatile` pointer. In `uno_r4_wifi.h`:

```cpp
#define WIFI_PORTS ((volatile PORTS *)IO_PORT_START)
```

The `high_pin` and `clear_pin` macros, as well as the active per-pin GPIO writes in `_set_color()` and `_stepRow()`, use this pointer.

**Reason:** Inspection of the compiled firmware showed that, without `volatile`, the compiler eliminated most of the individual RGB register writes in `_set_color()`. After the change, those writes were retained. Hardware testing subsequently produced full-panel RGB output instead of the earlier partial, incorrect illumination.

### 7. Added runtime brightness control (October 19, 2026)

**Modified:**

- `src/HUB75nano.h`
- `src/output/hub75/2bit_buffer.h`

Added a private `uint8_t brightness` member to `Panel`, initialized to `100`, and a public setter that clamps the requested value to the **0–100** range:

```cpp
private:
    uint8_t brightness = 100;

public:
    void setBrightness(uint8_t percentage)
    {
        brightness = (percentage > 100) ? 100 : percentage;
    }
```

`_displayBigBuffer()` (the `PANEL_BIG` refresh implementation) now uses this value to calculate the LED output-enable (`OE`) pulse durations for both bit planes. The two planes retain their original nominal **2:1 weighting**, subject to integer rounding:

```cpp
// MSB: base = MAX_FRAMETIME
uint32_t onTime = ((uint32_t)MAX_FRAMETIME * brightness) / 100;
uint32_t offTime = (2 * MAX_FRAMETIME) - onTime;

// LSB: base = MAX_FRAMETIME >> 1
uint32_t baseTime = MAX_FRAMETIME >> 1;
uint32_t onTime = (baseTime * brightness) / 100;
uint32_t offTime = (2 * baseTime) - onTime;
```

For each bit plane, the refresh routine enables the LEDs (`CLEAR_OE`) only if `onTime > 0`, waits for that interval, disables the LEDs (`HIGH_OE`), then waits for `offTime`. The sum of the **requested delays** is kept constant within each plane; actual refresh timing also includes GPIO operations, loop execution and function-call overhead.

An additional guard at the beginning of `_displayBigBuffer()` ensures a genuinely black screen at zero brightness:

```cpp
if (brightness == 0) {
    HIGH_OE;
    return;
}
```

This guard was added after the first implementation produced a small number of visible artifacts at 0%. It prevents refreshing rows at that setting; refreshing resumes when brightness is increased.

**Scope:** This implementation was developed and tested with `PANEL_BIG`. Compatibility with other buffer modes has not been established. The percentage controls a fraction of the original **OE on-time**, not a calibrated percentage of perceived luminance.

**Tested:** The application cycled brightness through `100 → 50 → 25 → 5 → 0 → 100` at runtime without restarting the board. The change in luminosity was visible and repeatable; after adding the zero-brightness guard, the panel switched off completely at 0% and recovered on subsequent levels. Precise luminance, refresh frequency, color fidelity at low levels and long-term stability have not been measured.

## Application and panel configuration (not a library patch)

The **Waveshare 33839, 64×32 P2.5 HUB75** matrix showed swapped green/blue output with the conventional channel mapping. Continuity checks supported the intended wiring on the tested connections.

The project applies the tested workaround **before including `HUB75nano.h`**, rather than altering the board-specific defaults:

```cpp
// Color swap for my particular LED Matrix: Waveshare 33839
#define GF 5
#define BF A4
#define GS 2
#define BS 3

#define PANEL_BIG
#include <HUB75nano.h>
```

This configuration corrects the observed green/blue reversal in the tested setup. It does not establish that every panel of the same model has the same channel order.

The application also constructs the `Panel` instance inside `setup()`:

```cpp
Panel* matrix;

void setup() {
    static Panel matrixInstance;
    matrix = &matrixInstance;
    // ...
}
```

This places construction after Arduino runtime initialization. It was part of the changes made during bring-up, but its independent necessity has not been isolated experimentally.

## Hardware verification

**Test setup:** Arduino UNO R4 WiFi, Waveshare 33839 64×32 P2.5 HUB75 panel, external regulated 5 V panel supply and common ground.

Observed results:

- PlatformIO recognizes the local library, selects the WiFi-specific headers and builds successfully for `uno_r4_wifi`.
- GPIO HIGH/LOW behavior was checked with a multimeter on selected control and data pins.
- The panel illuminates across its full 64×32 area.
- Red, green and blue output was verified; the green/blue correction was tested.
- `PANEL_BIG` rendering of characters, strings, lines and rectangles was demonstrated by a multicolor **“Hallo, welt!”** test.
- `OE` behavior was verified experimentally: keeping the outputs disabled extinguished the display.
- Shortening `OE` enable times produced a visible, repeatable reduction in brightness.
- A runtime `setBrightness()` implementation was built and tested with an automatic `100 → 50 → 25 → 5 → 0 → 100` sequence.
- A special 0% guard in `_displayBigBuffer()` eliminated the observed low-level artifacts and blanked the panel completely.

The initial fixed-delay brightness experiments were reverted before implementing the configurable `setBrightness()` feature. The **current local library does contain** the runtime brightness modifications described in section 7; they are not yet part of the upstream library or tracked by the main project's Git repository.

The verified results apply to this prototype only; full refresh-rate characterization, long-term stability and complete peripheral compatibility have not been established.

## Prototype character-rendering provenance (October 19, 2026)

During prototype development, the application-level `drawClippedChar()` and `drawClippedString()` functions were built by adapting the rendering approach of HUB75nano's `drawChar()` and `drawString()` routines (see `src/drawing/char.h` and `src/drawing/string.h` in the original repository). They use the library's `getFontLine()` function and font dimensions. These prototype routines should **not** be presented as wholly independent of HUB75nano.

SolarClock's experimental routines add signed coordinates and display-boundary clipping so that scrolling text can move partly outside the 64×32 matrix. The prototype also substitutes locally designed row patterns for the digits `0` and `8` (`{14, 10, 10, 10, 14}` and `{14, 10, 14, 10, 14}`) without changing the library's font file.

**Attribution:** The rendering approach originates from [HUB75nano](https://github.com/CamelCaseName/HUB75nano), distributed under GNU GPL v3.0. The library's `src/fonts/3x5font.h` also contains third-party copyright and license notices, which must be preserved where that material is redistributed. This documentation records the provenance of the **prototype** code accessible in the project's Git history; it does not replace any legally required notices or corresponding source code when distributing derivative code or compiled firmware.

The clean `src/main.cpp` prepared for the v1.0 implementation does not contain these prototype rendering routines. If they are reintroduced, their provenance and applicable notices will be reviewed at that point.

## Version control and preservation

The entire local directory `lib/HUB75nano/` is **intentionally excluded** from the main project's Git repository via `.gitignore`.

Therefore:

- This document is tracked separately from the actual modified library files.
- A commit in the main repository **does not** capture the library modifications.
- Preserve the modified library before reinstalling, replacing or updating HUB75nano.
- The distribution strategy (local copy, patch, fork or upstream contribution) will be decided later.

## Project

**TurryBoeing-SolarClock**  
Initial adaptation: **October 15, 2026**  
Hardware bring-up: **October 17, 2026**  
Runtime brightness control: **October 19, 2026**
