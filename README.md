<div align="center">

# 📡 AirText – Offline Wireless Messaging System

### ESP32 | LoRa | REYAX RYLR998 | OLED Display

**Developed by Om Bhatt**

Send messages wirelessly without internet or cellular connectivity.

</div>

---

## 📖 Introduction

AirText is an offline wireless messaging system designed using ESP32 microcontrollers and REYAX RYLR998 LoRa transceiver modules.

The project enables users to send text messages from a smartphone to a remote OLED display without requiring internet connectivity, cellular networks or external Wi-Fi routers.

The ESP32 creates its own Wi-Fi hotspot and hosts a web-based messaging interface. Messages entered through the smartphone are transmitted using LoRa communication technology.

![Project Overview](images/01_Om_Bhatt.png)

---

## 💡 Inspiration

Most modern communication systems depend on internet connectivity or cellular networks.

However, communication becomes challenging in remote areas, agricultural fields and mountainous regions where network infrastructure is limited.

The motivation behind AirText was to explore an alternative communication system using embedded electronics and long-range wireless technology.

---

## 🚀 Features

- 📡 Long-range wireless communication capability
- 🌐 No internet connection required
- 📱 Smartphone-based messaging interface
- 📲 No additional mobile application required
- 🖥️ OLED message display
- 📶 RSSI signal strength monitoring
- 🔌 USB-powered operation
- 🛠️ Compact and expandable design
- 💬 Custom text message transmission
- 📟 UART and I2C communication

---

## 🧩 Components Required

| Sr. No. | Component | Quantity |
|:---:|---|:---:|
| 1 | ESP32 Development Board | 2 |
| 2 | REYAX RYLR998 LoRa Module | 2 |
| 3 | 0.96-inch SSD1306 OLED Display | 1 |
| 4 | Breadboard | 1 |
| 5 | Jumper Wires | As required |
| 6 | USB Data Cables | 2 |
| 7 | Smartphone | 1 |

---

## ⚙️ System Architecture

```mermaid
flowchart TD
    A[Smartphone] -->|Local Wi-Fi| B[ESP32 Transmitter]
    B -->|UART Communication| C[RYLR998 LoRa Transmitter]
    C -->|Wireless LoRa Communication| D[RYLR998 LoRa Receiver]
    D -->|UART Communication| E[ESP32 Receiver]
    E -->|I2C Communication| F[OLED Display]
    E -->|USB| G[Serial Monitor]
```

---

## 🔍 Working Principle

### 1. Transmitter Section

The transmitter consists of an ESP32 development board and a REYAX RYLR998 LoRa module.

- ESP32 operates in Wi-Fi Access Point mode.
- A smartphone connects to the ESP32 hotspot.
- The user opens the web-based messaging interface.
- The ESP32 receives the entered text.
- The message is forwarded to the LoRa module using AT commands.
- The LoRa module transmits the message wirelessly.

### 2. Receiver Section

The receiver consists of an ESP32, a REYAX RYLR998 LoRa module and an OLED display.

- The LoRa module listens for incoming messages.
- ESP32 receives the data through UART.
- The received data packet is processed.
- The message, sender address and RSSI are displayed on the OLED.

---

## 🔌 Circuit Diagram and Connections

### Transmitter Circuit

![Transmitter Schematic](images/02_Om_Bhatt.png)

| RYLR998 Pin | ESP32 Pin |
|---|---|
| VDD | 3.3V |
| GND | GND |
| TXD | GPIO 12 |
| RXD | GPIO 14 |
| RST | Not Connected |

### Receiver Circuit

![Receiver Schematic](images/03_Om_Bhatt.png)

#### LoRa Module Connections

| RYLR998 Pin | ESP32 Pin |
|---|---|
| VDD | 3.3V |
| GND | GND |
| TXD | GPIO 12 |
| RXD | GPIO 14 |
| RST | Not Connected |

#### OLED Display Connections

| OLED Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 19 |
| SCL | GPIO 18 |

> [!IMPORTANT]
> Power the RYLR998 module using 3.3V.
> The receiver diagram shows a 5V OLED supply. Use 3.3V for a compatible OLED and keep I2C signals at 3.3V.
> GPIO12 is a boot-strapping pin. If startup problems occur, move the radio TXD connection to GPIO27 and update RADIO_RX in the corresponding sketch.

---

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- Web Browser
- Arduino Serial Monitor

### Required Libraries

```cpp
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
```

Install the following libraries using Arduino Library Manager.

- Adafruit GFX Library
- Adafruit SSD1306
- Adafruit BusIO

WiFi, WebServer and Wire are included with the ESP32 board package.

---

## 📡 LoRa Configuration

| Parameter | Transmitter | Receiver |
|---|:---:|:---:|
| Device Address | 1 | 2 |
| Network ID | 18 | 18 |
| Example Frequency | 866 MHz | 866 MHz |
| Baud Rate | 115200 | 115200 |
| Spreading Factor | 9 | 9 |
| Bandwidth | 125 kHz | 125 kHz |
| Coding Rate | 4/5 | 4/5 |
| Preamble Length | 12 | 12 |
| Output Power | 10 dBm | 10 dBm |

Configure radio parameters according to applicable local regulations before transmitting.

