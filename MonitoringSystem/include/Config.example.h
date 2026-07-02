#ifndef CONFIG_EXAMPLE_H
#define CONFIG_EXAMPLE_H

// Copy this file to Config.h and adjust the values for the deployment site.
// Config.h is ignored by Git to avoid publishing local WiFi credentials.

#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

#define SERVER_URL "http://YOUR_SERVER_HOST:3000/kirim-sensor"

#define TELEGRAM_ENABLED false
#define TELEGRAM_BOT_TOKEN "YOUR_TELEGRAM_BOT_TOKEN"
#define TELEGRAM_CHAT_ID "YOUR_TELEGRAM_CHAT_ID"
#define TELEGRAM_DELAY_MS 300000UL

#endif
