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
#include "NetworkController.h"
#include <WiFiS3.h>

//Public methods
int64_t NetworkController::getNTPTime(){
    //TODO
    return WiFi.getTime();
}

bool NetworkController::isConnected(){
    //TODO maybe check internet connection too
    return WiFi.status() == WL_CONNECTED && WiFi.localIP() != IPAddress(0, 0, 0, 0);
}

NetworkStatus NetworkController::getNetworkStatus(){
    return status;
}

void NetworkController::begin(const char* pSSID_Name, const char* pSSID_Password){
    //TODO
    Serial.println("[SolarClock]NetworkController.begin() --- STARTED ---");
    
    //Verify we have a WiFi Module
    if(WiFi.status() != WL_NO_MODULE){
        //Mark last connection attempt time
        lastConnectionAttempt = millis();
        //Initialize connection
        WiFi.begin(pSSID_Name,pSSID_Password);
        if(WiFi.status() == WL_CONNECTED){
            Serial.println("[SolarClock]NetworkController.begin() --- WiFi module available ---");
            bool noIP = false;
            //Wait 30 seconds for IP Address
            unsigned long ipCheckStartTime = millis();
            while(WiFi.localIP() == IPAddress(0,0,0,0)){
                delay(100);
                if(millis() - ipCheckStartTime >= 30000){
                    noIP = true;
                    Serial.println("[WiFi] No IP address");
                    break;
                }
            }
            if(!noIP){
                //Connected
                Serial.print("[SolarClock]NetworkController.begin() WiFi IP Address: ");
                Serial.println(WiFi.localIP());

                Serial.print("[SolarClock]NetworkController.begin() WiFi Gateway Address: ");
                Serial.println(WiFi.gatewayIP());

                Serial.print("[SolarClock]NetworkController.begin() WiFi Subnet: ");
                Serial.println(WiFi.subnetMask());

                Serial.print("[SolarClock]NetworkController.begin() DNS: ");
                Serial.println(WiFi.dnsIP());
                //Set NetworkStatus
                status = NetworkStatus::CONNECTED;
            }else{
                status = NetworkStatus::NO_IP;
            }
        }else{
            status = NetworkStatus::CONNECTION_FAILED;
        }
    }else{
        status = NetworkStatus::NO_MODULE;
    }
}

void NetworkController::update(const char* pSSID_Name, const char* pSSID_Password){
    //TODO
}

//Private methods
void NetworkController::reconnect(const char* pSSID_Name, const char* pSSID_Password){
    //TODO
}