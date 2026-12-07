# TurryBoeing-SolarClock — Software Requirements Specification (SRS)

**Document version:** 0.6 (review draft)  
**Date:** 7 December 2026
**Target release:** TurryBoeing-SolarClock 1.0  
**Status:** Under review — architecture baseline updated; not a final implementation specification

## 1. Purpose and context

### 1.1 Purpose

TurryBoeing-SolarClock is a configurable electronic clock that displays **local apparent solar time** for a selected geographical location. Its primary purpose is to make the difference between **civil time** and **solar time** visible, understandable, and worth questioning.

The project is particularly motivated by the large offset experienced in western Spain, especially during daylight-saving time. It advocates giving the Sun's position greater consideration in the organization of civil time. This is the project's stated motivation, not a claim that scientific measurement alone determines an ideal social time policy; other social and economic considerations exist.

By making the apparent solar time prominent and showing the civil–solar offset, TurryBoeing-SolarClock aims to prompt observers to ask why its displayed time differs from an ordinary clock.

### 1.2 Secondary aims

TurryBoeing-SolarClock also aims to encourage curiosity about astronomy, spaceflight and historical or personal anniversaries, and to display useful indoor and outdoor environmental information.

### 1.3 Background

The project originally explored a rotating **persistence-of-vision (POV)** display. This concept was later replaced by a fixed RGB LED matrix while retaining the central educational purpose.

### 1.4 Scope and terminology

- **Civil time:** local legal clock time, including the applicable time-zone and daylight-saving rules.
- **Local apparent solar time:** time defined by the Sun's apparent hour angle at the configured longitude; apparent solar noon corresponds to approximately 12:00:00.
- **Civil–solar offset:** `civil time − local apparent solar time`. A **positive** offset means civil time is ahead of solar time. Date rollover must be handled when comparing times.
- **Ticker:** a horizontally scrolling region used to present supplementary information.
- **Valid time reference:** a successfully acquired UTC reference from which the clock can continue advancing locally. Accuracy requirements remain to be defined.

Requirement identifiers are stable draft identifiers for this review; numbering is organizational and does not imply priority.

## 2. Functional requirements — TurryBoeing-SolarClock 1.0

### 2.1 Time and geographical configuration

**FR-001 — Apparent solar time.** The device shall calculate and display local apparent solar time for configured geographical coordinates. **Status: provisionally approved** (the choice of apparent rather than mean solar time remains provisional pending algorithm and precision review).

**FR-002 — Main clock layout.** The apparent solar time shall occupy the **upper-left primary area** of the matrix. **Status: approved in principle**.

**FR-003 — Time format.** The main clock shall use a 24-hour `HH:MM:SS` format. Its colon separators shall blink periodically; a 500 ms on/off cadence is a **desirable enhancement, not a mandatory acceptance criterion**. **Status: approved**.

**FR-004 — Configurable location.** Latitude and longitude shall be configurable without requiring a GPS receiver or on-device configuration interface for v1.0. **Status: approved**.

**FR-005 — Civil-time comparison.** The device shall calculate and communicate the civil–solar offset using the sign convention `civil − apparent solar`. The civil time need not remain constantly visible on the main display. The configured location shall use the correct civil UTC offset and applicable daylight-saving rules. For v1.0, time-zone selection is provisionally based on a documented, limited catalogue of supported zones; a full IANA database is **not** bundled. Unsupported zones and legislative changes require explicit handling and documentation. **Status: offset convention approved; limited-zone implementation approach provisionally selected (DEC-014); catalogue and maintenance policy pending**.

### 2.2 Supplementary ticker

**FR-006 — Ticker area and ordering.** A horizontally scrolling ticker shall occupy the **lower-left area**. In v1.0, eligible content shall be displayed in a **fixed cycle**, without dynamic event-priority reordering during normal operation. The cycle may be temporarily suspended for priority countdown events as defined in FR-018. **Status: approved**.

The ticker shall support the following content categories. The civil–solar offset is provisionally the first logical cycle item; full ordering, formatting and update cadence remain **not yet specified**:

