#include <Arduino.h>
#include <WiFi.h>

#include <Adafruit_AHTX0.h>
#include <Adafruit_NeoMatrix.h>
#include <HomeSpan.h>

#include "config.h"
#include "identify.h"
#include "secrets.h"
#include "sensors.h"

#include "clock.h"

#include <Fonts/TomThumb.h>

static Adafruit_AHTX0 aht;

static auto display = Adafruit_NeoMatrix(
    MATRIX_WIDTH, MATRIX_HEIGHT, DATA_PIN,
    NEO_MATRIX_TOP + NEO_MATRIX_RIGHT + // Orientation adjustments
        NEO_MATRIX_COLUMNS + NEO_MATRIX_PROGRESSIVE,
    NEO_GRB + NEO_KHZ800);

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
    homeSpan.setCompileTime();

    homeSpan.setStatusCallback([](const HS_STATUS status) {
        const char *message;
        uint16_t color;
        if (status == HS_OTA_STARTED) {
            message = "OTA...";
            color = Adafruit_NeoMatrix::Color(0, 50, 0);
        } else if (status == HS_REBOOTING) {
            message = "Reboot...";
            color = Adafruit_NeoMatrix::Color(50, 0, 0);
        } else {
            return;
        }

        display.setFont(nullptr);
        display.fillScreen(0);
        display.setCursor(0, 0);
        display.setTextColor(color);
        display.print(message);
        display.show();
    });

    if (!aht.begin()) {
        Serial.println("Could not find AHT? Check wiring");
    }

    homeSpan.begin(Category::Bridges, ACCESSORY_NAME, ACCESSORY_HOSTNAME);

    new SpanAccessory();
    new Identify();

    new SpanAccessory();
    new Identify();
    new Characteristic::Name("AHT20 Humidity Sensor");
    new AhtHumiditySensor(aht);

    new SpanAccessory();
    new Identify();
    new Characteristic::Name("AHT20 Temperature Sensor");
    new AhtTemperatureSensor(aht);

    new SpanAccessory();
    new Identify();
    new Characteristic::Name("Digital Clock");
    new Clock(display, aht);
}

void loop() {
    homeSpan.poll();
}
