# Yantra-Pulse
### Retrofit Predictive Maintenance Pod for MSME Industrial Belts
*Designed for small manufacturing clusters: Howrah, Liluah, Belur (Foundries, Lathes, Blowers & Pumps)*

---

##  Executive Summary

**Yantra-Pulse** transforms legacy 20–50 HP industrial induction motors, blowers, and pumps into intelligent, connected assets in **under 5 minutes** without machine shutdown or line alteration.

* **Target Hardware BOM:** ₹2,200 – ₹2,800 INR (Actual Engineered BOM: **₹2,430 INR**)
* **Zero-Internet Autonomous Operation:** No factory Wi-Fi or broadband needed. All DSP Fourier transforms run on-device, and alerts are dispatched via direct cellular telephony (automated phone calls & multilingual SMS).
* **Languages Supported:** Bengali (বাংলা), Hindi (हिन्दी), and English.
* **Economic Impact:** Avoids ₹20,000 – ₹75,000 per day in unplanned breakdown losses.

---

## 🛠️ Hardware & PCB Design Showcase (Rev A Verified)

#### 80 x 56 mm 2-Layer KiCad Production Layout Preview:
![Yantra-Pulse PCB Layout Preview](hardware/Pics/yantra_pulse_layout_preview.png)

#### KiCad CAD Layer Views (Red F.Cu Copper Zones & Green B.Cu Ground Shield):
| Top Copper (F.Cu) & Routing | Bottom Copper (B.Cu) Solid Ground Shield |
| :---: | :---: |
| ![Front Copper CAD View](hardware/Pics/FRONT_COPPER.svg) | ![Back Copper Ground Layer](hardware/Pics/BACK_COPPER.svg) |

> 🌐 **Interactive Web Inspector:** Open [`hardware/Pics/interactive_pcb_viewer.html`](hardware/Pics/interactive_pcb_viewer.html) in any browser to inspect layers, zoom/pan, and examine traces with zero software installation required!

---

## 📦 Industrial Enclosure & 3D CAD Showcase (Watertight STL)

#### Standalone 3D CAD Product Model (Fusion 360 / SolidWorks Viewport Style):
<p align="center">
  <img src="hardware/Pics/yantra_pulse_cad_product_render.jpg" alt="Yantra-Pulse Standalone 3D CAD Product Model" width="550" />
</p>

#### Field Deployment Prototype: Rugged IP65 Enclosure on Induction Motor
![Yantra-Pulse Enclosure Motor Mount Deployment](hardware/Pics/yantra_pulse_prototype_enclosure.jpg)

#### 3D STL CAD Model Views (Base, Lid & Assembly):
| Assembled Isometric View ($87.0 \times 63.0 \times 33.0\text{ mm}$) | Exploded Assembly & Internal Standoff Alignment |
| :---: | :---: |
| ![Yantra-Pulse Assembled Enclosure](hardware/Pics/enclosure_isometric_assembled.png) | ![Yantra-Pulse Exploded Enclosure](hardware/Pics/enclosure_exploded_view.png) |

| Base Chassis: 4x PCB Standoffs, N52 Magnet Pocket & Ports | Top Lid: OLED Display Window, 3x LEDs & Buzzer Grill |
| :---: | :---: |
| ![Base Chassis CAD](hardware/Pics/enclosure_base_cad.png) | ![Top Lid CAD](hardware/Pics/enclosure_lid_cad.png) |

* **Watertight 3D Printable Binary STL Files:**
  * Base Chassis: [`hardware/enclosure/YantraPulse_Base.stl`](hardware/enclosure/YantraPulse_Base.stl)
  * Top Cover: [`hardware/enclosure/YantraPulse_Lid.stl`](hardware/enclosure/YantraPulse_Lid.stl)
  * Full Mated Assembly: [`hardware/enclosure/YantraPulse_Assembly.stl`](hardware/enclosure/YantraPulse_Assembly.stl)
* 🌐 **Interactive 3D WebGL Inspector:** Open [`hardware/enclosure/enclosure_3d_viewer.html`](hardware/enclosure/enclosure_3d_viewer.html) in any browser to rotate, pan, toggle wireframe, and inspect models directly in 3D!
* 📖 **Slicing & Assembly Guide:** See [`hardware/enclosure/README.md`](hardware/enclosure/README.md) for PETG/ABS print settings, infill density, and hardware fastener BOM.

---

## 📂 Repository Structure

