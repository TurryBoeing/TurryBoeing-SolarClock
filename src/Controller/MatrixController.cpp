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

//Waveshare 33839 LED Matrix configuration
//1 of 4: Color swap
#define GF 5
#define BF A4
#define GS 2
#define BS 3
//2 of 4: Size is 64 by 32
#define PANEL_BIG
//3 of 4: Include HUB75nano library
#include <HUB75nano.h>

//5 of 4: Custom zero and eight shapes
const uint8_t zeroCustomShapePattern[] = {14, 10, 10, 10, 14};
const uint8_t eightCustomShapePattern[] = {14, 10, 14, 10, 14};

//Private or internal methods
uint8_t MatrixController::drawTickerEphemerideCaption(){
    return 0;
}

void MatrixController::drawTickerEphemerideCount(){
    //TODO
}

//Public Methods

void MatrixController::begin(){
    //Populate HUB75nano LED matrix object pointer
    static Panel matrixInstance;
    matrix = &matrixInstance;
    matrix->fillBuffer(Colors::BLACK);
}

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

void MatrixController::drawClockFrame(){
    matrix->drawLine(0,16,40,16,Colors::WHITE);
    matrix->drawLine(40,0,40,31,Colors::WHITE);
}

bool MatrixController::isScrollComplete(){
    return false;
}

void MatrixController::applyBrightness(uint8_t pBrightness){
    matrix->setBrightness(pBrightness);
}

void MatrixController::displayContents(){
    matrix->displayBuffer();
}