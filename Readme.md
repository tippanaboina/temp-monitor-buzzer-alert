## MCP9808 Temperature Sensor

A simple ESP32-S3 program that reads temperature from the MCP9808 sensor over I2C and prints it continuously.

## Hardware
ESP32-S3 dev board
MCP9808 breakout board

## Wiring
SDA -> GPIO3
SCL -> GPIO4
VDD -> 3.3V
GND -> GND
A0, A1, A2 -> GND

## How it works
Sets up an I2C master bus and adds the MCP9808 as a device at address 0x18. Reads the 2-byte temperature register (0x05), masks out flag bits, checks the sign bit, and converts the raw value to degrees Celsius using the datasheet formula.

Work in progress

## Build & Run
idf.py build
idf.py -p PORT flash monitor

## Files
main.c - calls init and read in a loop
mcp9808.c - I2C driver and temperature conversion logic
mcp9808.h - function declarations

## References
Peripheral docs: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/i2c.html

Sensor datasheet:https://ww1.microchip.com/downloads/aemDocuments/documents/OTH/ProductDocuments/DataSheets/MCP9808-0.5C-Maximum-Accuracy-Digital-Temperature-Sensor-Data-Sheet-DS20005095B.pdf