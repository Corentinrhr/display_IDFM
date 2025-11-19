#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <Wire.h>
#include "config.h"

// Simple structure to hold tram data
struct TramInfo {
    String destination;
    int minutes;
};

class DisplayManager {
public:
    DisplayManager();
    bool begin();
    void showStartup();
    void showWifiConnecting(const char* ssid);
    void showWifiConnected();
    void showWifiError();
    void showError(String msg);
    void showTramPassages(const TramInfo* trams, int count);

private:
    Adafruit_SSD1306 display;
};

#endif