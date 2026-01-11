#include "Display.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void Display::init() {
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
        Serial.println(F("SSD1306 allocation failed"));
        for(;;); // Don't proceed, loop forever
    }
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0,0);
    display.println("GLACIER System");
    display.display();
    delay(2000);
}

void Display::showReading(float concentration, bool alert) {
    display.clearDisplay();
    display.setCursor(0,0);
    display.setTextSize(1);
    display.println("Gas Level:");
    
    display.setTextSize(2);
    display.print(concentration, 1);
    display.setTextSize(1);
    display.println(" ppm");
    
    if (alert) {
        display.setCursor(0, 40);
        display.setTextSize(2);
        display.println("ALERT!");
    } else {
        display.setCursor(0, 40);
        display.println("Status: OK");
    }
    
    display.display();
}

void Display::showAlert(const std::string& message) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(2); // Big text
    display.println("WARNING!");
    display.setTextSize(1);
    display.println(message.c_str());
    display.display();
}

void Display::showStatus(const std::string& status) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);
    display.println("Status:");
    display.println(status.c_str());
    display.display();
}
