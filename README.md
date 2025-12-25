# 📶 ESP32 Wi-Fi Provisioning using BLE (ESP-IDF)

This project demonstrates **Wi-Fi provisioning over Bluetooth Low Energy (BLE)** on **ESP32**
using **ESP-IDF v5.x** and Espressif’s **Wi-Fi Provisioning Manager**.

The ESP32 advertises a BLE service, receives Wi-Fi credentials from a mobile phone,
connects to the network, and correctly reports provisioning status back to the app.

✅ BLE-based provisioning  
✅ Works with ESP BLE Provisioning App (Android / iOS)  
✅ Fixes **“Step-3 stuck on Checking Provisioning Status”** issue  
✅ Production-ready ESP-IDF v5.x example  

---

## 📱 Supported Mobile App

Use Espressif’s official provisioning app:

- **Android:** ESP BLE Provisioning (Play Store)
- **iOS:** ESP BLE Provisioning (App Store)

---

## 🧠 How BLE Wi-Fi Provisioning Works

1. ESP32 starts BLE advertising
2. Mobile app scans and connects to ESP32
3. User enters Wi-Fi SSID and password
4. ESP32 connects to the Wi-Fi network
5. ESP32 sends provisioning status back to the app
6. BLE provisioning service is stopped safely

---

## 🚨 Important Note – Step-3 App Issue (Fixed Here)

Many ESP32 BLE provisioning examples fail at:

> **Step-3: “Checking Wi-Fi Provisioning Status”**

### ❌ Root Cause
BLE is stopped **too early**, before the mobile app reads the final provisioning status.

### ✅ Solution Used in This Project
- BLE is kept alive until `WIFI_PROV_EVENT_END`
- App gets enough time to read success status
- BLE is de-initialized **after Step-3 completes**

This makes provisioning reliable across Android and iOS devices.

---

## 🔧 Requirements

### Hardware
- ESP32 (BLE supported)

### Software
- ESP-IDF **v5.0 or later**
- Python 3.8+
- Android / iOS phone with BLE



⚙️ ESP-IDF Configuration (menuconfig)
---
Run the following command:

`idf.py menuconfig`


Enable the following options:

```
Component config → Wi-Fi Provisioning Manager
    [*] Enable Wi-Fi provisioning
    [*] Enable BLE provisioning

Component config → Bluetooth
    [*] Bluetooth
    [*] Bluedroid enabled
```

## 🚀 Build and Flash
```
idf.py set-target esp32
idf.py menuconfig
idf.py build
idf.py flash monitor
```

## 📡 BLE Provisioning Details

| Parameter                 | Value          |
| ------------------------- | -------------- |
| BLE Device Name           | ESP32_BLE_PROV |
| Provisioning Scheme       | BLE            |
| Security                  | Security 1     |
| Proof of Possession (POP) | abcd1234       |

## 🧪 Expected Serial Output
```
Provisioning started
Received Wi-Fi credentials
Connected! IP Address: 192.168.x.x
Provisioning finished (App Step-3 completes)
```
## 📱 Mobile App Flow

1. Open ESP BLE Provisioning App

2. Tap Provision Device

3. Select ESP32_BLE_PROV

4. Enter Wi-Fi credentials

5. Enter POP (abcd1234)

6. Wait for Provisioning Successful

## 🔁 Re-Provisioning

#### If the device is already provisioned:

- BLE provisioning is skipped

- ESP32 connects directly to Wi-Fi

#### To re-provision:

- Clear NVS flash, or

- Add a reset / reprovision button in firmware

## ⚠️ Notes & Troubleshooting

- If ESP32 connects to Wi-Fi, provisioning has succeeded

- Step-3 is only a BLE status confirmation

- BLE is kept active long enough for all phones

## 🧩 Known Limitations

- Uses Bluedroid (higher RAM usage than NimBLE)

- Designed for ESP-IDF v5.x

## 🛠️ Possible Enhancements

- Re-provision button

- NimBLE support (lower memory usage)

- Custom BLE UUID

- Auto reboot after provisioning

- MQTT / HTTPS connectivity
