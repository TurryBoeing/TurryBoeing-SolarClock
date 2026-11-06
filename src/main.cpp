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
#include <RTC.h>

Panel* matrix;

int currentBrightness = 50;
unsigned long lastBrightnessChange = 0;
int previousButtonDecreaseBrightnessState = HIGH;
int currentButtonDecreaseBrightnessState = HIGH;

int previousButtonIncreaseBrightnessState = HIGH;
int currentButtonIncreaseBrightnessState = HIGH;

int16_t charactersX = 20;
int16_t stringsX = 40;

bool noIP = false;

uint32_t ntpUnixTimeStamp = 0;
bool obtainedNTPUnixTimestamp = false;
unsigned long lastMillisTime = 0;
unsigned long lastTimeTickerMillisTime = 0;
unsigned long lastTimeNTPSyncMillisTime = 0; //THIS ONE IS USED TO TELL THE TIME
unsigned long lastTimeTimeTold = 0;
unsigned long lastTimeWeatherCheck = 0;
unsigned long lastTimeNTPCheck = 0;

WiFiSSLClient weatherClient;
String WEATHER_PATH = "";

const uint8_t zeroCustomShapePattern[] = {14, 10, 10, 10, 14};
const uint8_t eightCustomShapePattern[] = {14, 10, 14, 10, 14};

char clockText[9]; //88:88:88\0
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

void obtainTimeNTP(){
    lastTimeNTPCheck = millis();
    uint32_t ntpUnixTimeStampObtained = WiFi.getTime();
    if(ntpUnixTimeStampObtained > 0){
        ntpUnixTimeStamp = ntpUnixTimeStampObtained;
        lastTimeNTPSyncMillisTime = millis();
        Serial.print("[WiFi][UTC] Got time: ");
        Serial.println(ntpUnixTimeStamp);
        obtainedNTPUnixTimestamp = true;
    }else{
        Serial.println("[WiFi][UTC] Could not obtain time.");
        //obtainedntpUnixTimestamp remains on last value
    }
}

void obtainWeather(const String& weatherPath){
    unsigned long startMillis = millis();
    lastTimeWeatherCheck = millis();
    if(weatherClient.connect(WEATHER_SOURCE,443)){
        Serial.println("[WiFi][Weather] Connected to weather provider");
        Serial.println("[WEATHER] Sending GET");
        //GET request
        weatherClient.print("GET ");
        weatherClient.print(weatherPath);
        weatherClient.println(" HTTP/1.1");
        weatherClient.print("Host: ");
        weatherClient.println(WEATHER_SOURCE);
        weatherClient.println("Connection: close");
        weatherClient.println();
        Serial.println("[WEATHER] GET sent");
        unsigned long weatherResponseTime = millis();
        while(millis() - weatherResponseTime < 10000 && weatherClient.available() == 0){
            delay(10);
        }
        Serial.println("[WEATHER] Wait finished");
        Serial.print("[WEATHER] Available bytes: ");
        Serial.println(weatherClient.available());
        Serial.println("[WEATHER] Reading response");
        while(weatherClient.available() > 0){
            Serial.write(weatherClient.read());
        }
        Serial.println("[WEATHER] Read finished");
        weatherClient.stop();
    }else{
        Serial.println("[WiFi][Weather] Could not connect to weather provider");
    }

    Serial.print("[WiFi][Weather] Duration (ms): ");
    Serial.println(millis() - startMillis);
}

void setup() {
    //Brightness pushbuttons
    pinMode(0, INPUT_PULLUP);
    pinMode(1, INPUT_PULLUP);

    //LED Matrix
    static Panel matrixInstance;
    matrix = &matrixInstance;

    matrix->setBrightness(currentBrightness);

    //Program
    Serial.begin(115200);
    WEATHER_PATH = String("/v1/current.json?key=")+
            WEATHER_API_KEY+
            "&q="+
            String(CLOCK_LATITUDE,6)+
            ","+
            String(CLOCK_LONGITUDE,6)+
            "&current_fields=temp_c,humidity,last_updated_epoch";
    Serial.println("---------STARTED---------");
    if(!(WiFi.status() == WL_NO_MODULE)){
        WiFi.begin(SSID_NAME,SSID_PASSWORD);
        if(WiFi.status() == WL_CONNECTED){
            Serial.println("[WiFi] Connected");
            delay(2000);
            Serial.print("[WiFi] IP: ");
            Serial.println(WiFi.localIP());

            Serial.print("[WiFi] Gateway: ");
            Serial.println(WiFi.gatewayIP());

            Serial.print("[WiFi] Subnet: ");
            Serial.println(WiFi.subnetMask());

            Serial.print("[WiFi] DNS: ");
            Serial.println(WiFi.dnsIP());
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
                obtainTimeNTP();
                obtainWeather(WEATHER_PATH);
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

    //Paint time every second
    if(millis() - lastTimeTimeTold > 1000){
        lastTimeTimeTold = millis();
        if(obtainedNTPUnixTimestamp){
            RTCTime currentTime = RTCTime( ntpUnixTimeStamp + (millis()-lastTimeNTPSyncMillisTime) / 1000);
            Serial.print(millis());
            Serial.print("  --  ");
            Serial.println(currentTime.toString());
            snprintf(clockText, sizeof(clockText), (currentTime.getSeconds() % 2 ? "%02d %02d %02d" : "%02d:%02d:%02d"), currentTime.getHour(), currentTime.getMinutes(),currentTime.getSeconds());
        }else{
            Serial.println("[TIME][NTP]I dont know time yet.");
        }
    }

    //Sync time through NTP every 12 hours
    if(millis() - lastTimeNTPCheck >= 43200000){
        obtainTimeNTP();
    }

    //Obtain weather on periodic time
    if(millis() - lastTimeWeatherCheck >= WEATHER_UPDATE_INTERVAL){
        obtainWeather(WEATHER_PATH);
    }

    //Check buttons status
    currentButtonDecreaseBrightnessState = digitalRead(0);
    currentButtonIncreaseBrightnessState = digitalRead(1);
    //Decrease brightness button
    if ((currentButtonDecreaseBrightnessState != previousButtonDecreaseBrightnessState) && currentButtonDecreaseBrightnessState == LOW)
    {
        Serial.println("[HARDWARE][BRT] Decrease brightness pressed");
        currentBrightness = constrain(currentBrightness - MATRIX_BRIGHTNESS_STEP, 0, 100);
        matrix->setBrightness(currentBrightness);
        Serial.print("[HARDWARE][BRT] ");
        Serial.print(currentBrightness);
        Serial.println("%");
    }

    previousButtonDecreaseBrightnessState = currentButtonDecreaseBrightnessState;

    //Increase brightness button
    if ((currentButtonIncreaseBrightnessState != previousButtonIncreaseBrightnessState) && currentButtonIncreaseBrightnessState == LOW)
    {
        Serial.println("[HARDWARE][BRT] Increase brightness pressed");
        currentBrightness = constrain(currentBrightness + MATRIX_BRIGHTNESS_STEP, 0, 100);
        matrix->setBrightness(currentBrightness);
        Serial.print("[HARDWARE][BRT] ");
        Serial.print(currentBrightness);
        Serial.println("%");
    }

    previousButtonIncreaseBrightnessState = currentButtonIncreaseBrightnessState;
    
    matrix->fillBuffer(Colors::BLACK);
    //drawClippedChar(charactersX,10,'A',Colors::CYAN);
    drawClippedString(5,6,clockText,Colors::CYAN);
    drawClippedString(stringsX,20,message,Colors::WHITE);

    matrix->displayBuffer();
}