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

//INTERNAL
static void drawClippedChar(Panel* pMatrix, int16_t pPosX, int16_t pPosY, char pCharacter, Color pColor)
{
    for (uint8_t row = 0; row < PANEL_FONT_Y; row++) {

        uint8_t current_line = getFontLine(pCharacter, row);

        //Modify shape of numbers
        //Number 0
        if(pCharacter == '0')
            current_line = zeroCustomShapePattern[row];

        //Number 8
        if(pCharacter == '8')
            current_line = eightCustomShapePattern[row];

        for (uint8_t col = 0; col < PANEL_FONT_X; col++) {

            int16_t pixelX = pPosX + col;
            int16_t pixelY = pPosY + row;

            if ((pixelX >= 0 && pixelX < PANEL_X) &&
                (pixelY >= 0 && pixelY < PANEL_Y)) {

                if (current_line &
                    (1 << (PANEL_FONT_X - col))) {

                    pMatrix->setBuffer(
                        pixelX, pixelY, pColor
                    );
                }
            }
        }
    }
}

static void drawClippedString(Panel* pMatrix, int16_t pPosX,int16_t pPosY, const char *pString, Color pColor){
    for(size_t i = 0; i < strlen(pString); i++){
        int16_t xOffset = pPosX + PANEL_FONT_X * i;
        drawClippedChar(pMatrix, xOffset,pPosY,pString[i],pColor);
    }
}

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
    matrix->drawLine(0,16,41,16,Colors::WHITE);
    matrix->drawLine(41,0,41,31,Colors::WHITE);
}

void MatrixController::drawTestPattern(){
    //TODO actual test pattern
    drawClippedString(matrix,4,5,"88:88:88",Colors::CYAN);
    drawClippedString(matrix,0,21,"TICKER TES",Colors::CYAN);
    drawClippedString(matrix,42,1,"20.0C",Colors::CYAN);
    drawClippedString(matrix,42,7,"80.0%",Colors::CYAN);
    drawClippedString(matrix,42,20,"21.0C",Colors::CYAN);
    drawClippedString(matrix,42,26,"60.0%",Colors::CYAN);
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