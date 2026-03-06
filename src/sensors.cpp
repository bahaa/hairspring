#include <Arduino.h>

#include <Adafruit_AHTX0.h>
#include <HomeSpan.h>

#include "sensors.h"

AhtTemperatureSensor::AhtTemperatureSensor(Adafruit_AHTX0 &aht) : aht_(aht) {
    current_temperature_.setRange(-50, 100);
}

void AhtTemperatureSensor::loop() {
    if (millis() - last_millis_ > 5000) {
        last_millis_ = millis();

        sensors_event_t humidity, temp;
        aht_.getEvent(&humidity, &temp);

        current_temperature_.setVal(temp.temperature);
    }
}

AhtHumiditySensor::AhtHumiditySensor(Adafruit_AHTX0 &aht) : aht_(aht) {
    current_relative_humidity_.setRange(20, 100);
}

void AhtHumiditySensor::loop() {
    if (millis() - last_millis_ > 5000) {
        last_millis_ = millis();

        sensors_event_t humidity, temp;
        aht_.getEvent(&humidity, &temp);

        current_relative_humidity_.setVal(humidity.relative_humidity);
    }
}