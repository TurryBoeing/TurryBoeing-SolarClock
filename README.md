# TurryBoeing-SolarClock

**Displays the local aparent solar time on a 64 * 32 LED Matrix**

> **Project status:** Active development; Check SolarClock_Requirements for version 1.0 milestone scope.

## Purpose

Check the clock on your wrist, a wall clock or a clock tower. It's noon, according to that clock. Now check the Sun's position on the sky. See something weird? The Sun is not exactly due south, right?

You know that you can also use your own shadow or a sundial to tell the time. But... it doesn't necessarily match the time on your wristwatch, does it?

This is the main motivation behind this project: to make visible the substantial offset between civil time and solar time in some regions of the world, such as western Spain, especially during DST. And to show how this offset can be much smaller in other regions, where, depending on the season and latitude, the Sun may rise around 6 AM and set around 7 PM.

TurryBoeing-SolarClock aims to spark this curiosity and informed discussion about DST and timezone distribution, by making astronomical facts visible beyond political discussions.

## Display layout

The 1.0 64*32 LED matrix consists on four regions, being the apparent solar time the main element:

| Position | Content |
|---|---|
| Upper left | **Apparent solar time**, in `HH:MM:SS` (24-hour format) |
| Lower left | A continuously scrolling information and ephemeride ticker |
| Upper right | Outdoor temperature, relative humidity and possibly barometric preessure |
| Lower right | Indoor temperature, relative humidity and possibly barometric preessure |

The convention for the displayed apparent solar time is:

```text
civil–solar offset = local civil time − local apparent solar time
```

A positive offset means civil time is ahead of apparent solar time.

## Planned v1.0 ticker content

- Civil–solar time offset.
- Time until the next sunrise or sunset.
- Other ephemerides as for example:
-- Countdown to the next qualifying **ISS** pass. Paremeters for such qualification can be configured.
-- A location with the lowest civil–solar offset (for example, Swansea, UK).
-- Elapsed time since the **Apollo 11 T1 Stay** authorization (exact epoch to be verified).
-- Spaceflight, historical, scientific, international-day and optionally user-defined personal anniversaries.

## Night mode / Brightness control

The 1.0 version of TurryBoeing-SolarClock uses a BH1750 sensor for automatic brightness control of the matrix. Brightness can be regulated by using two pushbuttons, one to increase it and another one to decrease it.

During configurable solar time period, the display can dim itself to orange/red colors for night mode or turn itself off. This helps arise the question 'Why did´t my screen dim yet? It´s 11:00PM civil. I am already in bed. Is it really really that late?'

## Current prototype hardware

- **Arduino UNO R4 WiFi**.
- **Waveshare HUB75 P2.5 RGB matrix**, 64×32 pixels (approximately 160×80 mm).
- **BME280** for indoor temperature and humidity.
- **BH1750** for ambient illumination.
- Two pushbuttons for brightness control.
- Qwiic-compatible sensor connectivity using the Arduino's separate `Wire1` bus, leaving the matrix's A4/A5 wiring unchanged.

### Development environment

- C++ / Arduino framework.
- PlatformIO and Visual Studio Code.
- **HUB75nano**, with locally documented modifications for variable display brightness (see doc/HUB75nanomods).
- **WiFiS3** for wireless connectivity.

## Pre development - Prototype - project viability items passed

- UTC clock displayed on the RGB matrix, including blinking colons.
- A horizontally scrolling ticker.
- Timekeeping based on a last successful network time reference and elapsed `millis()`.
- HTTPS weather requests and speed benchmarks to Open-Meteo and weather-api.
- Dynamic matrix brightness with two pushbuttons and repeatable transitions down to **0%** and back.

## Configuration and privacy

A committed example configuration file, `SolarClockConfig.h.example`, provides the template for local settings. Wi-Fi credentials, coordinates, timezones and API Keys in `SolarClockConfig.h`, which is excluded from this version control.

## Documentation

- Software Requirements Specification describing the whole architecture, requirement, features, deferred features, milestones, scope, decisions is under `doc/SolarClock_Requirements.md` Currently in version 0.5 and still as review draft as I update it regularly.
- Coding Conventions describing how code is produced is under `doc/SolarClock_CodingConventions`.
- Modifications to the HUB75Nano to be able to work with Arduino UNO R4 WiFi and brightness control support are under `doc/HUB75nanoMods`.
- UML diagram and UML dependencies diagram describing model of the 1.0 software are under `doc/SolarClock_UML_dependencies.svg` and `doc/solarclock-class_diagram.dia`

## Roadmap

Based on SSR above:

**v1.0:** A reliable, configurable apparent-solar-time clock with a fixed-cycle ticker, local and external environmental data, automatic/manual brightness, and resilient offline behavior.

**v1.0+:** Consider an independent next-event area below the clock.

**Future / NG:** Potential support for additional orbital objects, other event providers, and alternative hardware or execution models if needed.

## License

TurryBoeing-SolarClock is licensed under the GNU General Public License v3.0 or later (GPL-3.0-or-later). 

Copyright (C) 2026 Ivan Turrado Vinhas

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.

See the LICENSE file for the complete license text.

All the files under doc/ are also subject to this license.

## AI Usage

AI tools have been used as assistance during the development of this project.

This includes researching and adapting the HUB75nano library, preparing and maintaining the Software Requirements Specification (SRS), establishing coding conventions, and reviewing parts of this README.

The UML architecture was designed by the author, with AI assistance used to review the design and analyse class dependencies.

All AI-generated suggestions and code are reviewed and verified before any changes are made to project files. The project's goals, technical decisions, implementation and validation remain the responsibility of its author.

---