| ID | Ticker content | Notes |
|---|---|---|
| FR-006.1 | Civil–apparent-solar offset | As defined in FR-005 |
| FR-006.2 | Countdown to a qualifying visible ISS pass | See FR-007 |
| FR-006.3 | Time elapsed since Apollo 11 “T1 Stay” authorization | Exact reference timestamp to be verified |
| FR-006.4 | Spaceflight, scientific, historical, international-day and user-configurable personal ephemerides | The mechanism/provider is a design decision, not a requirement |
| FR-006.5 | Time remaining until the next sunrise or sunset | Based on the configured location |
| FR-006.6 | Place on Earth having the smallest difference between local civil and solar time | Definition, search domain and data sources remain open |

**Ticker-caption handling (initial implementation policy).** The caption is separate from any signed time components displayed alongside it. Empty or absent captions shall not be presented as ephemerides: the ticker selection logic shall skip them and continue to the next eligible item, without becoming stuck if none qualify. The provisional maximum caption length is **64 characters**. Ephemeris-data generation should honor that limit; the display controller shall retain its own bounded copy and truncate overlength captions safely as a defensive fallback, without truncating the separately supplied time components. Encoding, byte capacity, visible truncation behavior and final limits shall be validated during implementation. **Status: behavior agreed; storage and validation details provisional.**

**FR-007 — ISS pass filtering.** The v1.0 ticker shall support the next ISS pass satisfying configurable visibility thresholds. Initial default proposals, **approved for the v1.0 specification**, are predicted apparent magnitude **≤ −2.5** (brighter is more negative) and **maximum elevation ≥ 50°**. Observability shall account for relevant illumination conditions, not only orbital geometry. The chosen pass-data source and prediction reliability remain open.

### 2.3 Environmental data

**FR-008 — Outdoor conditions.** The **upper-right** region shall show outdoor temperature and relative humidity obtained from an external source. **Status: approved**. WeatherAPI is the **selected weather provider for v1.0** (DEC-013), following comparative prototype tests. Outdoor pressure may be retrieved and stored for possible future use but is not required on the display. Provider response-field selection, validation and freshness must be handled explicitly. The provider choice is an implementation decision, not a permanent functional constraint.

**FR-009 — Indoor conditions.** The **lower-right** region shall show indoor temperature and relative humidity measured locally. **Status: approved**. The current hardware candidate is the BME280. Indoor pressure may be measured and retained without being displayed in v1.0.

### 2.4 Brightness and night behavior

**FR-010 — Automatic brightness.** Display brightness shall be adjustable automatically according to ambient light. **Status: approved**. The BH1750 is the current sensor candidate; control thresholds and smoothing remain open.

**FR-011 — Manual brightness.** The user shall be able to adjust display brightness manually. Manual adjustments shall modify the automatic brightness behavior without being immediately overridden by ambient-light regulation. The system shall continue responding to changes in ambient light while respecting the user's adjustment. **Status: approved in principle; detailed behavior pending evaluation**. The current prototype uses two pushbuttons on D0/D1 with 2-percentage-point increments. These implementation details are not fixed product requirements. The correction model, persistence across restarts, and interaction with night mode **remain to be defined and validated through practical testing**.

**FR-012 — Low-light and night-time display behavior.** During normal operation, ambient-light readings shall regulate display **brightness only**. Low ambient light during daytime or outside the configured overnight interval shall **not** by itself activate red/orange colors or a night display mode; the clock shall retain its normal color scheme, subject to a configurable normal-mode minimum brightness and the manual correction in FR-011.

The system shall support a configurable **solar-time-based overnight interval**, independent of the instantaneous BH1750 reading. Within that interval, the display may operate in a very dim red/orange mode (`NIGHT_DIM`) or be turned off (`NIGHT_OFF`), according to configuration. Outside that interval it uses `NORMAL`. If no valid time reference has been acquired, night scheduling cannot be evaluated; the display shall fall back to `NORMAL` brightness control and the no-time indication from FR-014.

The overnight schedule, color, minimum brightness, ambient-light smoothing, transition rules and interactions with manual correction remain to be defined and tested. **Status: revised behavior approved in principle; thresholds and detailed configuration pending evaluation**.

### 2.5 Startup and degraded operation

**FR-013 — Startup visual test.** On startup, the matrix shall display a brief visual test/animation before transitioning to the normal screen or the no-time-reference state. The sequence should help reveal color-channel or pixel defects. **Status: approved; pattern and duration open**.

