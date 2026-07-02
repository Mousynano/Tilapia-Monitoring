# Tilapia-Monitoring

ESP32 firmware and MATLAB Fuzzy Inference System (FIS) files for real-time water quality monitoring and rule-based actuator control in red tilapia fry aquaculture.

This repository accompanies the manuscript:

> Real-Time Water Quality Monitoring and Control for Red Tilapia Fry Using Mamdani Fuzzy Logic and IoT-Based Web Monitoring

## Repository Contents

| Path | Description |
| --- | --- |
| `MonitoringSystem/` | PlatformIO project for the ESP32 monitoring and control firmware. |
| `MonitoringSystem/src/main.cpp` | Main firmware logic for sensor reading, fuzzy inference, actuator control, LCD display, RTC/NTP handling, WiFi, and HTTP JSON transmission. |
| `MonitoringSystem/include/Fuzzy_Set.h` | Membership functions for temperature, turbidity, pH, pump output, and heater output. |
| `MonitoringSystem/include/Fuzzy_Rule.h` | The 27 Mamdani IF-THEN fuzzy rules used by the embedded controller. |
| `MonitoringSystem/include/Config.example.h` | Example local configuration file for WiFi, server endpoint, and Telegram notification settings. |
| `MATLAB/Monitoring Ikan Nila.fis` | Reference MATLAB FIS configuration used for simulation and consistency checking. |
| `Real-Time Water Quality Monitoring and Control for Red Tilapia Fry Using Mamdani Fuzzy Logic and IoT-Based Web Monitoring.pdf` | Manuscript PDF snapshot included in the submitted repository archive. |

## System Overview

The firmware performs the following operations:

1. Reads temperature using a DS18B20 sensor.
2. Reads pH using a pH 4502C sensor with calibrated ADC reference points.
3. Reads turbidity using a SEN0189 turbidity sensor and ADC-to-NTU mapping.
4. Evaluates a Mamdani fuzzy controller with 3 inputs, 2 outputs, and 27 IF-THEN rules.
5. Controls a water pump relay and heater relays based on the defuzzified outputs.
6. Displays the latest readings and actuator states on a 20x4 I2C LCD.
7. Sends monitoring records to a configured HTTP endpoint every 5 minutes.

## Hardware Used

| Component | Purpose |
| --- | --- |
| ESP32 development board | Main microcontroller |
| DS18B20 | Water temperature measurement |
| pH 4502C sensor module | pH measurement |
| SEN0189 turbidity sensor | Turbidity trend measurement |
| DS3231 RTC | Local timestamp source |
| 20x4 I2C LCD | Local display |
| Relay modules | Water pump and heater switching |
| Water pump and heater | Actuators controlled by fuzzy outputs |

## Software Requirements

- PlatformIO
- Arduino framework for ESP32
- MATLAB Fuzzy Logic Toolbox, for opening and inspecting the `.fis` reference file

PlatformIO dependencies are declared in `MonitoringSystem/platformio.ini`.

## Local Configuration

The public repository does not include WiFi passwords or local server credentials.

To configure a deployment:

1. Copy `MonitoringSystem/include/Config.example.h` to `MonitoringSystem/include/Config.h`.
2. Edit `Config.h` with the local WiFi SSID, WiFi password, HTTP endpoint, and optional Telegram settings.
3. Keep `Config.h` local. It is ignored by Git.

Example:

```cpp
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define SERVER_URL "http://YOUR_SERVER_HOST:3000/kirim-sensor"
#define TELEGRAM_ENABLED false
```

If `Config.h` is not present, the firmware still compiles with placeholder values.

## Build and Upload

From the PlatformIO project directory:

```bash
cd MonitoringSystem
pio run
pio run --target upload
pio device monitor
```

The default environment is `esp32dev`.

## HTTP Payload

The firmware sends a JSON payload to `SERVER_URL` every 5 minutes:

```json
{
  "temperature": 28.50,
  "ph": 7.20,
  "turbidity": 35,
  "fuzzy_pump_value": 0.7345,
  "fuzzy_heater_value": 0.0000,
  "fuzzy_rules_count": 2,
  "fuzzy_rules": ["R14", "R17"],
  "waterpump": "ON",
  "heater": "OFF",
  "timestamp": "12:30:00"
}
```

The web monitoring backend is expected to expose a JSON POST endpoint compatible with this payload. The backend implementation is not included in this software archive.

## Fuzzy Controller

The controller uses three input variables:

| Variable | Linguistic sets |
| --- | --- |
| Temperature | cold, normal, hot |
| Turbidity | clear, medium, high |
| pH | acidic, normal, basic |

The outputs are binary-like fuzzy actuator decisions:

| Output | Linguistic sets |
| --- | --- |
| Water pump | off, on |
| Heater | off, on |

The 27 rules are implemented in `MonitoringSystem/include/Fuzzy_Rule.h`.

## Reproducibility Notes

- The firmware and MATLAB FIS file are intended to document and reproduce the embedded fuzzy-control logic reported in the manuscript.
- Sensor calibration constants are site-specific and should be recalibrated before reuse in a different aquarium or hardware setup.
- The manuscript reports simulation-to-hardware implementation consistency, not a long-term biological efficacy validation.
- The current turbidity mapping follows the configuration used in the study and may require refinement for better medium/high turbidity discrimination.

## Citation

Please cite the archived Zenodo release DOI generated from the GitHub release. GitHub will also display citation metadata from `CITATION.cff`.

## License

This software is released under the MIT License. See `LICENSE`.
