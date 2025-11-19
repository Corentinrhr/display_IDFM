#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "secrets.h"
#include "config.h"
#include "DisplayManager.h" // Used for TramInfo structure

class ApiClient {
public:
    ApiClient();
    void connectWiFi(DisplayManager &display); // Passing display to show progress
    int getNextTrams(TramInfo* tramArray, int maxItems); // Returns number of trams found

private:
    long parseIsoDate(const char* dateStr);
};

#endif