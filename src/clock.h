#pragma once

class Clock : public Service::LightBulb {

  private:
    const int pin;

    Adafruit_NeoMatrix display;

    SpanCharacteristic *power;
    SpanCharacteristic *hue;
    SpanCharacteristic *saturation;
    SpanCharacteristic *brightness;

    uint32_t color;
    float brightnessValue;
    tm timeInfo;

  public:
    explicit Clock(int pin);
    bool update() override;
    void loop() override;
};
