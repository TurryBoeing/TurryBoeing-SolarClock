# TurryBoeing-SolarClock — Software Requirements Specification (SRS)

**Document version:** 0.4 (review draft)  
**Date:** 13 November 2026  
**Target release:** TurryBoeing-SolarClock 1.0  
**Status:** Under review — not a final implementation specification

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

**FR-005 — Civil-time comparison.** The device shall calculate and communicate the civil–solar offset using the sign convention `civil − apparent solar`. The civil time need not remain constantly visible on the main display. The correct legal time zone and daylight-saving rules for the selected location must be resolved. **Status: offset convention approved; IANA-based time-zone approach approved in principle (DEC-014); implementation pending validation**.

### 2.2 Supplementary ticker

**FR-006 — Ticker area and ordering.** A horizontally scrolling ticker shall occupy the **lower-left area**. In v1.0, eligible content shall be displayed in a **fixed cycle**, without dynamic event-priority reordering during normal operation. The cycle may be temporarily suspended for priority countdown events as defined in FR-018. **Status: approved**.

The ticker shall support the following content categories. Their exact ordering, formatting and update cadence are **not yet specified**:

| ID | Ticker content | Notes |
|---|---|---|
| FR-006.1 | Civil–apparent-solar offset | As defined in FR-005 |
| FR-006.2 | Countdown to a qualifying visible ISS pass | See FR-007 |
| FR-006.3 | Time elapsed since Apollo 11 “T1 Stay” authorization | Exact reference timestamp to be verified |
| FR-006.4 | Spaceflight, scientific, historical, international-day and user-configurable personal ephemerides | The mechanism/provider is a design decision, not a requirement |
| FR-006.5 | Time remaining until the next sunrise or sunset | Based on the configured location |
| FR-006.6 | Place on Earth having the smallest difference between local civil and solar time | Definition, search domain and data sources remain open |

**FR-007 — ISS pass filtering.** The v1.0 ticker shall support the next ISS pass satisfying configurable visibility thresholds. Initial default proposals, **approved for the v1.0 specification**, are predicted apparent magnitude **≤ −2.5** (brighter is more negative) and **maximum elevation ≥ 50°**. Observability shall account for relevant illumination conditions, not only orbital geometry. The chosen pass-data source and prediction reliability remain open.

### 2.3 Environmental data

**FR-008 — Outdoor conditions.** The **upper-right** region shall show outdoor temperature and relative humidity obtained from an external source. **Status: approved**. WeatherAPI is the **selected weather provider for v1.0** (DEC-013), following comparative prototype tests. The provider choice is an implementation decision, not a permanent functional constraint.

**FR-009 — Indoor conditions.** The **lower-right** region shall show indoor temperature and relative humidity measured locally. **Status: approved**. The current hardware candidate is the BME280.

### 2.4 Brightness and night behavior

**FR-010 — Automatic brightness.** Display brightness shall be adjustable automatically according to ambient light. **Status: approved**. The BH1750 is the current sensor candidate; control thresholds and smoothing remain open.

**FR-011 — Manual brightness.** The user shall be able to adjust display brightness manually. Manual adjustments shall modify the automatic brightness behavior without being immediately overridden by ambient-light regulation. The system shall continue responding to changes in ambient light while respecting the user's adjustment. **Status: approved in principle; detailed behavior pending evaluation**. The current prototype uses two pushbuttons on D0/D1 with 2-percentage-point increments. These implementation details are not fixed product requirements. The correction model, persistence across restarts, and interaction with night mode **remain to be defined and validated through practical testing**.

**FR-012 — Low-light and night-time display behavior.** The system shall automatically adapt its display presentation to low ambient-light conditions, regardless of whether the Sun is above or below the horizon. When the ambient light measured by the BH1750 falls below a configurable threshold, the display shall switch to a very low brightness level and use a dim red or orange color scheme. When sufficient ambient light is detected, the display shall return to its normal color scheme and brightness control, including the manual adjustment behavior defined in FR-011.

The system shall also support a configurable overnight time interval during which the display shall remain off or operate at minimum brightness with a dim red or orange color scheme, independently of ambient-light conditions. The behavior of manual controls during this interval remains to be defined.

Ambient-light thresholds, color selection, minimum brightness, overnight schedule, priority rules and interaction with manual brightness adjustments remain to be defined and validated through practical testing. **Status: behavior approved in principle; detailed configuration and interaction rules pending evaluation**.

### 2.5 Startup and degraded operation

**FR-013 — Startup visual test.** On startup, the matrix shall display a brief visual test/animation before transitioning to the normal screen or the no-time-reference state. The sequence should help reveal color-channel or pixel defects. **Status: approved; pattern and duration open**.

