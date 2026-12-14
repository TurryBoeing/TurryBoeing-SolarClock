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
#include "TickerController.h"

//Public methods
const char* TickerController::getEphemCaption(){
    //TODO
    return "";
}

EphemerideType TickerController::getEphemType(){
    //TODO
    return EphemerideType::EVENT;
}

uint32_t TickerController::getEphemHour(){
    //TODO
    return ephemHour;
}

uint8_t TickerController::getEphemMinute(){
    //TODO
    return ephemMinute;
}

uint8_t TickerController::getEphemSecond(){
    //TODO
    return ephemSecond;
}

TickerMode TickerController::getTickerMode(){
    //TODO
    return mode;
}

void TickerController::begin(){
    //TODO
}

void TickerController::update(bool pScrollComplete){
    //TODO
}