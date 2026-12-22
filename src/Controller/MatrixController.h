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
#include "../DataModel/SolarTime.h"
#include "../DataModel/TickerMode.h"
#include "../DataModel/Weather.h"
#include "../DataModel/BrightnessMode.h"
#include "../DataModel/DiagnosticStatus.h"

//HUB75nano Panel class
class Panel;

class MatrixController {
public:
    void begin();
    void drawTicker(TickerMode pMode, const char* pCaption, uint32_t pHour = 0, uint8_t pMinute = 0, uint8_t pSecond = 0, char pSign = '\0');
    void drawSolarTime(const SolarTime& pSolarTime);
    void drawWeather(const Weather& pWeather);
    bool isScrollComplete();
    void setBrightnessMode(BrightnessMode pBrightnessMode);
    void setDiagnosticStatus(DiagnosticStatus pDiagnosticStatus);
    void drawClockFrame();
    void drawTestPattern();
    void applyBrightness(uint8_t pBrightness);
    void displayContents();
private:
    //HUB75nano LED matrix object pointer
    Panel* matrix = nullptr;
    uint8_t drawTickerEphemerideCaption();
    void drawTickerEphemerideCount();
};