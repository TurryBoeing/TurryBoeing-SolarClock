#include <Arduino.h>

// Color swap for my particular LED Matrix: Waveshare 33839
#define GF 5
#define BF A4
#define GS 2
#define BS 3

#define PANEL_BIG
#include <HUB75nano.h>

Panel* matrix;
const Color colors[] = {
    Colors::RED,
    Colors::DARKRED,
    Colors::GREEN,
    Colors::DARKGREEN,
    Colors::BLUE,
    Colors::DARKBLUE,
    Colors::YELLOW,
    Colors::ORANGE,
    Colors::CYAN,
    Colors::PURPLE,
    Colors::WHITE,
    Colors::DARKWHITE
};
const uint8_t brightnessLevels[] = {100, 50, 25, 5, 0};
uint8_t brightnessIndex = 0;
unsigned long lastBrightnessChange = 0;

void setup() {
    static Panel matrixInstance;
    matrix = &matrixInstance;

    matrix->setBrightness(brightnessLevels[0]);

    matrix->fillBuffer(Colors::BLACK);
    matrix->drawBigChar(0, 0, 'G',
                       Colors::GREEN,
                       Colors::NO_COLOR, 1);
    matrix->drawBigChar(50, 0, 'R',
                       Colors::RED,
                       Colors::NO_COLOR, 1);
    matrix->drawBigString(0,9,"Hallo, welt! 88:88:88",Colors::CYAN,1);
    for (uint8_t i = 0; i < 12; i++) {
      matrix->drawLine(0, 15 + i, 63, 15 + i, colors[i]);
    }
    
}

void loop() {
    if(millis() - lastBrightnessChange >= 2000){
        lastBrightnessChange = millis();

        brightnessIndex = (brightnessIndex + 1) % 5;

        matrix->setBrightness(brightnessLevels[brightnessIndex]);
    }
    
    matrix->displayBuffer();
}