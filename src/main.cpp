#include <SolarClockConfig.h>
#include <Arduino.h>

// Color swap for my particular LED Matrix: Waveshare 33839
#define GF 5
#define BF A4
#define GS 2
#define BS 3

#define PANEL_BIG
#include <HUB75nano.h>
#include <WiFiS3.h>

Panel* matrix;

const uint8_t brightnessLevels[] = {100, 50, 25, 5, 0};
uint8_t brightnessIndex = 0;
unsigned long lastBrightnessChange = 0;

int16_t charactersX = 20;
int16_t stringsX = 40;
unsigned long lastMillisTime = 0;
unsigned long lastTimeTickerMillisTime = 0;

const uint8_t zeroCustomShapePattern[] = {14, 10, 10, 10, 14};
const uint8_t eightCustomShapePattern[] = {14, 10, 14, 10, 14};

char message[] = "OFFSET +02:30:27               BEST: CAPE TOWN (SA) + 00:01:47               ISS PASS T-00:04               APOLLO ELEVEN T1 STAY +501864:38:56               JAXA MMX LAUNCH               INTERNATIONAL ATC DAY               0000000000";

void drawClippedChar(int16_t x, int16_t y, char character, Color color)
{
    for (uint8_t row = 0; row < PANEL_FONT_Y; row++) {

        uint8_t current_line = getFontLine(character, row);

        //Modify shape of numbers
        //Number 0
        if(character == '0')
            current_line = zeroCustomShapePattern[row];

        //Number 8
        if(character == '8')
            current_line = eightCustomShapePattern[row];

        for (uint8_t col = 0; col < PANEL_FONT_X; col++) {

            int16_t pixelX = x + col;
            int16_t pixelY = y + row;

            if ((pixelX >= 0 && pixelX < PANEL_X) &&
                (pixelY >= 0 && pixelY < PANEL_Y)) {

                if (current_line &
                    (1 << (PANEL_FONT_X - col))) {

                    matrix->setBuffer(
                        pixelX, pixelY, color
                    );
                }
            }
        }
    }
}

void drawClippedString(int16_t x,int16_t y, char *str, Color color){
    for(uint8_t i = 0; i < strlen(str); i++){
        int16_t xOffset = x + PANEL_FONT_X * i;
        drawClippedChar(xOffset,y,str[i],color);
    }
}

void setup() {
    static Panel matrixInstance;
    matrix = &matrixInstance;

    matrix->setBrightness(brightnessLevels[3]);

    Serial.begin(115200);
    if(!(WiFi.status() == WL_NO_MODULE)){
        WiFi.begin(SSID_NAME,SSID_PASSWORD);
        if(WiFi.status() == WL_CONNECTED){
            Serial.println("[WiFi] Connected");
            uint32_t unixTimeStamp = WiFi.getTime();
            if(unixTimeStamp > 0){
                Serial.print("[WiFi][UTC] Got time: ");
                Serial.println(unixTimeStamp);
            }else{
                Serial.println("[WiFi][UTC] Could not obtain time.");
            }
        }else{
            Serial.print("[WiFi] Cannot connect. WiFi.status = ");
            Serial.println(WiFi.status());
        }
    }else{
        Serial.println("[WiFi] Cannot find WiFi Module. WL_NO_MODULE");
    }
}

void loop() {
    if (millis() - lastMillisTime >= 100) {
        lastMillisTime = millis();

        //Characters
        if (charactersX > -PANEL_FONT_X) {
            charactersX--;
        } else {
            charactersX = PANEL_X;
        }
        //Strings
        if (stringsX > -static_cast<int16_t>(PANEL_FONT_X * strlen(message))) {
            stringsX--;
        } else {
            stringsX = PANEL_X;
        }
    }

    if(millis() - lastTimeTickerMillisTime >= 200){
        lastTimeTickerMillisTime = millis();
        //Dance numbers
        for(uint8_t i = 0; i < strlen(message); i++){
            if (message[i] >= '0' && message[i] <= '9'){
                if(message[i] == '9'){
                    message[i] = '0';
                }
                else
                {
                    message[i]++;
                }
            }
        }
    }

    matrix->fillBuffer(Colors::BLACK);
    drawClippedChar(charactersX,10,'A',Colors::CYAN);
    drawClippedString(stringsX,20,message,Colors::WHITE);

    matrix->displayBuffer();
}