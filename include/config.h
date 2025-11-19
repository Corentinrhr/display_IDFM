#ifndef CONFIG_H
#define CONFIG_H

// I2C Pins (ESP32 Standard)
#define I2C_SDA 21
#define I2C_SCL 22

// OLED Screen Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C

// API Configuration
#define API_BASE_URL "https://prim.iledefrance-mobilites.fr/marketplace/stop-monitoring"

// Stop ID for "Meudon-la-Forêt" (T6)
#define STOP_ID "STIF:StopPoint:Q:42830:" 

// Refresh rate (milliseconds)
#define REFRESH_INTERVAL_MS 60000

#endif