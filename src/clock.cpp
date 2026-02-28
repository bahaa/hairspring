#include <format>
#include <string>

#include <HomeSpan.h>

#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>
#include <Fonts/Picopixel.h>

#include "config.h"

#include "clock.h"

const uint16_t INDICATOR_COLOR = Adafruit_NeoMatrix::Color(255, 0, 0);
constexpr int INDICATOR_X = 12;

uint32_t hsv_to_rgb(float h, float s, float v);

Clock::Clock(const int pin)
    : pin(pin),
      display(Adafruit_NeoMatrix(
          MATRIX_WIDTH, MATRIX_HEIGHT, pin,
          NEO_MATRIX_TOP + NEO_MATRIX_RIGHT + // Orientation adjustments
              NEO_MATRIX_COLUMNS + NEO_MATRIX_PROGRESSIVE,
          NEO_GRB + NEO_KHZ800)),
      timeInfo(0), color(0), brightnessValue(0) {
    power = new Characteristic::On(true, true);
    hue = new Characteristic::Hue(90, true);
    saturation = new Characteristic::Saturation(60, true);
    brightness = new Characteristic::Brightness(10, true);
    brightness->setRange(0, 255, 1);

    color = hsv_to_rgb(hue->getVal<float>(), saturation->getVal<float>(),
                       brightness->getVal<float>());
    brightnessValue = brightness->getVal<float>();
}

bool Clock::update() {
    const auto h =
        hue->updated() ? hue->getNewVal<float>() : hue->getVal<float>();
    const auto s = saturation->updated() ? saturation->getNewVal<float>()
                                         : saturation->getVal<float>();
    const auto v = brightness->updated() ? brightness->getNewVal<float>()
                                         : brightness->getVal<float>();

    WEBLOG("HSV = {%f, %f, %f}", h, s, v)

    color = hsv_to_rgb(h, s, v);
    brightnessValue = brightness->getVal<float>();

    return true;
}

void Clock::loop() {
    // Clear the display
    display.setPassThruColor(0);
    display.fillScreen(0);
    if (!power->getVal<bool>()) {
        display.show();
        return;
    }
    display.setPassThruColor(color);

    if (!getLocalTime(&timeInfo)) {
        display.setCursor(0, 0);
        display.print("Conn...");
        display.show();
        return;
    }

    display.setFont(nullptr);

    const auto hours =
        std::format("{:02d}", ((timeInfo.tm_hour + 11) % 12 + 1));
    display.setCursor(0, 0);
    display.print(hours.c_str());

    const auto minutes = std::format("{:02d}", timeInfo.tm_min);
    display.setCursor(14, 0);
    display.print(minutes.c_str());

    static bool flash = false;

    if (flash) {
        display.setPassThruColor(hsv_to_rgb(0, 100, brightnessValue));
        display.drawPixel(INDICATOR_X, 2, INDICATOR_COLOR);
        display.drawPixel(INDICATOR_X, 4, INDICATOR_COLOR);
    } else {
        display.setPassThruColor(0);
        display.drawPixel(INDICATOR_X, 2, 0);
        display.drawPixel(INDICATOR_X, 4, 0);
    }

    display.setPassThruColor(color);

    display.setFont(&Picopixel);
    display.setCursor(27, 6);
    display.print(timeInfo.tm_hour >= 12 ? "PM" : "AM");

    display.show();

    static unsigned long lastUpdate = 0;
    unsigned long currentMillis = millis();

    if (currentMillis - lastUpdate >= 500) {
        lastUpdate = currentMillis;
        flash = !flash;
    }

    display.setPassThruColor();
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