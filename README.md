# IoT-Based Coal Mine Safety Monitoring and Alerting System

![Status](https://img.shields.io/badge/Status-Completed%20Prototype-brightgreen)
![Platform](https://img.shields.io/badge/Platform-ESP8266%20NodeMCU-E7352C?logo=espressif&logoColor=white)
![Domain](https://img.shields.io/badge/Domain-IoT%20%7C%20Industrial%20Safety-6F42C1)
![Milestone](https://img.shields.io/badge/Built-Diploma%20Industrial%20Training-blue)

> A real-time, Wi-Fi-enabled embedded safety monitoring prototype built around the ESP8266 (NodeMCU) that fuses combustible gas, air quality, and temperature/humidity sensing with instant audio-visual alarms, a live local web dashboard, and ThingSpeak cloud telemetry.

![Hardware Prototype](Hardware_Module.jpeg)

## Project Overview & Scope
Underground coal mines face severe hazards from methane leaks, toxic gases, and sudden heat spikes, where delayed detection can lead to explosions or asphyxiation. Conventional standalone alarms only warn workers on-site without alerting surface supervisors. Built during Diploma industrial training, this IoT safety monitor combines multi-sensor hazard detection, immediate local evacuation warnings, an on-device HTTP web server, and automated cloud logging.

- **Completed:** Modular Zero-PCB / dual-rail power distribution, ESP8266 sensor interfacing (MQ-2, MQ-135, DHT11), 0.96" I²C OLED status UI, buzzer + Red LED alarm stage, embedded HTTP web server (`src/code.ino`), and 4-field ThingSpeak cloud telemetry.
- **Measured Performance:** Continuous **1-second** local sensor polling and OLED refresh, **2-second** auto-refreshing local web dashboard (Port 80), and automated **20-second** ThingSpeak cloud uploads with Wi-Fi auto-reconnect.
- **Purpose:** Demonstrates end-to-end embedded sensor interfacing, dual-rail power stability for heated gas sensors, and hybrid local + cloud IoT alerting.

## Hardware Build & Power Architecture
- **Microcontroller Core:** NodeMCU ESP8266 (ESP-12E, 32-bit Xtensa L106 CPU at 80–160 MHz, 802.11 b/g/n Wi-Fi) mounted in a modular prototype layout handling sensor acquisition, I²C OLED rendering, HTTP web hosting, and cloud telemetry.
- **Dual-Rail Power Management:** Separates the `3V3` logic rail (OLED display and DHT11) from the `Vin` (5V) high-current rail powering the MQ-2 and MQ-135 internal heating coils (`SnO₂` sensing layers) to prevent voltage sags and brownout resets.
- **Gas & Climate Sensing Stage:** Analog MQ-2 sensor (`A0`) for combustible gases (methane, LPG, propane, smoke), digital MQ-135 sensor (`D6`) for toxic air quality thresholds (`NH₃`, `NOx`, `CO₂`, diesel exhaust), and DHT11 (`D5`) for ambient temperature and humidity.
- **Local Alert & Display Stage:** 0.96-inch I²C OLED (`128×64`, `0x3C`) for live readings and inverted-contrast danger banners, paired with an active buzzer (`D7`) and a Red alert LED (`D0` via `220 Ω` resistor) for immediate audio-visual warnings.

## System Architecture

![System Block Diagram](Block_Diagram.jpeg)

    [ MQ-2 Gas Sensor (A0) ] ──────┐
    [ MQ-135 Air Quality (D6) ] ───┼──► [ ESP8266 NodeMCU (ESP-12E) ] ──► [ 0.96" I²C OLED (D1/D2) ]
    [ DHT11 Temp & Hum (D5) ] ─────┘                 │                ──► [ Buzzer (D7) & Red LED (D0) ]
                                                     │
                                          [ Threshold & Alert Logic ]
                                                     │
                            ┌────────────────────────┴────────────────────────┐
                            ▼                                                 ▼
           [ Local HTTP Web Server (Port 80) ]              [ ThingSpeak Cloud (4 Fields / 20s) ]

## Bill of Materials (BOM)

| Component | Qty | Specification / Role |
| :--- | :---: | :--- |
| **NodeMCU ESP8266 (ESP-12E)** | 1 | 32-bit Wi-Fi microcontroller (3.3V logic, 10-bit ADC) |
| **MQ-2 Gas Sensor Module** | 1 | Analog combustible gas sensor (methane, LPG, smoke) |
| **MQ-135 Air Quality Sensor** | 1 | Digital threshold sensor for toxic pollutants (`CO₂`, `NH₃`, `NOx`) |
| **DHT11 Sensor** | 1 | Digital temperature (0–50 °C) and humidity (20–90% RH) sensor |
| **0.96" I²C OLED Display** | 1 | 128×64 monochrome SSD1306 display (`0x3C`) for live status |
| **Active Buzzer** | 1 | Audible evacuation alarm triggered on threshold breach |
| **Red Alert LED + `220 Ω` Resistor** | 1 set | Visual hazard indicator with 1/4W current-limiting resistor |
| **Zero PCB (6×4) / Micro-USB Cable & Wires** | 1 set | Modular soldered interconnect board, USB power/flashing, and wiring |

## Hardware Pin Mapping

### NodeMCU ESP8266 GPIO Connections

| Module | Module Pin | NodeMCU Pin (GPIO) | Power Supply | Protocol / Function |
| :--- | :---: | :---: | :---: | :--- |
| **MQ-2 Sensor** | `AO` | `A0` (`ADC0`) | `Vin` (5V) | Analog combustible gas reading (0–1023) |
| **MQ-135 Sensor** | `DO` | `D6` (`GPIO 12`) | `Vin` (5V) | Digital toxic air state (`HIGH` = Poor) |
| **DHT11 Sensor** | `DATA` | `D5` (`GPIO 14`) | `3V3` | Single-wire temperature & humidity data |
| **0.96" OLED** | `SCL` | `D1` (`GPIO 5`) | `3V3` | I²C Serial Clock |
| **0.96" OLED** | `SDA` | `D2` (`GPIO 4`) | `3V3` | I²C Serial Data |
| **Active Buzzer** | `(+)` / `(-)` | `D7` (`GPIO 13`) / `GND` | GPIO Driven | Digital alarm output (`HIGH` on danger) |
| **Red Alert LED** | Anode `(+)` / Cathode `(-)` | `D0` (`GPIO 16`) via `220 Ω` / `GND` | GPIO Driven | Visual alert output (`HIGH` on danger) |
| **All Modules** | `GND` | `GND` | Common | Shared ground reference |

## Software & Telemetry Workflow
1. **Sensor Acquisition:** Polls temperature and humidity from the DHT11, reads raw 10-bit gas concentration from the MQ-2 (`analogRead`), and checks the digital air-quality pin from the MQ-135 every 1 second.
2. **Threshold & Alert Logic:** Evaluates readings against safety limits (`gasThreshold = 600`, `tempThreshold = 40.0 °C`, or `mq135State == HIGH`). Drives `LED_PIN` and `BUZZER_PIN` `HIGH` while selecting the specific hazard banner (`HIGH GAS!`, `TOXIC AIR!`, or `HIGH TEMP!`).
3. **OLED & Local Web Dashboard:** Renders live metrics and an inverted-contrast alert banner on the OLED, while serving an auto-refreshing HTML status page (`<meta http-equiv='refresh' content='2'>`) displaying live readings and `SAFE` / `DANGER` status on the NodeMCU's local IP.
4. **ThingSpeak Cloud Telemetry:** Automatically reconnects Wi-Fi if dropped and uploads all four channels (`Field 1`: Temp, `Field 2`: Humidity, `Field 3`: MQ-2, `Field 4`: MQ-135) to ThingSpeak every 20 seconds for remote graphing and historical tracking.

## Experimental Results

![ThingSpeak Live 4-Field Telemetry Dashboard](Thingspeak.jpeg)

### Sample Observed Outputs

| Test Condition | Temp / Hum | MQ-2 Value | MQ-135 State | OLED Banner | Web Status | Buzzer & LED |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **Normal Ambient Air** | 28.4 °C / 52% | 240 | `GOOD` (`0`) | `SAFE` | `SAFE` | `OFF` |
| **Gas / Smoke Exposure** | 29.1 °C / 50% | 745 | `GOOD` (`0`) | `HIGH GAS!` | `DANGER` | `ON` |
| **Toxic Fume Exposure** | 29.5 °C / 51% | 410 | `POOR` (`1`) | `TOXIC AIR!` | `DANGER` | `ON` |
| **High Heat Test** | 42.3 °C / 40% | 260 | `GOOD` (`0`) | `HIGH TEMP!` | `DANGER` | `ON` |

### Live Serial Monitor Output Capture

    Connecting.....
    Connected!
    192.168.1.45
    Upload OK
    Upload OK

## Setup & Usage
1. Open **Arduino IDE** and install the **ESP8266** board package via **Boards Manager**.
2. Install the required libraries via **Library Manager**:
   - `Adafruit GFX Library`
   - `Adafruit SSD1306`
   - `DHT sensor library` (and `Adafruit Unified Sensor`)
   - `ThingSpeak`
3. Open `src/code.ino` and replace the credential placeholders with your own Wi-Fi and ThingSpeak values:

       const char* ssid = "YOUR_WIFI_SSID";
       const char* password = "YOUR_WIFI_PASSWORD";
       unsigned long myChannelNumber = 1234567;
       const char * myWriteAPIKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

4. Temporarily disconnect the `Vin` jumper powering the MQ heaters if USB current drops during flashing, select **NodeMCU 1.0 (ESP-12E Module)**, and click **Upload**.
5. Reconnect `Vin`, open the Serial Monitor at **`115200 baud`** to read the assigned local IP address, and open it in any browser on the same Wi-Fi network.

## Known Limitations & Future Scope
- **Underground Connectivity:** Standard 2.4 GHz Wi-Fi attenuates rapidly through rock and mine tunnels; integrating **LoRa (SX1278)** or **ESP-NOW** mesh relays would enable long-range subterranean alerting.
- **Sensor Pre-Heating & PPM Calibration:** MQ-series heaters require a warm-up period to stabilize and output raw ADC counts; future versions can add a boot warm-up timer, convert raw values into calibrated PPM curves, and run on a Li-Ion pack with a 5V regulator.
- **Automated Mitigation:** Adding relay-controlled ventilation fans or power-cutoff contactors for heavy machinery would upgrade the unit from passive monitoring to active hazard prevention.

## Repository Structure

    IoT-Coal-Mine-Safety-Monitor-and-Alert-System-Using-ESP8266/
    ├── src/
    │   └── main.ino             # Main ESP8266 firmware (sensors, OLED, Web Server, ThingSpeak)
    ├── Block_Diagram.jpeg       # System architecture block diagram
    ├── Hardware_Module.jpeg     # Assembled hardware prototype
    ├── Thingspeak.jpeg          # Live 4-field ThingSpeak cloud dashboard
    └── README.md                # Architecture, GPIO pinouts, BOM, and test results

> Complete industrial training report and presentation slides are available upon request.

## Contributors
- **Varikuppala Srividya** ([@Srividya1089](https://github.com/Srividya1089)) — Hardware assembly, ESP8266 firmware, ThingSpeak integration, and testing
- **Gottumukkala Sri Vaishnavi** ([@Sri-Vaishnavi-G](https://github.com/Sri-Vaishnavi-G)) — Circuit integration, sensor validation, and documentation
