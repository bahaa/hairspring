#include <format>
#include <string>

#include <HomeSpan.h>

#include <Adafruit_AHTX0.h>
#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>
#include <Fonts/TomThumb.h>

#include "config.h"

#include "clock.h"

constexpr int INDICATOR_X = 12;

static uint32_t hsv_to_rgb(float h, float s, float v);

Clock::Clock(Adafruit_NeoMatrix &display, Adafruit_AHTX0 &aht)
    : display_(display), aht_(aht), humidity_(0), temp_(0), color_(0),
      brightness_value_(0), time_info_(0), last_update_time_(0), elapsed_(0) {

    power_ = new Characteristic::On(true, true);
    hue_ = new Characteristic::Hue(90, true);
    saturation_ = new Characteristic::Saturation(60, true);
    brightness_ = new Characteristic::Brightness(10, true);
    brightness_->setRange(0, 255, 1);

    color_ = hsv_to_rgb(hue_->getVal<float>(), saturation_->getVal<float>(),
                        brightness_->getVal<float>());
    brightness_value_ = brightness_->getVal<float>();
    aht_.getEvent(&humidity_, &temp_);
}

bool Clock::update() {
    const auto h =
        hue_->updated() ? hue_->getNewVal<float>() : hue_->getVal<float>();
    const auto s = saturation_->updated() ? saturation_->getNewVal<float>()
                                          : saturation_->getVal<float>();
    const auto v = brightness_->updated() ? brightness_->getNewVal<float>()
                                          : brightness_->getVal<float>();

    WEBLOG("HSV = {%f, %f, %f}", h, s, v)

    color_ = hsv_to_rgb(h, s, v);
    brightness_value_ = brightness_->getVal<float>();

    return true;
}

void Clock::loop() {
    if (const unsigned long current_millis = millis();
        current_millis - last_update_time_ >= 500) {
        last_update_time_ = current_millis;
        flash_ = !flash_;
        elapsed_++;

        // Read sensors every 5 seconds.
        if (elapsed_ % 10 == 0) {
            aht_.getEvent(&humidity_, &temp_);
        }

        // Toggle between temperature and humidity every 10 seconds.
        if (elapsed_ % 20 == 0) {
            hum_or_temp_ = !hum_or_temp_;
        }
    } else {
        delay(1);
        return;
    }

    update_display();
    display_.setPassThruColor();
    display_.setFont(nullptr);
}

void Clock::update_display() {
    const auto foreground_color = color_;
    constexpr auto background_color = 0;

    // Clear the display
    display_.setPassThruColor(background_color);
    display_.fillScreen(background_color);

    // If the power is off, just turn off all leds and return
    if (!power_->getVal<bool>()) {
        display_.show();
        return;
    }

    display_.setPassThruColor(foreground_color);

    if (!getLocalTime(&time_info_)) {
        display_.setCursor(0, 0);
        display_.print("Conn...");
        display_.show();
        return;
    }

    const auto hours =
        std::format("{:02d}", ((time_info_.tm_hour + 11) % 12 + 1));
    display_.setCursor(0, 1);
    display_.print(hours.c_str());

    const auto minutes = std::format("{:02d}", time_info_.tm_min);
    display_.setCursor(14, 1);
    display_.print(minutes.c_str());

    if (flash_) {
        display_.drawPixel(INDICATOR_X, 3, foreground_color);
        display_.drawPixel(INDICATOR_X, 5, foreground_color);
    } else {
        display_.setPassThruColor(background_color);
        display_.drawPixel(INDICATOR_X, 3, background_color);
        display_.drawPixel(INDICATOR_X, 5, background_color);
    }

    display_.setPassThruColor(foreground_color);

    display_.setFont(&TomThumb);
    display_.setCursor(26, 8);
    display_.print(time_info_.tm_hour >= 12 ? "PM" : "AM");

    const auto hum_temp_str =
        hum_or_temp_
            ? std::format("{:02d}c", static_cast<int>(round(temp_.temperature)))
            : std::format("{:02d}%",
                          static_cast<int>(round(humidity_.relative_humidity)));
    display_.setCursor(37, 8);
    display_.print(hum_temp_str.c_str());

    display_.show();
}

uint32_t hsv_to_rgb(const float h, const float s, const float v) {
    float r, g, b;

    LedPin::HSVtoRGB(h, s / 100.0f, v / 100.0f, &r, &g, &b);

    const auto red = static_cast<uint8_t>(r * 255);
    const auto green = static_cast<uint8_t>(g * 255);
    const auto blue = static_cast<uint8_t>(b * 255);

    return (static_cast<uint32_t>(red) << 16) |
           (static_cast<uint32_t>(green) << 8) | blue;
}