```
Yantra-Pulse/
├── hardware/
│   ├── README.md                             # Hardware Showcase & Visual Gallery (Pics, 3D Renders, Specs)
│   ├── Pics/                                 # Visual PCB Gallery (No KiCad Needed to View!)
│   │   ├── PER_R.svg                         # 3D Isometric Hardware Perspective Render
│   │   ├── TOP_R.svg                         # Top Orthographic Component Layout Render
│   │   ├── FRONT_COPPER.svg                  # Front Copper Layer (F.Cu - Traces & Power Rails)
│   │   ├── BACK_COPPER.svg                   # Back Copper Layer (B.Cu - Solid Ground Plane)
│   │   ├── YantraPulse_Schematic.svg         # High-Resolution ISO Title Block Schematic
│   │   └── interactive_pcb_viewer.html       # Standalone Interactive Web PCB Inspector
│   ├── enclosure/                            # 3D Printable Industrial Enclosure (CAD & STL Files)
│   │   ├── YantraPulse_Base.stl              # Lower Chassis Base with Standoffs & Magnet Pocket
│   │   ├── YantraPulse_Lid.stl               # Top Cover with OLED Window, Buzzer Grill & Lightpipes
│   │   ├── YantraPulse_Assembly.stl          # Complete Mated Enclosure Assembly
│   │   ├── enclosure_3d_viewer.html          # Interactive WebGL 3D STL Inspector (Three.js)
│   │   └── README.md                         # 3D Printing & Mechanical Assembly Manual
│   ├── kicad/
│   │   ├── yantra_pulse.kicad_pcb            # KiCad Production PCB File (80x56mm)
│   │   ├── yantra_pulse.kicad_pro            # KiCad Project Configuration
│   │   ├── bom.csv                           # Full Itemized Bill of Materials
│   │   ├── positions.csv                     # Automated SMT Pick & Place Centroid File
│   │   └── exports/
│   │       ├── YantraPulse_Schematic.pdf     # Vector Printable Schematic PDF
│   │       ├── YantraPulse_PCB_Top.svg       # Board Outline & Layout SVG
│   │       └── YantraPulse_BOM.csv           # KiCad-generated BOM
│   ├── CIRCUIT_DESIGN_GUIDE.md               # Deep Engineering Circuit Breakdown
│   └── BOM_ANALYSIS.md                       # Cost Analysis & Component Sourcing
├── firmware/
│   ├── src/
│   │   ├── Config.h                              # Pins, FFT Window, ISO Thresholds
│   │   ├── VibroDSP.h / VibroDSP.cpp             # Core 0: 2048-pt FFT & Fault Classifier
│   │   ├── GsmNotifier.h / GsmNotifier.cpp       # Core 1: Cellular Voice Call & Multilingual SMS
│   │   ├── WebDashboard.h / WebDashboard.cpp     # Core 1: Local SoftAP Web Interface
│   │   └── main.cpp                              # FreeRTOS Dual-Core Application
│   └── platformio.ini                            # PlatformIO Build Configuration
├── offline_interface/
│   ├── index.html                                # Standalone Browser Simulation & Field UI
│   ├── style.css                                 # Glassmorphism Industrial Dark Theme
│   └── app.js                                    # Canvas FFT Visualizer & Audio Synthesizer
└── README.md
```

---

##  Hardware Architecture & Circuit Design

The schematic has been verified and compiled with **KiCad 10**:

1. **Power Supply & Ruggedization:**
   * 12V–28V DC Industrial Input.
   * **SMAJ24A TVS Diode** (400W transient surge suppression) + 1.5A Resettable PTC Fuse.
   * **AO3401 P-MOSFET** for zero forward-voltage-drop reverse battery protection.
   * **MP1584 Buck Regulator** ($12\text{V}/24\text{V} \to 5.0\text{V}\ @\ 2\text{A}$) providing high instantaneous current for cellular transmission.
   * **AMS1117-3.3 LDO** generating clean 3.3V rail for the DSP core and analog sensors.
   * **$1000\mu\text{F}$ Low-ESR Electrolytic + $100\mu\text{F}$ Tantalum Capacitor** bank absorbing 2.0A GSM burst spikes.

2. **SCT-013-000 Non-Invasive Current Conditioning:**
   * 3.5mm input jack for split-core clamp.
   * **$33\ \Omega\ 1\%$ Precision Burden Resistor** converts 0–50mA secondary into 0–1.65V peak signal.
   * **1.65V Virtual Ground Bias** ($10\text{k}\Omega / 10\text{k}\Omega$ divider + $10\mu\text{F}$ filter).
   * **BAT54S Dual Schottky Clamping Diode** protects the ESP32 ADC pin (GPIO34) against over-voltage and negative spikes.
   * **RC Low-Pass Filter** ($1\text{k}\Omega + 10\text{nF}$) rejects VFD and switching noise.

