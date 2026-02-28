#include <Arduino.h>
#include <WiFi.h>

#include <Adafruit_NeoMatrix.h>
#include <HomeSpan.h>

#include "config.h"
#include "secrets.h"

#include "clock.h"

void setup() {
    // Start Serial Monitor for debugging
    Serial.begin(115200);

    homeSpan.setLogLevel(1);
    homeSpan.setStatusPin(BUILT_LED_PIN);
    homeSpan.setControlPin(BUILT_BUTTON_PIN);
    homeSpan.setWifiCredentials(WIFI_SSID, WIFI_PASSWORD);
    homeSpan.setHostNameSuffix("");
    homeSpan.enableOTA();
    homeSpan.enableWebLog(LOGS_MAX_ENTRIES, NTP_SERVER, TIMEZONE);
    homeSpan.setSketchVersion(SKETCH_VERSION);
    homeSpan.setPairingCode(HOMEKIT_PAIRING_CODE);

    homeSpan.begin(Category::Bridges, ACCESSORY_NAME, ACCESSORY_HOSTNAME);

    new SpanAccessory();
    new Service::AccessoryInformation();
    new Characteristic::Identify();

    new SpanAccessory();
    new Service::AccessoryInformation();
    new Characteristic::Identify();
    new Characteristic::Name("Clock");
    new Clock(DATA_PIN);
}

void loop() {
    homeSpan.poll();
}
