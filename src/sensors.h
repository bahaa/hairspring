#pragma once

struct AhtTemperatureSensor final : Service::TemperatureSensor {
  private:
    Adafruit_AHTX0 &aht_;
    Characteristic::CurrentTemperature current_temperature_{0, true};
    uint32_t last_millis_ = 0;

  public:
    explicit AhtTemperatureSensor(Adafruit_AHTX0 &aht);
    void loop() override;
};

struct AhtHumiditySensor final : Service::HumiditySensor {
  private:
    Adafruit_AHTX0 &aht_;
    Characteristic::CurrentRelativeHumidity current_relative_humidity_{50,
                                                                       true};
    uint32_t last_millis_ = 0;

  public:
    explicit AhtHumiditySensor(Adafruit_AHTX0 &aht);
    void loop() override;
};