**FR-014 — No valid time at startup.** If no valid time reference has ever been acquired since startup, the main clock shall display `88:88:88` with **steady (non-blinking) colons**, rather than a fabricated time. Without a valid time reference, solar-scheduled night mode shall not be activated (FR-012). **Status: approved**.

**FR-015 — Degraded offline operation.** Where a valid time reference exists, loss of Wi-Fi, Internet access or an external provider shall not disable functions that can still operate locally. The device shall retain its locally advancing UTC reference during temporary NTP loss (holdover). Last-known external information may be retained, but stale information shall not be presented as freshly updated. Data freshness is assessed separately for indoor and outdoor measurements and for ephemerides.

**Environmental data presentation.** Indoor and outdoor measurements shall be evaluated independently. Valid, sufficiently recent measurements shall be displayed normally. When new measurements are unavailable, the last-known valid values may remain visible, provided that stale values are clearly distinguished from current measurements by a discreet visual marker (e.g., `*` or `·`). If no usable measurements are available, the corresponding display area shall show an unavailable-data indication rather than potentially misleading numerical values. Freshness thresholds, the maximum retention period, the final visual marker and the unavailable-data representation shall be determined and validated during implementation. **Status: approved in principle; detailed freshness thresholds and display conventions pending implementation validation.**

**FR-016 — Diagnostic indicator.** A **single discreet multicolor dot** in a screen corner shall indicate the most important actionable issue. Multiple underlying errors may be tracked internally; shared root causes should not create redundant visual alarms. When healthy, the dot may remain off. **Status: approved in principle; colors, location and priority mapping open**.

Potential diagnoses: Wi-Fi disconnected; Wi-Fi connected without usable IP; external network unavailable; NTP reference aging/unavailable; weather provider unavailable; ephemerides or orbital-data provider unavailable. The model must distinguish an isolated failed refresh from loss of useful functionality.

**FR-017 — NTP warning threshold.** Following an initial valid sync, an isolated failed NTP refresh shall not immediately cause a visible NTP warning. A **24-hour age since the last successful synchronization** is the **provisionally approved warning threshold**. The current **12-hour NTP-check interval is provisional and subject to review**. No valid time since boot constitutes a distinct error condition. **Status: provisional**.

**FR-018 — Priority event countdown.** When a qualifying countdown event approaches within a configurable time threshold, the normal ticker scrolling shall be temporarily suspended after the currently displayed message has fully exited the screen. A static countdown identifying the upcoming event shall then be displayed and updated until the event occurs or the priority-display condition ends, after which normal ticker operation shall resume.

The initial countdown threshold is provisionally proposed as 2–3 minutes. Eligibility criteria, exact activation and termination rules, handling of overlapping events, and resumption behavior remain to be defined. **Status: approved in principle; detailed behavior pending evaluation.**

## 3. Non-functional requirements and constraints

**NFR-001 — Display continuity (non-critical).** Network operations may temporarily interrupt software-driven HUB75 refresh, clock presentation and button handling. For v1.0, brief interruptions during scheduled updates are acceptable **provided normal display and input operation resume automatically after the operation completes or fails, without a hardware reset or user intervention**. The displayed time shall catch up to the current valid time reference rather than continuing from a frozen display value. Network operations shall not block indefinitely; interruptions should be minimized without disproportionate implementation complexity. **Status: approved design compromise; failure/recovery testing and maximum acceptable timeout thresholds pending**.

**Observed baselines:** On 6 November 2026, direct `WiFiSSLClient` WeatherAPI requests completed in approximately **1.38 seconds on average in two successful Vigo-area trials**, versus approximately **3.8 seconds** for successful Open-Meteo requests. On 23–24 November, `ArduinoHttpClient` over the same SSL transport returned HTTP 200 and valid WeatherAPI JSON: approximately **1.3–1.5 s** for typical `Content-Length` responses, and **2.4–2.5 s** for `chunked` responses with a 1,000 ms stream timeout. A 200 ms experimental timeout reduced observed chunked times to approximately **1.6 s**, but was not approved as a robust production setting. These figures are **prototype observations, not guarantees or release acceptance limits**. Normal button response may be delayed during a blocking operation; operation after recovery remains a requirement.

