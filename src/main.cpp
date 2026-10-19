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

void setup() {
    static Panel matrixInstance;
    matrix = &matrixInstance;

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
    matrix->displayBuffer();
}