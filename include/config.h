#pragma once

// Pins
constexpr int DATA_PIN = 33;
constexpr int BUZZER_PIN = 27;
constexpr auto BUILT_LED_PIN = 2;
constexpr auto BUILT_BUTTON_PIN = 0;

constexpr int MATRIX_WIDTH = 48;
constexpr int MATRIX_HEIGHT = 8;

constexpr auto NTP_SERVER = "time.nist.gov";
// POSIX Timezone identifier for Africa/Cairo
constexpr auto TIMEZONE = "EET-2EEST,M4.5.5/0,M10.5.4/24";

// Accessory
constexpr auto ACCESSORY_NAME = "HomeSpan ESP32 HairSpring Bridge";
constexpr auto ACCESSORY_HOSTNAME = "hairspring";

// Firmware
constexpr auto SKETCH_VERSION = "v0.1.0";

// Logs
constexpr auto LOGS_MAX_ENTRIES = 128;