**NFR-002 — Time accuracy.** Apparent solar time calculation and clock drift shall meet accuracy tolerances to be defined. **Status: open**.

**NFR-003 — Robustness.** The system shall recover appropriately from transient connectivity failures and retain usable data where safe. Retry policies, timeouts, recovery procedures and persistence requirements are **open**.

**NFR-004 — Understandable diagnostics.** Visual status codes and their meanings shall be documented for users. **Status: approved objective; specific mappings open**.

**NFR-005 — Sensitive configuration.** Wi-Fi credentials, weather API keys and personal coordinates shall not be committed as real values to the public repository or exposed in diagnostic logs. The project currently uses a committed `SolarClockConfig.h.example` and ignores the local `SolarClockConfig.h`. Public examples shall use safe placeholder values. **Status: established project practice**.

### 3.1 Current v1.0 platform constraints

- Arduino UNO R4 WiFi: Renesas RA4M1 as the main application processor; ESP32-S3 for network support.
- 64×32 HUB75 RGB LED matrix, approximately 160×80 mm (Waveshare P2.5).
- HUB75nano display library with local brightness-control modifications, currently documented separately.
- PlatformIO with VS Code.
- Main I²C pins A4/A5 are already occupied by the matrix; sensors are planned on the separate `Wire1` bus through Qwiic-compatible connectors.
- BME280 (indoor conditions), BH1750 (ambient light) and two brightness pushbuttons are part of the working hardware plan. Current sensor prototypes use `Wire1` on the Qwiic-compatible I²C connection; the BH1750 is intended for continuous high-resolution mode.

These reflect the **current prototype platform**. They should not be confused with functional requirements that must hold for every future hardware revision.

## 4. Deferred functionality

### TurryBoeing-SolarClock 1.0+

**FR-F01 — Next-event area.** A region **below the main time and above the ticker**, if feasible in the final layout, may highlight the **chronologically nearest qualifying upcoming event**, independent of the ticker's current item. Examples include sunrise, sunset and qualified orbital passes. The event remains eligible for the ticker. **Status: deferred**.

**FR-F02 — Internet Time (Swatch beats).** The ticker may display the current Swatch Internet Time (`@beats`) as an alternative representation of time. The value shall be calculated from the device's valid UTC time reference using 1,000 beats per day and the Biel Mean Time (UTC+1) reference, without seasonal daylight-saving adjustments. This optional feature would complement the apparent solar-time display and encourage reflection on alternative conventions for representing and communicating time. **Status: deferred to TurryBoeing-SolarClock 1.0+; implementation and presentation details open**.

### Future / NG candidates

- Additional observable orbital objects, potentially Tiangong and Hubble, with object-appropriate visibility settings.
- Launch/event countdown integrations, potentially including Starship, subject to trustworthy schedule data.
- Alternative hardware platforms, an RTOS or other concurrency mechanisms **only if justified by evidence**.

No commitment is made to implementing these in v1.0.

## 5. Architecture investigation and unresolved issues

**ARCH-001 — Blocking communications (medium-priority residual risk).** The prototype uses synchronous HTTPS operations that temporarily interrupt HUB75 refresh. Comparative connection and end-to-end request benchmarks led to selection of WeatherAPI (DEC-013) and the explicit acceptance of brief, recoverable interruptions for v1.0 (NFR-001). **The normal-success display interruption is an accepted limitation, not an unresolved demand for strict concurrency.**

**Status: partially mitigated; abnormal network failure handling and recovery remain unverified.** Before v1.0 acceptance, validate connection failures, DNS/provider failures, response timeouts, restoration of display and button operation, time-reference continuity, and retention/age labeling of last-known weather data. Set practical maximum blocking/timeout limits from test results; never allow indefinite blocking.

**Remaining validation activities:**

1. Test loss of Wi-Fi/Internet connectivity, unavailable weather provider and slow or incomplete responses.
2. Confirm that the display and buttons resume automatically without hardware reset after both successful and failed attempts.
3. Confirm correct clock presentation after recovery and appropriate preservation/age labeling of last valid weather data.
4. Measure worst observed interruption durations and define practical timeout and retry acceptance criteria.
5. Revisit nonblocking/cooperative solutions, RTOS scheduling or alternative hardware only if the accepted behavior proves inadequate. **FreeRTOS is not selected for v1.0.**

