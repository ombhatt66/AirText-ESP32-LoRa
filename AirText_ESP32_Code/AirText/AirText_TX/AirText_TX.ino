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

#include <WiFi.h>
#include <WebServer.h>
WebServer server(80);
const char *ssid = "Om-AirText";
const char *password = "AirText-Om27";  // change before use
bool ready = false;
const char page[] PROGMEM = R"HTML(<!doctype html>
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>AirText | Om Bhatt</title>
<style>
body{margin:12vh auto;padding:0 6%;max-width:430px;background:#101b2a;color:#f4fafc;font:17px system-ui}
small{color:#8bdfd0}h1{margin:8px 0 28px;font-size:40px}
input,button{box-sizing:border-box;width:100%;font:inherit;border:none;padding:15px;border-radius:9px;margin:9px 0}
button{font-weight:bold;background:#70e6c5;color:#102439}button:disabled{opacity:.6}
</style>
<small>Om Bhatt &nbsp; / &nbsp; LoRa messenger</small><h1>AirText</h1>
<form id="f"><label for="m">Message</label>
<input id="m" name="msg" maxlength="96" required autocomplete="off" placeholder="Type a message">
<button id="b">Send</button></form>
<p id="statusText" role="status">Up to 96 printable ASCII characters.</p>
<script>
const form=document.querySelector('#f'), btn=document.querySelector('#b'), out=document.querySelector('#statusText');
form.onsubmit=async e=>{
 e.preventDefault();btn.disabled=true;out.textContent='Sending...';
 try{const r=await fetch('/send',{method:'POST',body:new URLSearchParams(new FormData(form))});
 out.textContent=await r.text();if(r.ok)form.reset();}
 catch{out.textContent='Check your Wi-Fi connection to the transmitter.';}
 finally{btn.disabled=false;}
};
</script>)HTML";

void sendText() {
  String text = server.arg("msg");
  text.trim();
  if (!ready) { server.send(503, "text/plain", "Radio offline. Check wiring and reset TX."); return; }
  if (text.length() == 0 || text.length() > 96) {
    server.send(400, "text/plain", "Enter 1 to 96 characters."); return;
  }
  for (size_t i = 0; i < text.length(); i++) {
    if (text[i] < 32 || text[i] > 126) {
      server.send(400, "text/plain", "Use English letters, numbers and ASCII punctuation."); return;
    }
  }
  bool ok = command(String("AT+SEND=2,") + text.length() + "," + text);
  server.send(ok ? 200 : 502, "text/plain", ok ?
    "TX radio accepted the message. Check the receiver for delivery." :
    "Radio error. Check Serial Monitor and restart TX.");
}

void setup() {
  Serial.begin(115200);
  ready = startRadio(1);
  Serial.println(ready ? "TX ready" : "TX radio setup failed");
  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(ssid, password)) { Serial.println("Wi-Fi failed"); return; }
  Serial.println(WiFi.softAPIP());
  server.on("/", HTTP_GET, [](){ server.send_P(200, "text/html", page); });
  server.on("/send", HTTP_POST, sendText);
  server.begin();
}
void loop() { server.handleClient(); delay(2); }
