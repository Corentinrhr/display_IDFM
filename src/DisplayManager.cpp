#include "DisplayManager.h"

DisplayManager::DisplayManager() 
    : display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1) {}

bool DisplayManager::begin() {
    // Initialize with standard I2C voltage
    if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        return false;
    }
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.display();
    return true;
}

void DisplayManager::showStartup() {
    display.clearDisplay();
    display.setCursor(10, 20);
    display.setTextSize(2);
    display.println(F("TRAM T6"));
    display.setTextSize(1);
    display.println(F("   Initializing..."));
    display.display();
}

void DisplayManager::showWifiConnecting(const char* ssid) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);
    display.println(F("Connecting WiFi..."));
    display.println(ssid);
    display.display();
}

void DisplayManager::showWifiConnected() {
    display.clearDisplay();
    display.setCursor(0, 20);
    display.setTextSize(2);
    display.println(F("CONNECTED!"));
    display.display();
}

void DisplayManager::showWifiError() {
    showError("WiFi Failed");
}

void DisplayManager::showError(String msg) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);
    display.println(F("ERROR:"));
    display.println(msg);
    display.display();
}

void DisplayManager::showTramPassages(const TramInfo* trams, int count) {
    display.clearDisplay();
    display.setCursor(0, 0);
    
    // Header
    display.setTextSize(1);
    display.println(F(" UPCOMING TRAMS "));
    display.drawLine(0, 8, 128, 8, SSD1306_WHITE);
    display.setCursor(0, 12);

    if (count == 0) {
        display.println(F("No trams found."));
    } else {
        for(int i=0; i<count; i++) {
            // Truncate destination if too long for the screen
            String dest = trams[i].destination;
            if(dest.length() > 10) dest = dest.substring(0, 10) + ".";
            
            display.print(dest);
            display.print(F(": "));
            
            if(trams[i].minutes <= 0) display.println(F("Now"));
            else {
                display.print(trams[i].minutes);
                display.println(F(" min"));
            }
        }
    }
    display.display();
}