**FR-014 — No valid time at startup.** If no valid time reference has ever been acquired since startup, the main clock shall display `88:88:88` with **steady (non-blinking) colons**, rather than a fabricated time. **Status: approved**.

**FR-015 — Degraded offline operation.** Where a valid time reference exists, loss of Wi-Fi, Internet access or an external provider shall not disable functions that can still operate locally. Last-known external information may be retained, but stale information shall not be presented as freshly updated. **Status: approved in principle; data-validity policy open**.

**FR-016 — Diagnostic indicator.** A **single discreet multicolor dot** in a screen corner shall indicate the most important actionable issue. Multiple underlying errors may be tracked internally; shared root causes should not create redundant visual alarms. When healthy, the dot may remain off. **Status: approved in principle; colors, location and priority mapping open**.

Potential diagnoses: Wi-Fi disconnected; Wi-Fi connected without usable IP; external network unavailable; NTP reference aging/unavailable; weather provider unavailable; ephemerides or orbital-data provider unavailable. The model must distinguish an isolated failed refresh from loss of useful functionality.

**FR-017 — NTP warning threshold.** Following an initial valid sync, an isolated failed NTP refresh shall not immediately cause a visible NTP warning. A **24-hour age since the last successful synchronization** is the **provisionally approved warning threshold**. The current **12-hour NTP-check interval is provisional and subject to review**. No valid time since boot constitutes a distinct error condition. **Status: provisional**.

**FR-018 — Priority event countdown.** When a qualifying countdown event approaches within a configurable time threshold, the normal ticker scrolling shall be temporarily suspended after the currently displayed message has fully exited the screen. A static countdown identifying the upcoming event shall then be displayed and updated until the event occurs or the priority-display condition ends, after which normal ticker operation shall resume.

The initial countdown threshold is provisionally proposed as 2–3 minutes. Eligibility criteria, exact activation and termination rules, handling of overlapping events, and resumption behavior remain to be defined. **Status: approved in principle; detailed behavior pending evaluation.**

## 3. Non-functional requirements and constraints

**NFR-001 — Display continuity (non-critical).** Network operations may temporarily interrupt software-driven HUB75 refresh, clock presentation and button handling. For v1.0, brief interruptions during scheduled updates are acceptable **provided normal display and input operation resume automatically after the operation completes or fails, without a hardware reset or user intervention**. The displayed time shall catch up to the current valid time reference rather than continuing from a frozen display value. Network operations shall not block indefinitely; interruptions should be minimized without disproportionate implementation complexity. **Status: approved design compromise; failure/recovery testing and maximum acceptable timeout thresholds pending**.

**Observed baseline (6 November 2026):** WeatherAPI requests completed in approximately **1.38 seconds on average in two successful Vigo-area trials**, compared with approximately **3.8 seconds** for successful Open-Meteo requests. These are measurements of the prototype, **not guarantees or release acceptance limits**. Normal button response may be delayed during a blocking operation; operation after recovery remains a requirement.

**NFR-002 — Time accuracy.** Apparent solar time calculation and clock drift shall meet accuracy tolerances to be defined. **Status: open**.

**NFR-003 — Robustness.** The system shall recover appropriately from transient connectivity failures and retain usable data where safe. Retry policies, timeouts, recovery procedures and persistence requirements are **open**.

**NFR-004 — Understandable diagnostics.** Visual status codes and their meanings shall be documented for users. **Status: approved objective; specific mappings open**.

**NFR-005 — Sensitive configuration.** Wi-Fi credentials, weather API keys and personal coordinates shall not be committed as real values to the public repository or exposed in diagnostic logs. The project currently uses a committed `SolarClockConfig.h.example` and ignores the local `SolarClockConfig.h`. **Status: established project practice**.

### 3.1 Current v1.0 platform constraints

- Arduino UNO R4 WiFi: Renesas RA4M1 as the main application processor; ESP32-S3 for network support.
- 64×32 HUB75 RGB LED matrix, approximately 160×80 mm (Waveshare P2.5).
- HUB75nano display library with local brightness-control modifications, currently documented separately.
- PlatformIO with VS Code.
- Main I²C pins A4/A5 are already occupied by the matrix; sensors are planned on the separate `Wire1` bus through Qwiic-compatible connectors.
- BME280 (indoor conditions), BH1750 (ambient light) and two brightness pushbuttons are part of the working hardware plan.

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

