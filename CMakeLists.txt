# CMakeLists.txt for the xiaozhi-mcp library
#
# This file is only used by ESP-IDF (v5.x). Arduino IDE and PlatformIO ignore
# it and use src/, examples/ and library.properties instead.
#
# How to build with ESP-IDF:
#   1. Create (or open) an ESP-IDF project.
#   2. Clone this repository into the project's `components/` directory and
#      make sure the component directory name is a valid C identifier,
#      e.g. `components/xiaozhi_mcp`:
#        git clone https://github.com/toddpan/xiaozhi-esp32-mcp.git components/xiaozhi_mcp
#   3. Add `xiaozhi_mcp` to the REQUIRES list of your main component.
#   4. `idf.py build`
#   The Arduino core is resolved automatically through idf_component.yml
#   (espressif/arduino-esp32) or by an already installed `arduino` component.
#   A ready-to-build example is available under examples/ESP-IDF-Example.

idf_component_register(SRCS "src/WebSocketMCP.cpp"
                       INCLUDE_DIRS "src"
                       REQUIRES arduino)

# Kept for backward compatibility with older project code
target_compile_definitions(${COMPONENT_LIB} PUBLIC ESP32)

# Match the Arduino core build options (no C++ RTTI)
target_compile_options(${COMPONENT_LIB} PRIVATE -fno-rtti)
