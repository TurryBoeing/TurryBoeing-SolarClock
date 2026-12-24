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
#include "TimeController.h"
#include <Arduino.h>

//Public methods
bool TimeController::isSyncWarningActive(){
    //TODO
    return false;
}

SolarTime TimeController::getSolarTime(){
    //TODO
    return {0,0,0};
}

int32_t TimeController::getSolarDate(){
    //TODO
    return 0;
}

int64_t TimeController::getSolarOffset(){
    //TODO
    return 0;
}

int64_t TimeController::getSunrise(){
    //TODO
    return 0;    
}

int64_t TimeController::getSunset(){
    //TODO
    return 0;    
}

int64_t TimeController::getUTC(){
    if(syncStatus == TimeSyncStatus::UNAVAILABLE){
        return 0;
    }
    return utcReference + (millis() - millisAtUTCSync) / 1000;
}

TimeSyncStatus TimeController::getTimeSyncStatus(){
    //TODO
    return TimeController::syncStatus;
}

void TimeController::begin(int64_t pNTPUnixTimestamp){
    if(pNTPUnixTimestamp > 0){
        utcReference = pNTPUnixTimestamp;
        millisAtUTCSync = millis();
        TimeController::syncStatus = TimeSyncStatus::SYNCHRONIZED;
    }else{
        TimeController::syncStatus = TimeSyncStatus::UNAVAILABLE;
    }
    lastNTPAttempt = millis();
}

void TimeController::update(){
    //TODO
}