/*
 * TurryBoeing-SolarClock
 * Copyright (C) 2026 Ivan Turrado Vinhas
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include <stdint.h>
#include "DataModel/NetworkStatus.h"

class NetworkController{
public:
    int64_t getNTPTime();

    // TODO: Define the final signature of get().
    //
    // Purpose:
    // Perform an HTTP(S) GET request for WeatherController and
    // EphemerideController, using ArduinoHttpClient.
    //
    // Previous benchmark:
    // ArduinoHttpClient was tested successfully with ArduinoJson.
    // The tested implementation received the HTTP response into a
    // String and then deserialized it using ArduinoJson.
    //
    // Pending decisions:
    // - Determine how to deliver the deserialized JSON without
    //   requiring callers to receive the complete HTTP body.
    // - Avoid introducing unnecessary application data models.
    // - Define how HTTP, transport and JSON errors are reported.
    // - Validate the chosen approach, including chunked responses.
    //
    // Keep the UML unchanged until these decisions are resolved.
    // get(); - Signature pending.
    bool isConnected();
    NetworkStatus getNetworkStatus();
    void begin(const char* pSSID_Name, const char* pSSID_Password);
    void update(const char* pSSID_Name, const char* pSSID_Password);
private:
    uint32_t lastConnectionAttempt = 0;
    NetworkStatus status = NetworkStatus::UNINITIALIZED;
    void reconnect(const char* pSSID_Name, const char* pSSID_Password);
};