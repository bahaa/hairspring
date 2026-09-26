# ESP32 LED Matrix Clock

## Building

### Secrets File

Create a file `include/secrets.h` and paste this lines to it:

```c++
#pragma once

constexpr auto WIFI_SSID = ""; // Replace with your WiFi SSID
constexpr auto WIFI_PASSWORD = ""; // Replace with your WiFi password

constexpr auto HOMEKIT_PAIRING_CODE = ""; // Use a random 8 digit pairing code
```

### pioarduino

This code has been tested on [pioarduino](https://github.com/pioarduino/platformio-core) v6.2.