**ARCH-002 — Timekeeping and scheduling.** UTC shall be acquired via NTP and advanced locally using `millis()`; the internal Arduino RTC was tested and excluded because of observed drift. The proposed `TimeSyncStatus` states are `SYNCHRONIZED`, `HOLDOVER` (an earlier valid NTP reference remains available) and `UNAVAILABLE` (none obtained since startup). The current 12-hour NTP-check interval and 24-hour age warning are provisional (FR-017); failed-attempt retry cadence, holdover precision and 49.7-day `millis()` wraparound handling remain open.

`TimeController` owns apparent-solar-time calculation and civil-time conversion; `SolarTime` is a simple data model (hour, minute, second), not an independent astronomy engine. Civil-time conversion is provisionally implemented with `jchristensen/Timezone`, using explicitly maintained rule presets rather than a complete bundled IANA time-zone database (DEC-014). In the 23 November UNO R4 WiFi prototype, compilation and both spring/autumn DST transitions were observed correct for Madrid (`CET`/`CEST`) and San Antonio (`CST`/`CDT`, `America/Chicago`). An initial test program using Timezone occupied 2,620 B static RAM and 36,596 B flash; these are whole-program figures, **not** the library's isolated cost. The catalogue is provisionally selectable through `SolarClockConfig.h`, with advanced user-defined rules deferred. Legislative changes and unsupported zones remain an explicit maintenance limitation.

The current scheduling design renews remote ephemeris collections when the **local apparent solar date** changes at solar midnight, with retry if the fetch fails or if the date changes while offline; it must not rely on a request at exactly 00:00:00. The remote collection's declared date must match the target solar date before replacement. Existing valid data may be retained for recovery but must not be displayed as current when stale. Astronomical sunrise/sunset are to be computed locally. **Status: time-zone prototype validated for two rule sets; scheduling, solar algorithms and maintenance policy pending.**

**ARCH-003 — Provider data handling.** WeatherAPI is selected for v1.0. `ArduinoHttpClient` over `WiFiSSLClient` and `ArduinoJson` have passed an initial PlatformIO/UNO R4 WiFi integration prototype: HTTP 200, complete 356/377-byte responses with `Content-Length` and `Transfer-Encoding: chunked`, and validated extraction of outdoor temperature, humidity and pressure. The final test program occupied **4,972 B static RAM (15.2%)** and **64,728 B flash (24.7%)**; these are whole-program values and exclude peak dynamic-memory usage. HTTP `responseBody()` uses a full-body `String`; the final design must bound response size, check JSON structure and required/optional fields, handle incomplete bodies and document the transient allocation risk.

The `chunked` `responseBody()` path had an observed approximately one-second read timeout penalty under the 1,000 ms stream timeout. The 200 ms timeout experiment improved speed but cannot alone guarantee completeness under slow delivery. A reliable production termination/timeout policy remains open. `WeatherAPI` response fields depend on account/API-key dashboard configuration: disabling outdoor pressure caused the otherwise valid JSON to omit `pressure_mb`; re-enabling it made subsequent requests include the field without firmware changes. Determine which fields are essential for screen output, which may be missing, and how missing optional fields affect data validity. The response's `location.tz_id`/`localtime` may support diagnostics or a cross-check of civil-time conversion, **not** replace NTP timekeeping or the device's offline zone rules. Multiple-provider aggregation remains optional and is not selected for v1.0. **Status: integration prototype passed; bounding, failure modes and final parsing strategy pending.**

**ARCH-004 — Physical integration.** Design the enclosure after confirming component placement, power, thermal effects on indoor readings, connector access, light-sensor exposure and button ergonomics.

