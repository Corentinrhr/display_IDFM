#include <Arduino.h>
#include "config.h"
#include "DisplayManager.h"
#include "ApiClient.h"

// Instantiate modules
DisplayManager display;
ApiClient api;

void setup() {
    Serial.begin(115200);
    
    // 1. Start OLED Display
    if (!display.begin()) {
        Serial.println("OLED Initialization Failed");
        while(1); // Stop execution
    }
    display.showStartup();
    delay(2000);

    // 2. Connect to WiFi (Display is updated by the API client)
    api.connectWiFi(display);
}

void loop() {
    Serial.println("Refreshing data...");
    
    // Prepare data container
    TramInfo trams[4]; // We want max 4 entries
    
    // Fetch data
    int result = api.getNextTrams(trams, 4);

    // Update Display based on result
    if (result >= 0) {
        display.showTramPassages(trams, result);
    } else {
        // Negative result means error code
        display.showError("API Error: " + String(-result));
    }

    // Wait before next refresh
    delay(REFRESH_INTERVAL_MS);
}