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
#include "DataModel/Ticker.h"
#include "DataModel/TickerMode.h"
#include "DataModel/EphemerideType.h"
class TickerController{
public:
    const char* getEphemCaption();
    EphemerideType getEphemType();
    uint32_t getEphemHour();
    uint8_t getEphemMinute();
    uint8_t getEphemSecond();
    TickerMode getTickerMode();
    void begin();
    void update(bool pScrollComplete);
private:
    Ticker ticker= {};
    uint32_t ephemHour = 0;
    uint8_t ephemMinute = 0;
    uint8_t ephemSecond = 0;
    uint8_t ephemerideIndex = 0;
    TickerMode mode = TickerMode::SCROLLING;
};