**ARCH-005 — Software design.** The preliminary UML class/dependency review was completed on 23 November 2026; the existing editable Dia diagram remains the working source, accompanied by a simplified dependency-view SVG. The UML is **frozen provisionally**, not an immutable final contract; implementation findings can justify later changes. `Main` coordinates initialization, update cycles and display content. `MatrixController` renders the clock, weather, ticker and a single diagnostic indicator; it does not directly depend on event/time-domain controllers. `TickerController` selects ticker content and presentation mode; `Main` conveys that state to `MatrixController`, preserving the absence of a direct `TickerController` → `MatrixController` dependency. `EphemerideController` maintains an ephemeris collection, including externally obtained ISS predictions, and schedules daily refresh by apparent solar date. `TimeController` manages the NTP/`millis()` time reference, civil conversion, solar calculations and a `SolarTime` data object. `NetworkController` manages connectivity and transport rather than interpreting provider JSON; `WeatherController` manages indoor/outdoor sampling and provider parsing. `BrightnessController` combines BH1750 readings, button correction and solar-scheduled night mode.

The provisional startup order is hardware/matrix and startup test, then network, time, brightness, weather, ephemerides and ticker; `Main` coordinates the overall sequence. Preliminary controller cadences: Wi-Fi reconnect retry around two minutes, BH1750 sampling around five seconds, BME280 around one minute, WeatherAPI around thirty minutes, NTP approximately every twelve hours (all subject to implementation validation). The internal data-model names include `SolarTime`, `Weather`, `Ephemeride` and `Ticker`, with `TimeSyncStatus`, `BrightnessMode`, `TickerMode` and diagnostic enums. No new mandatory UML components are introduced for HTTP/JSON or time-zone rule libraries. Initialization resilience, countdown edge cases, final signatures, runtime memory and error handling remain open. Design shall respect NFR-001/DEC-012; concurrency mechanisms shall not be added without evidence. **Status: preliminary UML review completed; implementation-level validation pending.**

## 6. Validation and acceptance planning

The following checks are **candidates**, not yet a signed-off test plan:

| Area | Suggested acceptance observation | Status |
|---|---|---|
| Main clock | Correct apparent solar time for reference date/location test cases | Test references pending |
| Offset | Correct signed civil–solar difference across DST changes | Pending |
| Time zones | Confirm selected Timezone rule presets on UNO R4 WiFi, including DST changes, unsupported zones and future legislative updates | Madrid and San Antonio transitions passed; catalogue/maintenance pending |
| Priority ticker | Finish the current scrolling message before showing a static countdown; restore normal cycle afterward; test threshold and event-overlap edge cases (FR-018) | Pending |
| Buttons | Increment/decrement without exceeding valid brightness bounds | Functionally tested in prototype |
| Brightness | Repeatable 0% ↔ visible transitions; stable colors and refresh | Initial tests passed; long-run test pending |
| No time | `88:88:88` with fixed separators before first valid sync | Pending implementation |
| Connectivity | Brief display interruption during successful network updates; automatic display/button recovery and clock catch-up after success or failure; bounded timeout behavior | HTTP+JSON integration tested (~1.3–1.5 s Content-Length; ~2.4–2.5 s chunked with 1 s timeout); **failure cases and limits pending** |
| HTTP/JSON | Parse both Content-Length and chunked WeatherAPI replies, validate required fields, bound memory and reject incomplete/invalid input | Both response forms and 3 weather fields passed; bounded-memory/failure tests pending |
| Ephemerides | Refresh remote collection at solar date change, validate collection date and avoid stale presentation | Scheduling and date-matching pending |
| Night mode | Low daylight ambient light changes brightness only; solar-scheduled NIGHT_DIM/NIGHT_OFF; no-time fallback NORMAL | Revised behavior agreed; runtime tests pending |
| ISS | Filter passes by configurable thresholds and visibility rules | Data source and test cases pending |
| Sensors | Valid indoor readings and calibrated automatic brightness | Pending sensor tests |
| Startup | Short RGB/pixel test sequence | Pending implementation |

## 7. Decision register

