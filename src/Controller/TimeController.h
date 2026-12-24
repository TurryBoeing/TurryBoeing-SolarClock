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
#include "DataModel/SolarTime.h"
#include "DataModel/TimeSyncStatus.h"
class TimeController{
public:
    bool isSyncWarningActive();
    SolarTime getSolarTime();
    int32_t getSolarDate();
    int64_t getSolarOffset();
    int64_t getSunrise();
    int64_t getSunset();
    int64_t getUTC();
    TimeSyncStatus getTimeSyncStatus();
    void begin(int64_t pNTPUnixTimestamp);
    void update();
private:
    SolarTime solarTime = {0, 0, 0};
    int64_t utcReference = 0;
    TimeSyncStatus syncStatus = TimeSyncStatus::UNAVAILABLE;
    uint32_t millisAtUTCSync = 0;
    uint32_t lastNTPAttempt = 0;
};