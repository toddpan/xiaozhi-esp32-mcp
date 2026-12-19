# ESP-IDF example project for the xiaozhi-mcp library.
#
# Usage (ESP-IDF v5.x):
#   1. From inside examples/ESP-IDF-Example run:
#        git clone https://github.com/toddpan/xiaozhi-esp32-mcp.git components/xiaozhi_mcp
#      (the component directory name must be a valid C identifier)
#   2. idf.py set-target esp32s3   (or esp32 / esp32c3 ...)
#   3. idf.py build flash monitor
#
# The Arduino core is resolved automatically through the library's
# idf_component.yml (espressif/arduino-esp32 managed component).
cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp-idf-mcp-example)