3. **Vibration & Temperature Ports:**
   * MPU-9250 9-Axis MotionTracking IMU (3-Axis Accelerometer + 3-Axis Gyro + AK8963 Magnetometer) on rigid magnetic mount (Fast I2C, GPIO21/22).
   * DS18B20 OneWire temperature sensor (GPIO4) measuring bearing skin temperature.

4. **Offline Alarms & Cellular Telemetry:**
   * SIM800L / A7670C GSM Module on UART2 (GPIO16/17).
   * 90dB shop-floor piezo buzzer driven by NPN S8050 transistor (GPIO25).
   * Tri-color ISO 10816 Status LEDs (Green = Zone A/B, Yellow = Zone C, Red = Zone D).
   * 0.96" SSD1306 OLED display for offline technician readout right at the machine.

---

##  Edge DSP & Fault Detection Spectrum

The ESP32 runs a continuous **2048-point Fast Fourier Transform (FFT)** with Hanning windowing on Core 0:

| Mechanical Fault | FFT Frequency Signature | Phase Current Profile (SCT-013) | Corrective Action Dispatched |
| :--- | :--- | :--- | :--- |
| **Rotor Imbalance** | Dominant **1X RPM** fundamental peak ($24.0\text{ Hz}$ on 1440 RPM motor) | Normal steady current | Rebalance rotor / clean blower impeller |
| **Shaft Misalignment** | Elevated **2X & 3X RPM** harmonics ($48.0\text{ Hz}$ & $72.0\text{ Hz}$) | Slight current surge under load | Laser alignment of motor-pump coupling |
| **Bearing Degradation** | High-frequency ultrasonic noise floor elevated (**1.0 kHz – 2.5 kHz**, BPFI/BPFO) | Gradual amp rise due to mechanical friction | Lubricate or schedule bearing replacement |
| **Motor Jam / Overload** | Sudden multi-axis amplitude spike across all frequencies | **Immediate severe current spike (>25%)** | **Automated Emergency Voice Call & Line Trip** |

---

##  "Without Internet" Notification & Local Interface

Small MSME factories rarely have stable Wi-Fi. Yantra-Pulse solves this via a **three-tier offline communication stack**:

### Tier 1: Direct Cellular Automated Voice Call
When a motor enters **ISO Zone D (Critical Trip)** or suffers a rotor jam (>25% current surge), the pod dials the supervisor's phone directly (`ATD+91...;`) over standard 2G/4G voice telephony. It rings for 30 seconds to wake the supervisor even if their phone data is turned off.

### Tier 2: Multilingual Direct Cellular SMS
Dispatches plain SMS without any cloud API dependency:
* **Bengali (বাংলা):**  
  `[জরুরি সতর্কবার্তা | Yantra-Pulse] মোটর জরুরি সতর্কতা! ত্রুটি: বিয়ারিং চরম ক্ষতিগ্রস্ত। কম্পন: 5.60 mm/s (বিপজ্জনক মাত্রা)। অবিলম্বে মোটর বন্ধ করে পরিদর্শন করুন!`
* **Hindi (हिन्दी):**  
  `[चेतावनी | Yantra-Pulse] मोटर आपातकालीन चेतावनी! समस्या: बेयरिंग गंभीर रूप से खराब। कंपन: 5.60 mm/s। मशीन को तुरंत बंद करके बेयरिंग की जांच करें!`
* **English:**  
  `[CRITICAL TRIP | Yantra-Pulse] MOTOR EMERGENCY SHUTDOWN REQUIRED. Fault: Bearing Degradation. Vibration RMS: 5.60 mm/s. Current: 23.8A. Halt line immediately.`

### Tier 3: Local SoftAP Web Dashboard (`http://192.168.4.1`)
The ESP32 creates an independent local hotspot:
* **SSID:** `Yantra-Pulse-Pod-01`
* **Password:** `yantra1234`  
Any technician standing within 30m can connect using any smartphone without internet to view live FFT spectra, gauge dials, and update supervisor phone numbers.

---

##  How to Compile and Flash Firmware

1. Install [PlatformIO](https://platformio.org/) in VS Code or CLI.
2. Connect ESP32 via USB cable to programming header.
3. Build and upload:
   ```bash
   cd firmware
   pio run --target upload
   pio device monitor
   ```

---

##  How to Test the Offline Web Interface on PC / Mobile

Open [offline_interface/index.html](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/offline_interface/index.html) in your browser.  
You can simulate all fault conditions (Normal, Unbalance, Misalignment, Bearing Wear, Rotor Jamming), inspect the live FFT canvas, preview multilingual SMS messages, and test buzzer audio tones!
