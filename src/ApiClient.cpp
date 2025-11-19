#include "ApiClient.h"

ApiClient::ApiClient() {}

void ApiClient::connectWiFi(DisplayManager &display) {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    display.showWifiConnecting(WIFI_SSID);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        display.showWifiConnected();
        delay(1000);
    } else {
        display.showWifiError();
    }
}

int ApiClient::getNextTrams(TramInfo* tramArray, int maxItems) {
    if(WiFi.status() != WL_CONNECTED) return -1; // Network error

    HTTPClient http;
    String url = String(API_BASE_URL) + "?MonitoringRef=" + String(STOP_ID);
    
    http.begin(url);
    http.addHeader("apikey", IDFM_API_KEY);
    
    int httpCode = http.GET();
    int count = 0;

    if (httpCode == 200) {
        // Dynamic allocation for JSON (buffer size increased for safety)
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, http.getString());

        if (!error) {
            const char* serverTimeStr = doc["Siri"]["ServiceDelivery"]["ResponseTimestamp"];
            JsonArray passages = doc["Siri"]["ServiceDelivery"]["StopMonitoringDelivery"][0]["MonitoredStopVisit"];

            if (!passages.isNull()) {
                long serverMinutes = parseIsoDate(serverTimeStr);

                for (JsonObject passage : passages) {
                    if (count >= maxItems) break;

                    const char* dest = passage["MonitoredVehicleJourney"]["DestinationName"][0]["value"];
                    
                    // Try Expected time first, fallback to Aimed time
                    const char* rawTime = passage["MonitoredVehicleJourney"]["MonitoredCall"]["ExpectedDepartureTime"];
                    if (!rawTime) rawTime = passage["MonitoredVehicleJourney"]["MonitoredCall"]["AimedDepartureTime"];

                    if (dest && rawTime) {
                        long tramMinutes = parseIsoDate(rawTime);
                        
                        // Handle midnight crossing (if tram is next day)
                        if (tramMinutes < serverMinutes) tramMinutes += (24 * 60);

                        tramArray[count].destination = String(dest);
                        tramArray[count].minutes = tramMinutes - serverMinutes;
                        count++;
                    }
                }
            }
        }
    } else {
        count = -httpCode; // Return negative error code
    }
    
    http.end();
    return count;
}

// Helper to convert ISO date string to total minutes since 00:00
long ApiClient::parseIsoDate(const char* dateStr) {
    if (!dateStr) return 0;
    // Format: 2023-11-17T14:30:00...
    // Index:  01234567890123456
    // Hour at index 11, Minute at index 14
    long h = strtol(dateStr + 11, NULL, 10);
    long m = strtol(dateStr + 14, NULL, 10);
    return h * 60 + m;
}