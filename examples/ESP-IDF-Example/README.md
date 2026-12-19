# ESP-IDF Example (issue #2: ESP-IDF framework support)

This example shows how to use the `xiaozhi-mcp` library in a **pure ESP-IDF
(v5.x) project**. The Arduino core is used as an ESP-IDF component, so the
library source stays 100% identical between Arduino and ESP-IDF builds.

## Prerequisites

- ESP-IDF v5.x installed and exported (`. $IDF_PATH/export.sh`)
- Network access for the first build (the component manager downloads
  `espressif/arduino-esp32` and its dependencies)

## Build steps

```bash
cd examples/ESP-IDF-Example

# 1. Add this library as a component of the example project.
#    The component directory name must be a valid C identifier,
#    so clone it as "xiaozhi_mcp".
git clone https://github.com/toddpan/xiaozhi-esp32-mcp.git components/xiaozhi_mcp

# 2. Select your target (esp32 / esp32s3 / esp32c3 ...)
idf.py set-target esp32s3

# 3. Edit WiFi/MCP credentials in main/main.cpp, then build, flash and monitor
idf.py build flash monitor
```

The first `idf.py build` automatically resolves the managed components
declared in `components/xiaozhi_mcp/idf_component.yml`
(`espressif/arduino-esp32 >= 3.1.0`) and the Arduino core dependencies.

## How it works

- `components/xiaozhi_mcp/CMakeLists.txt` registers the library as a
  standard ESP-IDF component (`idf_component_register`) that requires the
  `arduino` component.
- `main/main.cpp` contains regular Arduino-style code (`setup()` /
  `loop()`) plus a small ESP-IDF entry point:

```cpp
extern "C" void app_main() {
  initArduino();
  setup();
  for (;;) {
    loop();
  }
}
```

- `sdkconfig.defaults` sets the options required by the Arduino core
  (`CONFIG_FREERTOS_HZ=1000`, `CONFIG_COMPILER_CXX_EXCEPTIONS=y`).

## Notes

- If your project already contains the `arduino` component (e.g. a local
  arduino-esp32 checkout), it satisfies the dependency and no managed
  component download happens.
- On ESP32 variants without onboard LED on GPIO 2, change `LED_PIN`.
