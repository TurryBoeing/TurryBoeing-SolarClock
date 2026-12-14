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
#include "MatrixController.h"

//Private or internal methods
uint8_t MatrixController::drawTickerEphemerideCaption(){
    return 0;
}

void MatrixController::drawTickerEphemerideCount(){
    //TODO
}

//Public Methods
void MatrixController::drawTicker(TickerMode pMode, const char* pCaption, uint32_t pHour, uint8_t pMinute, uint8_t pSecond, char pSign){
    //TODO
}

void MatrixController::drawSolarTime(const SolarTime& pSolarTime){
    //TODO
}

void MatrixController::drawWeather(const Weather& pWeather){
    //TODO
}

void MatrixController::setBrightnessMode(BrightnessMode pBrightnessMode){
    //TODO
}

void MatrixController::setDiagnosticStatus(DiagnosticStatus pDiagnosticStatus){
    //TODO
}

bool MatrixController::isScrollComplete(){
    return false;
}