---

## 🛠️ Installation and Setup

### Step 1 – Install Arduino IDE

Download and install Arduino IDE.

[Download Arduino IDE](https://www.arduino.cc/en/software)

### Step 2 – Install ESP32 Board Package

Open Arduino IDE and navigate to Boards Manager.

Search for and install:

```text
esp32 by Espressif Systems
```

Select the following board.

```text
ESP32 Dev Module
```

### Step 3 – Upload the Code

Upload the transmitter sketch to the first ESP32 and the receiver sketch to the second ESP32.

| Device | Source Code |
|---|---|
| Transmitter | [AirText_TX.ino](AirText_TX/AirText_TX.ino) |
| Receiver | [AirText_RX.ino](AirText_RX/AirText_RX.ino) |

Set Serial Monitor to **115200 baud**.

---

## 📱 How to Use

1. Power on both ESP32 boards.
2. Open Wi-Fi settings on your smartphone.
3. Connect to the ESP32 hotspot.
4. Open your preferred web browser.
5. Enter the IP address given below.
6. Type your message.
7. Press the Send button.
8. Check the receiver OLED display.

### Network Details

| Parameter | Value |
|---|---|
| Wi-Fi SSID | Om-AirText |
| IP Address | 192.168.4.1 |
| Communication Mode | Offline |
| Message Length | Up to 96 ASCII characters |

Change the example Wi-Fi password in the transmitter code before regular use. Keep private passwords out of GitHub.

### Web Interface

[Open AirText Messenger](http://192.168.4.1/)

The interface is accessible while connected to the ESP32 hotspot.

---

## 📷 Project Gallery

### Transmitter Hardware

![Transmitter Hardware](images/04_Om_Bhatt.png)

### Complete Hardware Setup

![Complete Hardware Setup](images/05_Om_Bhatt.png)

### Receiver OLED Display

![Receiver OLED Display](images/06_Om_Bhatt.png)

### Smartphone Messaging Interface

<div align="center">

<img src="images/07_Om_Bhatt.png" width="450" alt="AirText Smartphone Interface">

</div>

> The display messages in images 5–7 have been digitally edited to illustrate "Hello from Om". The included web interface has different styling.

---

## 📟 Example Output

### Message Sent

```text
Hello from Om
```

### Receiver OLED Display

```text
From:1    RSSI:-19
---------------------
Hello from Om
```

### Example LoRa AT Command

```text
AT+SEND=2,13,Hello from Om
```

### Example Received Data

```text
+RCV=1,13,Hello from Om,-19,7
```

| Parameter | Description |
|---|---|
| 1 | Sender Address |
| 13 | Message Length |
| Hello from Om | Received Message |
| -19 | Example RSSI Value |
| 7 | Example SNR Value |

---

## 🧪 Testing and Verification

| Test | Status |
|---|---|
| Message Parser | ✅ Passed |
| 135 Desktop Parser Checks | ✅ Passed |
| ESP32 Compilation | Pending |
| Hardware Communication | Pending |
| Maximum Range Testing | Pending |
| Power Consumption Testing | Pending |

Run the desktop parser tests using the following command on Linux, macOS or WSL with a C++17 compiler.

```bash
sh tests/run.sh
```

The current implementation supports one-way messaging. Delivery acknowledgement and application-level encryption are not implemented.

---

## 🌍 Applications

- Remote agricultural communication
- Industrial notification systems
- Camping and trekking
- Construction site communication
- Remote monitoring stations
- Warehouse notifications
- Educational and research projects
- Experimental off-grid messaging

---

## 🔮 Future Improvements

- [ ] Two-way messaging system
- [ ] Message delivery acknowledgement
- [ ] End-to-end encryption
- [ ] Rechargeable battery integration
- [ ] Solar-powered operation
- [ ] GPS location sharing
- [ ] Multiple receiver support
- [ ] Message history storage
- [ ] Incoming message notification buzzer
- [ ] Custom PCB design
- [ ] 3D-printed enclosure

---

## 📂 Repository Contents

| Folder / File | Description |
|---|---|
| [AirText_TX](AirText_TX/) | Transmitter firmware |
| [AirText_RX](AirText_RX/) | Receiver firmware |
| [images](images/) | Circuit diagrams and hardware photographs |
| [tests](tests/) | Message parser tests |
| [README.md](README.md) | Project documentation |

---

## 📚 References

- [REYAX RYLR998 LoRa Module](https://reyax.com/product/LoRa/RYLR998)
- [REYAX AT Command Guide](https://reyax.com/upload/products_download/download_file/LoRa_AT_Command_RYLR998_RYLR498_EN.pdf)
- [ESP32 Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [Arduino Documentation](https://docs.arduino.cc/)
- [Adafruit SSD1306 Library](https://github.com/adafruit/Adafruit_SSD1306)

---

## 👨‍💻 Author

### Om Bhatt

Electronics and Communication Engineering

**Areas of Interest**

- Embedded Systems
- Internet of Things (IoT)
- Wireless Communication
- Microcontrollers
- PCB Designing
- Hardware Development

---

<div align="center">

### ⭐ If you find this project useful, consider giving it a star!

**Designed and Developed by Om Bhatt**

</div>
