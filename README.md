# IoT-Based Coal Mine Safety Monitoring and Alerting System

![Status](https://img.shields.io/badge/Status-Completed%20Prototype-brightgreen)
![Platform](https://img.shields.io/badge/Platform-ESP8266%20NodeMCU-red?logo=espressif&logoColor=white)
![Domain](https://img.shields.io/badge/Domain-IoT%20%7C%20Industrial%20Safety-blueviolet)
![Built](https://img.shields.io/badge/Built-Diploma%203rd%20Year-blue)

> A real-time, Wi-Fi-enabled embedded safety monitoring prototype built around the ESP8266 (NodeMCU) that fuses combustible gas, air quality, and climate sensing with instant local alarms, a live web dashboard, and ThingSpeak cloud telemetry.

![Hardware Prototype](Module.jpeg)

## Project Overview & Scope

Underground coal mines face severe hazards from methane leaks, toxic gases, and elevated temperatures, where delayed detection can lead to explosions or asphyxiation. Conventional standalone alarms only warn workers on-site without alerting surface supervisors. This IoT safety system bridges that gap by combining multi-sensor environmental monitoring, immediate audio-visual warnings, a local live web server, and automated cloud logging.

- **Completed:** Dual-rail breadboard power distribution, ESP8266 sensor interfacing (MQ2, MQ135, DHT11), I²C OLED status display, LED + buzzer alert stage, embedded HTTP web server (`coal_mine_safety.ino`), and ThingSpeak 4-field cloud telemetry.
- **Measured Performance:** Continuous 1-second local sensor polling and OLED updates, 2-second auto-refreshing local web dashboard, and automated 20-second cloud logging intervals over Wi-Fi.
- **Purpose:** Demonstrates end-to-end embedded hardware interfacing, power stability management, and dual local-cloud IoT alerting for industrial safety applications.

## Hardware Build & Power Architecture
![Hardware Prototype](Module.jpeg)
- **Microcontroller Core:** ESP8266 NodeMCU (ESP-12E) handling analog/digital sensor acquisition, I²C display rendering, local web hosting, and Wi-Fi telemetry.
- **Dual-Rail Power Management:** Separates the `3V3` logic rail (OLED display and DHT11) from the `Vin` (5V) high-current rail powering the MQ2 and MQ135 internal heating coils to prevent voltage drops and brownout resets.
- **Gas & Environmental Sensing Stage:** Analog MQ2 sensor (`A0`) for combustible gases (methane, LPG, smoke), digital MQ135 sensor (`D6`) for toxic air quality thresholds, and DHT11 (`D5`) for ambient temperature and humidity.
- **Local Alert & Display Stage:** 0.96-inch I²C OLED (`128×64`) for live telemetry and inverted-color danger banners, paired with an active buzzer (`D7`) and warning LED (`D0`) for immediate audio-visual evacuation cues.

## System Architecture
![System Block Diagram](Block_diagram.jpeg)
```text
[ MQ2 Gas Sensor (A0) ] ──────┐
[ MQ135 Air Quality (D6) ] ───┼──► [ ESP8266 NodeMCU (ESP-12E) ] ──► [ 0.96" I2C OLED (D1/D2) ]
[ DHT11 Temp & Hum (D5) ] ────┘                 │                ──► [ Buzzer (D7) & LED (D0) ]
                                                │
                                     [ Threshold & Alert Logic ]
                                                │
                       ┌────────────────────────┴────────────────────────┐
                       ▼                                                 ▼
      [ Local HTTP Web Server (Port 80) ]              [ ThingSpeak Cloud (4 Fields / 20s) ]
## Bill of Materials (BOM)

| Component | Qty | Specification / Role |
| :--- | :---: | :--- |
| **ESP8266 NodeMCU (ESP-12E)** | 1 | 32-bit Wi-Fi microcontroller (3.3V logic, 10-bit ADC) |
| **MQ2 Gas Sensor Module** | 1 | Analog combustible gas sensor (methane, butane, smoke) |
| **MQ135 Air Quality Sensor** | 1 | Digital threshold sensor for toxic gases (CO₂, NH₃, benzene) |
| **DHT11 Sensor** | 1 | Digital temperature (0–50 °C) and humidity (20–90% RH) sensor |
| **0.96" I²C OLED Display** | 1 | 128×64 monochrome SSD1306 display (`0x3C`) for live status |
| **Active Buzzer** | 1 | 3.3V/5V audible alarm triggered during hazardous conditions |
| **Warning LED** | 1 | Visual danger indicator synchronized with the buzzer |
| **Breadboard & Jumper Wires** | 1 set | Dual-rail prototyping base and component interconnects |

## Hardware Pin Mapping

### ESP8266 (NodeMCU) GPIO Connections

| Module | Module Pin | NodeMCU Pin | Power Rail | Protocol / Function |
| :--- | :--- | :--- | :--- | :--- |
| **MQ2 Sensor** | `A0` | `A0` | `Vin` (5V) | Analog combustible gas reading (0–1023) |
| **MQ135 Sensor** | `DO` | `D6` | `Vin` (5V) | Digital toxic air state (`HIGH` = Poor) |
| **DHT11 Sensor** | `DATA` | `D5` | `3V3` | Single-wire temperature & humidity data |
| **0.96" OLED** | `SCL` | `D1` | `3V3` | I²C Serial Clock |
| **0.96" OLED** | `SDA` | `D2` | `3V3` | I²C Serial Data |
| **Active Buzzer** | `+` | `D7` | `GND` | Digital output (`HIGH` on danger) |
| **Warning LED** | Anode (`+`) | `D0` | `GND` | Digital output (`HIGH` on danger) |
| **All Modules** | `GND` | `GND` | Common | Shared ground reference |

## Software & Telemetry Workflow

1. **Sensor Acquisition:** Polls temperature and humidity from the DHT11, reads raw 10-bit gas concentration from the MQ2 (`analogRead`), and checks the digital air-quality state from the MQ135 every second.
2. **Threshold & Alert Logic:** Evaluates readings against safety limits (`gasThreshold = 600`, `tempThreshold = 40.0 °C`, or `mq135State == HIGH`). Triggers the buzzer and LED while flagging the exact hazard (`HIGH GAS!`, `TOXIC AIR!`, or `HIGH TEMP!`).
3. **OLED & Local Web Dashboard:** Renders live values and an inverted-contrast alert banner on the OLED screen, while serving an auto-refreshing HTML dashboard (`<meta http-equiv='refresh' content='2'>`) on the NodeMCU's local IP address.
4. **Cloud Telemetry:** Automatically reconnects Wi-Fi if dropped and pushes all four parameters (`Temp`, `Hum`, `MQ2`, `MQ135`) to Thingspeak every 20 seconds for remote graphing and historical tracking.

## Experimental Results

### Sample Observed Outputs

| Test Condition | Temp / Hum | MQ2 Value | MQ135 State | OLED / Web Status | Buzzer & LED |
| :--- | :--- | :---: | :---: | :--- | :--- |
| **Normal Ambient Air** | 28.4 °C / 52% | 240 | `GOOD` (`0`) | `SAFE` | `OFF` |
| **Gas / Smoke Exposure** | 29.1 °C / 50% | 745 | `GOOD` (`0`) | `HIGH GAS!` | `ON` |
| **Toxic Fume Exposure** | 29.5 °C / 51% | 410 | `POOR` (`1`) | `TOXIC AIR!` | `ON` |
| **High Heat Test** | 42.3 °C / 40% | 260 | `GOOD` (`0`) | `HIGH TEMP!` | `ON` |

### Live Serial Monitor Output Capture

```text
Connecting.....
Connected!
192.168.1.45
Upload OK
Upload OK
```

## Setup & Usage

1. Open **Arduino IDE** and install the **ESP8266** board package via Board Manager.
2. Install the required libraries from Library Manager:
   - `Adafruit GFX Library`
   - `Adafruit SSD1306`
   - `DHT sensor library` (and `Adafruit Unified Sensor`)
   - `ThingSpeak`
3. Open `coal_mine_safety.ino` and replace the placeholders with your credentials:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   unsigned long myChannelNumber = 1234567;
   const char * myWriteAPIKey = "YOUR_THINGSPEAK_WRITE_API_KEY";
   ```
4. Temporarily unplug the `Vin` rail wire powering the MQ sensors, select **NodeMCU 1.0 (ESP-12E Module)**, and click **Upload**.
5. Reconnect `Vin` after flashing completes, open the Serial Monitor at `115200 baud` to view the local IP address, and open that IP in any browser on the same Wi-Fi network.

## Known Limitations & Future Scope

- **Underground Wi-Fi Range:** Standard 2.4 GHz Wi-Fi attenuates rapidly through rock and tunnel walls; integrating **LoRa (SX1278)** or **ESP-NOW** mesh relays would enable long-range subterranean communication.
- **Sensor Pre-Heating & Calibration:** MQ-series sensors require a warm-up period to stabilize and output raw ADC values; future versions can convert readings into calibrated PPM curves and add an external Li-Ion battery with a 5V buck-boost regulator.
- **Automated Mitigation:** Adding relay-controlled exhaust fans and SMS/Telegram emergency alerts would transition the system from passive monitoring to active hazard mitigation.

## ## Repository Structure

```text
iot-coal-mine-safety-system/
├── coal_mine_safety.ino        # Main ESP8266 firmware (sensors, OLED, Web Server, ThingSpeak)
├── Block_diagram.jpeg          # System architecture block diagram
├── Module.jpeg                 # Breadboard hardware prototype
├── Thinkspeak.jpeg             # Live 4-field ThingSpeak cloud dashboard
└── README.md                   # Architecture, GPIO pinouts, BOM, and test results
```
*Complete project report and presentation slides are available upon request.*

## Contributors

- **Varikuppala Srividya** (@Srividya1089) — Hardware assembly, ESP8266 firmware, ThingSpeak integration, and testing
- **Gottumukkala Sri Vaishnavi** (@Sri-Vaishnavi-G) — Circuit integration, sensor validation, and documentation
