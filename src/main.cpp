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

 /*
  #######                            ######                                       #####                               #####                              
    #    #    # #####  #####  #   # #     #  ####  ###### # #    #  ####        #     #  ####  #        ##   #####  #     # #       ####   ####  #    # 
    #    #    # #    # #    #  # #  #     # #    # #      # ##   # #    #       #       #    # #       #  #  #    # #       #      #    # #    # #   #  
    #    #    # #    # #    #   #   ######  #    # #####  # # #  # #      #####  #####  #    # #      #    # #    # #       #      #    # #      ####   
    #    #    # #####  #####    #   #     # #    # #      # #  # # #  ###             # #    # #      ###### #####  #       #      #    # #      #  #   
    #    #    # #   #  #   #    #   #     # #    # #      # #   ## #    #       #     # #    # #      #    # #   #  #     # #      #    # #    # #   #  
    #     ####  #    # #    #   #   ######   ####  ###### # #    #  ####         #####   ####  ###### #    # #    #  #####  ######  ####   ####  #    # 
                                                                                                                                                        
 */

#include <Arduino.h>
#include "Controller/BrightnessController.h"
#include "Controller/EphemerideController.h"
#include "Controller/MatrixController.h"
#include "Controller/NetworkController.h"
#include "Controller/TickerController.h"
#include "Controller/TimeController.h"
#include "Controller/WeatherController.h"
#include "DataModel/NetworkStatus.h"

#include "SolarClockConfig.h"

//Core objects
//Network Controller: WiFi connectivity and capability to obtain NTP time
NetworkController networkController;
//Time Controller: Time reference and time display capabilities
TimeController timeController;
//Brightness Controller: Capability to control LED matrix brightness; Light sensor
BrightnessController brightController;
//Weather Controller: Inside and outside weather information; Inside weather sensor
WeatherController weatherController;
//Ephemeride Controller: Capabilities for ephemerides displayed on the LED matrix
EphemerideController ephemController;
//Ticker Controller: Ticker control and display capabilities
TickerController tickerController;
//Matrix Controller: LED matrix drawing controller
MatrixController matrixController;

//Debug variables
unsigned long lastTimeTimeTold = 0;

void setup() {
    //Initialize a serial monitor for diagnostics
    Serial.begin(115200);
    //Stablishes network connection
    networkController.begin(SSID_NAME,SSID_PASSWORD);
    //TODO: Mark status if no network connectivity. Local functions must remain working: FR-014 to FR-016
    //Store NTP time mark
    int64_t ntpUnixTimeStampObtained = 0;
    if(networkController.getNetworkStatus() == NetworkStatus::CONNECTED){
        //Obtain NTP time
        ntpUnixTimeStampObtained = networkController.getNTPTime();
    }
    //Start TimeController
    timeController.begin(ntpUnixTimeStampObtained);
    Serial.print("[SolarClock][TimeController]Main.setup() Time sync status: ");
    Serial.println(static_cast<int>(timeController.getTimeSyncStatus()));
    Serial.print("[SolarClock][TimeController]Main.setup() UTC Unix timestamp: ");
    Serial.println(static_cast<long>(timeController.getUTC()));
    //Brightness sensor and internal weather sensing initialization
    brightController.begin();
    //Outside weather initialization
    weatherController.begin();
    //Obtain initial ephemeride list and prepare ticker for display
    ephemController.begin();
    tickerController.begin();
    //LED matrix initialization: Test patterns, draw clock frame and initially draw clock and weather areas
    matrixController.begin();
    matrixController.applyBrightness(brightController.getBrightness());
    //TODO: And note: Some of these methods do not exist yet
    /*
    while(!matrixController.isTestPatternComplete()){
        matrixController.drawTestPattern();
    }
    */
    matrixController.drawTestPattern();
    matrixController.drawClockFrame();
}

void loop() {
    //Debug UTC timestamp
    if(millis() - lastTimeTimeTold > 1000){
        lastTimeTimeTold = millis();
        if(timeController.getTimeSyncStatus() == TimeSyncStatus::HOLDOVER || timeController.getTimeSyncStatus() == TimeSyncStatus::SYNCHRONIZED){
            Serial.print("[SolarClock][TimeController]Main.loop() UTC Unix timestamp: ");
            Serial.println(static_cast<long>(timeController.getUTC()));
        }else{
            Serial.print("[SolarClock][TimeController]Main.loop() UTC Unix timestamp not asvailable. TimeSyncStatus: ");
            Serial.println(static_cast<int>(timeController.getTimeSyncStatus()));
        }
    }
    matrixController.displayContents();
}