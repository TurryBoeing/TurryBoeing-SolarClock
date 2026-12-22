# SolarClock — Ephemerides JSON and server workflow

**Design note — v0.1 (draft)**  
**Date:** 22 December 2026  
**Status:** Discussion baseline, not a finalized protocol or SRS amendment.

## 1. Purpose

Define a simple external JSON workflow to supply SolarClock with historical, scientific, spaceflight and personal ephemerides, and later with predicted visible ISS passes. Keep orbit prediction and JSON authoring off the Arduino UNO R4 WiFi.

## 2. Decisions agreed

- An ephemerides **source JSON covers one calendar month**, authored manually or through a private PHP form. The owner reviews the contents before publication.
- A **separate PHP endpoint**, called by SolarClock, reads that source file and returns **one combined JSON response**. The intended later behavior is to fetch and add recent orbital pass predictions to the response.
- **Do not overwrite the monthly source JSON** merely to inject calculated passes; construct the response in memory so historical entries remain intact.
- SolarClock normally requests the combined response roughly **once every 24 hours**. At **solar midnight**, `EphemerideController` renews the selection for the new solar date from the data it has; fetching data and switching the displayed date are distinct actions.
- The current `EphemerideController` remains responsible for loading, validating and selecting ephemerides; `TickerController` owns the scrolling/priority countdown behavior; `NetworkController` handles network transport; `TimeController` supplies time and solar date. No additional Arduino controller is required solely for orbital passes.
- `priorityDisplay` and `recurrence` are **not** JSON fields. Priority is determined dynamically; recurrence can be handled by the future JSON authoring tool.
- Captions are in **English**, initially **ASCII-only**, with the provisional limit of **64 characters**. Length measured in bytes versus characters still needs to be specified and validated.
- The hosted URL and optional HTTP Basic Auth credentials remain private. If Basic Auth is used, require HTTPS and dedicated read-only credentials in the ignored `SolarClockConfig.h`. Never commit credentials.
- ISS for v1.0; Tiangong and other objects are future possibilities. **Starlink is excluded by project preference.**

## 3. Initial JSON shape

The January 2027 English example contains 37 `EVENT` entries. The baseline structure is:

```json
{
    "schemaVersion": 1,
    "period": "2027-01",
    "events": [
        {
            "type": "EVENT",
            "caption": "Public Domain Day",
            "dateTime": "2027-01-01T00:00:00Z",
            "displayOrder": 2
        }
    ]
}
```

This is a **format proposal**, not yet a complete API contract. `type` is expected to accept `EVENT`, `COUNTDOWN` and `ELAPSED`. `dateTime` is written in ISO 8601 format with a `Z` suffix; countdown/elapsed entries refer to precise UTC instants. For **all-day `EVENT` entries**, `00:00:00Z` is currently a **date marker convention**: the date portion is used as the intended calendar date, not treated as the actual start instant at solar midnight. This semantic distinction must be documented and tested before implementation.

`displayOrder` determines ordering among selected entries; exact tie-breaking and whether values restart for each day remain implementation decisions. All-day events are tied to the **solar date**, not UTC midnight. A countdown may need to become eligible **before its target date**, so selection cannot simply match every entry's date to the current day.

## 4. Orbital pass enrichment — proposed, not implemented

1. SolarClock sends a request to the read-only PHP endpoint.
2. PHP reads and validates the monthly source JSON.
3. PHP obtains *recent* ISS pass predictions from a suitable provider or from a server-side orbital calculation tool, then filters or marks visibility data.
4. PHP returns a **single JSON response** containing monthly ephemerides plus predicted passes for a rolling window, initially **the following 24 hours**.
5. SolarClock validates and retains the useful response, selects entries by solar date/eligibility and counts down using its local UTC reference. No per-second HTTP requests or on-device SGP4 propagation are planned for v1.0.

SRS v0.5 currently calls for a qualifying visible ISS pass with initial configurable filters **predicted apparent magnitude ≤ −2.5**, **maximum elevation ≥ 50°**, and illumination/visibility considerations. A source's availability, licensing, prediction format and precision must be checked before implementation. **Do not assume Heavens-Above provides a suitable public API.**

An example of an *orbital response element* will be designed later. It must carry sufficient provenance and freshness metadata (for example generation/expiration timestamps) to distinguish **no qualifying pass** from **unavailable predictions**. Prediction times and circumstances should be periodically refreshed, particularly when stale or affected by orbital maneuvers.

## 5. Robustness and unresolved questions

- **Calendar boundaries:** a 24-hour rolling fetch can cross midnight or the end of a month. Define how the endpoint includes relevant entries from both months, or how the client fetches the next period. Do not silently drop events at a boundary.
- **Timing:** specify whether fetches are scheduled by elapsed time, solar midnight, or both. Current intent: approximately daily fetch; solar-midnight local reselection. On failure, retry with bounded intervals rather than wait an entire day.
- **Validity:** validate `schemaVersion`, `period`, event types, UTC strings, captions, ordering, response size, collection limits and parsed dates. Keep the last successfully validated data on a failed or partial transfer, with explicit freshness checks.
- **Transport:** use HTTPS with bounded timeouts and memory use; do not obstruct local timekeeping when the server is unreachable. Distinguish invalid JSON, empty valid events, and missing orbital information.
- **Security:** PHP form is an authoring tool; its authentication and input validation are independent of the SolarClock read-only endpoint. Store the monthly source file outside a publicly writable location.
- **Scope:** priority activation rules, `ELAPSED` eligibility, target-date conventions, source choice and additional event types remain open.

## 6. Near-term sequence

1. **Now:** inspect and experiment with `solarclock-ephemerides-2027-01-en.json` as test data; settle the JSON contract.
2. **This week (22–27 December 2026):** checkpoint existing MatrixController work in version control when ready; begin `NetworkController` and `TimeController`. No Friday commits.
3. **Week of 28 December 2026:** develop/test the PHP authoring and serving workflows, including response merging; evaluate an actual orbital prediction source separately.
4. **Later:** implement `EphemerideController` parsing/selection and `TickerController` integration against verified sample responses.

## 7. Relationship to the SRS

The SRS v0.5 requires support for diverse ticker entries (FR-006), a visible ISS pass (FR-007), meaningful stale/offline behavior (FR-015) and priority countdown behavior (FR-018). It proposes refreshing the remote ephemerides collection at a **solar-date change**, but **does not currently specify** this monthly-file-plus-PHP, 24-hour-fetch arrangement or orbital recalculation at solar midnight. Those are design decisions to evaluate and eventually reflect in the SRS if accepted.
