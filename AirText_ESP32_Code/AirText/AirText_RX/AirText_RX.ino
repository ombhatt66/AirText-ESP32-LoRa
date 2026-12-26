// Om Bhatt | ESP32-WROOM-32 and REYAX RYLR998
#include <Arduino.h>
constexpr int RADIO_RX = 12; // green wire from TXD. See README for GPIO27 fallback.
constexpr int RADIO_TX = 14; // yellow wire to RXD
constexpr long BAND_HZ = 866000000L; // example only. Match both radios to approved settings.
constexpr unsigned long BAUD = 115200;
HardwareSerial &radio = Serial2;

bool command(const String &cmd) {
  radio.println(cmd);  // REYAX requires CR + LF
  const unsigned long start = millis();
  while (millis() - start < 2200) {
    if (!radio.available()) { delay(1); continue; }
    String line = radio.readStringUntil('\n');
    line.trim();
    if (line == "+OK") return true;
    if (line.startsWith("+ERR")) {
      Serial.println(line);
      return false;
    }
  }
  Serial.println("RYLR998 timeout. Check UART wiring and baud.");
  return false;
}

bool startRadio(int address) {
  radio.begin(BAUD, SERIAL_8N1, RADIO_RX, RADIO_TX);
  radio.setTimeout(250);
  delay(950);
  while (radio.available()) radio.read();
  if (!command("AT") && !command("AT")) return false;
  return command("AT+MODE=0") &&
         command(String("AT+ADDRESS=") + address) &&
         command("AT+NETWORKID=18") &&
         command(String("AT+BAND=") + BAND_HZ) &&
         command("AT+PARAMETER=9,7,1,12") &&
         command("AT+CRFOP=10");
}

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool displayOK = false;

bool startDisplay() {
  if (!Wire.begin(19, 18)) return false; // SDA orange, SCL blue
  for (int addr = 0x3C; addr <= 0x3D; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0)
      return oled.begin(SSD1306_SWITCHCAPVCC, addr, true, false);
  }
  return false;
}

void showText(const char *header, const char *message) {
  Serial.println(header);
  Serial.println(message);
  if (!displayOK) return;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setTextWrap(true);
  oled.setCursor(0, 0);
  oled.print(header);
  oled.drawFastHLine(0, 10, 128, SSD1306_WHITE);
  oled.setCursor(0, 14);
  oled.print(message);
  oled.display();
}

// Read the length field so commas inside the message remain intact.
bool parsePacket(char *line, char *&msg, int &rssi) {
  int length = 0, pos = 0, end = 0, snr = 0;
  if (sscanf(line, "+RCV=1,%3d,%n", &length, &pos) != 1 || pos == 0 ||
      length < 1 || length > 96) return false;
  msg = line + pos;
  if (strlen(msg) <= (size_t)length || msg[length] != ',') return false;
  if (sscanf(msg + length, ",%5d,%5d%n", &rssi, &snr, &end) != 2 ||
      end == 0 || msg[length + end] != 0) return false;
  msg[length] = 0;
  return true;
}

void setup() {
  Serial.begin(115200);
  displayOK = startDisplay();
  if (!displayOK) Serial.println("OLED missing. Check SDA 19 and SCL 18.");
  showText("AirText", "Starting receiver...");
  if (!startRadio(2)) {
    showText("Radio setup failed", "Check UART and reset.");
    while (true) delay(500);
  }
  showText("AirText", "Waiting for message");
}

void loop() {
  static char line[320];
  static size_t used = 0;
  while (radio.available()) {
    int c = radio.read();
    if (c < 0 || c == '\r') continue;
    if (c != '\n') {
      if (used < sizeof(line)) line[used++] = (char)c;
      continue;
    }
    if (used < sizeof(line)) {
      line[used] = 0;
      char *msg = nullptr;
      int rssi = 0;
      if (parsePacket(line, msg, rssi)) {
        char header[25];
        snprintf(header, sizeof(header), "From:1  RSSI:%d", rssi);
        showText(header, msg);
      }
    }
    used = 0;
  }
  delay(1);
}
