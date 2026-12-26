AirText | Om Bhatt
Offline phone-to-OLED messenger

Hardware
Two classic ESP32-WROOM-32 development boards, two REYAX RYLR998 UART
radios and one 128 x 64 I2C SSD1306 display. These sketches use REYAX AT
commands. An SX1278 RA-02 uses SPI and needs different software and wiring.

Wiring from images 2 and 3
Wire each radio to its own ESP32. Connect with power off.

RYLR998 VDD  -> 3V3 (never 5V)
RYLR998 GND  -> GND
RYLR998 RXD  -> GPIO14, yellow (ESP32 TX)
RYLR998 TXD  -> GPIO12, green (ESP32 RX)
RYLR998 RST  -> leave open

IMPORTANT  GPIO12 controls flash voltage during reset on many ESP32 boards.
If the radio holds this pin high, the ESP32 may fail to boot or upload.
For more reliable startup, move the green wire to GPIO27 and set RADIO_RX
to 27 on each board where you move that wire. Leave GPIO14 unchanged.

Receiver OLED only
SDA -> GPIO19, orange
SCL -> GPIO18, blue
GND -> GND
VCC -> 3V3 on a 3.3 V compatible module. The diagram shows a 5 V supply.
Keep I2C signals at 3.3 V. For a 5 V-only display, use the specified supply
and a suitable bidirectional I2C level shifter. Check the printed pin names.

Setup
1. In Arduino IDE, install "esp32 by Espressif Systems" and select ESP32
   Dev Module. Install Adafruit SSD1306 and Adafruit GFX Library with
   dependencies (including Adafruit BusIO). WiFi, WebServer and Wire
   come with the ESP32 board package.
2. Check permitted radio settings and equipment approval where you operate
   before transmitting. The example uses 866 MHz, 10 dBm, SF9, 125 kHz,
   coding rate 4/5, preamble 12 and network 18. This example configuration
   is not a claim of regulatory approval. Keep the band and modulation
   identical on both boards. The REYAX UART is assumed to use 115200 baud.
3. Open the RX sketch in its folder and upload to the OLED board. Open
   Serial Monitor at 115200 baud. Expect "Waiting for message". The sketch
   checks OLED addresses 0x3C and 0x3D and also prints messages to Serial.
4. Open the TX sketch and upload to the other board. Change the example
   Wi-Fi password before regular use. TX address is 1 and RX address is 2.
5. Join Wi-Fi Om-AirText with the example password AirText-Om27 or your
   replacement. Stay connected if the phone reports no internet. Browse
   to http://192.168.4.1/ and send a short message. No app is needed.
6. The OLED shows sender, measured RSSI and the received text. The greeting
   is not hard-coded. Up to 96 printable ASCII characters are supported.
   TX acceptance does not confirm delivery. Avoid sending private data.

Troubleshooting
If AT commands time out, check crossed UART lines, common ground, supply,
and radio baud. If only the screen stays blank, check the OLED model and
power, SDA/SCL order and Serial Monitor. An SH1106 requires another driver.

References
https://reyax.com/product/LoRa/RYLR998
https://reyax.com/upload/products_download/download_file/LoRa_AT_Command_RYLR998_RYLR498_EN.pdf
https://docs.espressif.com/projects/esptool/en/latest/esp32/advanced-topics/boot-mode-selection.html