**ARCH-002 — Timekeeping and scheduling.** The UTC time reference is obtained via NTP and advanced locally using `millis()`. The proposed time-reference states are synchronized, holdover (a valid earlier reference remains available) and unavailable (no valid reference since boot). The current 12-hour NTP-check interval and 24-hour warning threshold are provisional (FR-017). Confirm failed-attempt retry cadence, holdover accuracy, `millis()` wraparound handling and daily data refresh triggers; calendar-day changes should not require a request at one exact second. Per DEC-014, `TimeController` shall handle UTC-to-civil-time conversion using IANA time-zone rules, while `SolarTime` remains independent. AceTime is a candidate pending a PlatformIO/UNO R4 WiFi prototype, including memory measurements, DST transition tests and bundled-rule version checks. **Status: design direction established; validation and scheduling details pending**.

**ARCH-003 — Provider data handling.** Implement complete HTTP reception (including `Transfer-Encoding: chunked`), response framing, bounded-memory JSON validation, error handling, fallbacks and stale-data indicators. WeatherAPI is selected for v1.0. Its response-field settings are associated with the API key and shall be documented as part of the expected JSON contract; fields observed in responses may persist despite dashboard exclusions. Multiple-provider aggregation remains optional and is not selected for v1.0.

**ARCH-004 — Physical integration.** Design the enclosure after confirming component placement, power, thermal effects on indoor readings, connector access, light-sensor exposure and button ergonomics.

**ARCH-005 — Software design.** An initial UML component structure has been drafted and responsibilities provisionally assigned; it is **not yet a final class or interface specification**. `Main` coordinates controllers, `MatrixController` handles rendering and animation without depending on time or event domain controllers, and `TickerController` selects ticker content and presentation mode. `Main` passes ticker presentation instructions to `MatrixController`, preserving the absence of a direct `TickerController` → `MatrixController` dependency. `EphemerideController` is responsible for obtaining and maintaining predicted ISS passes; ticker presentation uses those predictions rather than discovering passes during rendering. `TimeController` handles the UTC reference and civil-time conversion (DEC-014); `SolarTime` performs astronomical calculations independently of configuration and time-zone policy. Controllers are expected to maintain their own update cadences and relevant recovery policies, with `Main` coordinating their execution. Interfaces, initialization order, update scheduling, countdown edge cases and final UML validation remain open. The design shall respect the accepted synchronous-network behavior (NFR-001 / DEC-012) without introducing additional components or concurrency mechanisms without justification. **Status: preliminary architecture drafted; details pending review and implementation tests**.

## 6. Validation and acceptance planning

The following checks are **candidates**, not yet a signed-off test plan:

| Area | Suggested acceptance observation | Status |
|---|---|---|
| Main clock | Correct apparent solar time for reference date/location test cases | Test references pending |
| Offset | Correct signed civil–solar difference across DST changes | Pending |
| Time zones | Validate UTC-to-civil conversion and DST transitions for representative IANA zones; measure AceTime compatibility and resource use on UNO R4 WiFi | Candidate library pending prototype |
| Priority ticker | Finish the current scrolling message before showing a static countdown; restore normal cycle afterward; test threshold and event-overlap edge cases (FR-018) | Pending |
| Buttons | Increment/decrement without exceeding valid brightness bounds | Functionally tested in prototype |
| Brightness | Repeatable 0% ↔ visible transitions; stable colors and refresh | Initial tests passed; long-run test pending |
| No time | `88:88:88` with fixed separators before first valid sync | Pending implementation |
| Connectivity | Brief display interruption during successful network updates; automatic display/button recovery and clock catch-up after success or failure; bounded timeout behavior | Successful WeatherAPI interruptions observed (~1.4–1.6 s); **failure cases and limits pending** |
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
| DEC-014 | Use IANA time-zone rules for UTC-to-civil-time conversion, including DST, managed by TimeController. SolarTime remains independent of time-zone configuration. Evaluate AceTime as the primary library candidate; UNO R4 WiFi compatibility, memory usage, DST correctness and bundled time-zone data require prototype validation before adoption. The existing NTP/millis() timekeeping approach remains unchanged; the internal RTC is excluded. | Approved design direction; AceTime pending validation |

## 8. Next review topics

1. Network failure/timeout validation, recovery behavior and acceptable maximum interruption duration (NFR-001 / ARCH-001).
2. Validate AceTime on UNO R4 WiFi (DEC-014), select time-zone configuration, and review solar-time accuracy.
3. Exact ticker contents, formatting, ordering, unavailable-data behavior, and priority-countdown edge cases (FR-018).
4. Network service freshness thresholds and diagnostic severity/color mapping.
5. Brightness behavior, nighttime mode and sensor calibration.
6. Enclosure concept and eventual physical design.

---

*This document is a working requirements draft for TurryBoeing-SolarClock. Its contents reflect the project's current design decisions; unresolved details are explicitly identified as provisional or open.*