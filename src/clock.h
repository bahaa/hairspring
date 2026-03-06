#pragma once

class Clock : public Service::LightBulb {

  private:
    Adafruit_NeoMatrix &display_;
    Adafruit_AHTX0 &aht_;

    SpanCharacteristic *power_;
    SpanCharacteristic *hue_;
    SpanCharacteristic *saturation_;
    SpanCharacteristic *brightness_;

    sensors_event_t humidity_, temp_;
    uint32_t color_;
    float brightness_value_;
    tm time_info_;
    uint32_t last_update_time_;
    bool flash_ = false;
    uint32_t elapsed_;
    bool hum_or_temp_ = false;

  public:
    explicit Clock(Adafruit_NeoMatrix &display, Adafruit_AHTX0 &aht);
    bool update() override;
    void loop() override;
    void update_display();
};