| Decision | Summary | Status |
|---|---|---|
| DEC-001 | Use local **apparent** solar time | Provisionally approved |
| DEC-002 | Four display regions: main solar time, ticker, outdoor and indoor conditions | Approved in principle |
| DEC-003 | ISS for v1.0; default magnitude ≤ −2.5, max elevation ≥ 50°, configurable; other objects deferred | Approved |
| DEC-004 | Fixed ticker cycle for v1.0; dedicated next-event area deferred to 1.0+ | Approved |
| DEC-005 | Civil–solar offset = civil time − apparent solar time | Approved |
| DEC-006 | `HH:MM:SS`, blinking separators; 500 ms period optional | Approved |
| DEC-007 | Location configurable by latitude/longitude | Approved |
| DEC-008 | Continue locally when offline; one multicolor diagnostic dot | Approved in principle |
| DEC-009 | NTP warning at 24h since last successful sync; 12h polling provisional | Provisionally approved |
| DEC-010 | No time at startup: `88:88:88`, steady colons | Approved |
| DEC-011 | Short visual matrix test on startup | Approved |
| DEC-012 | Accept brief, automatically recoverable display interruptions during synchronous network operations in v1.0; prioritize bounded timeouts, reliable recovery and proportionate complexity over strict display continuity. Cooperative/nonblocking improvements deferred unless justified; FreeRTOS not selected for v1.0. | Approved design direction |
| DEC-013 | Select WeatherAPI as the v1.0 outdoor weather provider after HTTPS latency, global coordinate coverage, response structure and data-access evaluation; protect API key in local configuration. Pirate Weather remains an evaluated alternative. | Approved |
| DEC-014 | Convert UTC to civil time in `TimeController`, honoring applicable DST rules. AceTime 4.1.0 rejected at compilation (`ArduinoCore-API` unsupported on UNO R4 WiFi). `jchristensen/Timezone` passed Madrid and San Antonio spring/autumn transition tests and is the provisional v1.0 candidate. It uses explicitly maintained rule presets, **not** a full built-in IANA database. Use a small documented catalogue selected from `SolarClockConfig.h`; advanced custom rules deferred. Preserve NTP/`millis()` timekeeping; internal RTC excluded. | Provisional selection; zone coverage, licensing and rule maintenance pending |
| DEC-015 | In normal mode, BH1750 light level changes brightness only. Dim red/orange (`NIGHT_DIM`) or off (`NIGHT_OFF`) applies only within a configured solar-time overnight interval. Without valid UTC, use `NORMAL` brightness regulation plus `88:88:88`. Supersedes the low-light color-switch text of SRS v0.4. | Revised behavior approved in principle; thresholds open |
| DEC-016 | Provisionally use `ArduinoHttpClient` with `WiFiSSLClient` and `ArduinoJson` for v1.0 WeatherAPI transport/parsing. UNO R4 WiFi prototype received HTTP 200 in both length-delimited and chunked modes and parsed temperature, humidity and pressure. Full-body `String`, dynamic-memory usage, bounded input, chunked timeout and fault recovery require validation. | Prototype validated; implementation safeguards pending |
| DEC-017 | Renew the remote ephemeris collection when apparent solar date changes; validate the remote collection date before replacement, retry failures and prevent stale collection presentation. Locally calculated sunrise/sunset remain available without the provider. | Design direction agreed; implementation pending |
| DEC-018 | Preserve preliminary UML class/dependency review as the current architecture baseline. `TimeController` owns solar computations; `SolarTime` is a data model. Do not add transport/JSON/time-zone-library dependencies as new UML components merely because the prototype uses them. | Preliminary review complete; implementation may require revision |

## 8. Next review topics

1. Network failure/timeout validation, recovery behavior, peak dynamic memory and acceptable maximum interruption duration (NFR-001 / ARCH-001 / ARCH-003).
2. Finalize the limited civil-time rule catalogue, user configuration (`SolarClockConfig.h`), zone-rule maintenance and apparent-solar-time accuracy (DEC-014).
3. Exact ticker contents and ordering, solar-midnight ephemeris renewal, caption size/encoding and truncation tests, invalid-caption skipping, unavailable-data behavior and priority-countdown edge cases (FR-006 / FR-018 / DEC-017); investigate the place with minimum civil–solar difference (FR-006.6).
4. Network service freshness thresholds and diagnostic severity/color mapping.
5. Night-mode schedule, manual correction, smoothing, brightness calibration and sensor behavior (FR-011 / FR-012).
6. Enclosure concept and eventual physical design.

---

*This document is a working requirements draft for TurryBoeing-SolarClock. Its contents reflect the project's current design decisions; unresolved details are explicitly identified as provisional or open.*