# Yantra-Pulse — Hardware Bill of Materials (BOM) & Cost Breakdown

**Target Hardware BOM Range (from Executive Proposal):** ₹2,200 – ₹2,800 INR  
**Actual Engineered BOM Total:** **₹2,430 INR**  
**Exported KiCad BOM CSV:** [YantraPulse_BOM.csv](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/exports/YantraPulse_BOM.csv)

---

## 1. Itemized Component Cost Table (100-Unit Batch Production)

| Item # | Component Category | Component Details / Part # | Qty | Unit Price (INR) | Subtotal (INR) | Primary Supplier / Source |
| :---: | :--- | :--- | :---: | :---: | :---: | :--- |
| **1** | **Main Compute** | ESP32-WROOM-32D (Dual 240MHz, 4MB Flash) | 1 | ₹280.00 | ₹280.00 | Espressif / LCSC / Mouser |
| **2** | **Current Sensing** | SCT-013-000 Non-Invasive 100A:50mA Split-Core CT | 1 | ₹380.00 | ₹380.00 | YHDC / Robu / Indiamart |
| **3** | **Vibration Sensing** | MPU-9250 9-Axis MotionTracking IMU (Accel+Gyro+Mag) | 1 | ₹220.00 | ₹220.00 | TDK InvenSense |
| **4** | **Cellular Modem** | SIM800L / A7670C Cellular Modem + IPEX Whip Antenna | 1 | ₹650.00 | ₹650.00 | SIMCom / Quectel / Robu |
| **5** | **Temperature** | DS18B20 Waterproof Stainless Probe (1m cable) | 1 | ₹95.00 | ₹95.00 | Maxim Integrated / Robu |
| **6** | **Power Supply** | MP1584EN Step-Down DC-DC Buck (12V/24V to 5V @ 2A) | 1 | ₹75.00 | ₹75.00 | Monolithic Power Systems |
| **7** | **Circuit Protection** | TVS SMAJ24A + PTC Fuse 1.5A + AO3401 P-MOSFET | 1 set | ₹45.00 | ₹45.00 | Littelfuse / Vishay / LCSC |
| **8** | **CT Front-End** | 33Ω 1% Burden + BAT54S Diode Clamp + 10k/10uF Bias | 1 set | ₹35.00 | ₹35.00 | Yageo / Nexperia / LCSC |
| **9** | **Cellular Bulk Cap** | 1000µF 10V Low-ESR Electrolytic + 100µF Tantalum | 1 set | ₹30.00 | ₹30.00 | Panasonic / KEMET |
| **10** | **Local Display** | 0.96 inch I2C OLED Display (SSD1306, 128x64) | 1 | ₹165.00 | ₹165.00 | Soloman Systech / Robu |
| **11** | **Audio & Visual** | 90dB Piezo Buzzer + NPN S8050 Driver + 3x Status LEDs | 1 set | ₹35.00 | ₹35.00 | Murata / Kingbright |
| **12** | **Connectors & Passives** | Screw Terminals (KF128), 3.5mm Jack, Pull-ups, Headers | 1 set | ₹40.00 | ₹40.00 | Phoenix Contact / Generic |
| **13** | **Printed Circuit Board** | 2-Layer FR4 PCB (75 x 55 mm, 1.6mm thickness, HASL) | 1 | ₹80.00 | ₹80.00 | JLCPCB / PCBWay / LionCircuits |
| **14** | **Enclosure & Mount** | IP65 ABS Enclosure + 25kg Neodymium Magnetic Base | 1 | ₹300.00 | ₹300.00 | Local Die-Casting / Indiamart |
| **TOTAL** | **Hardware Bill of Materials (BOM Cost per Pod)** | | | | **₹2,430.00** | **Within ₹2,200 – ₹2,800 Target** |

---

## 2. Business Unit Economics & Margins

Based on the multi-stream monetization strategy outlined in Section 5 of the startup proposal:

* **Customer Setup & Onboarding Fee:** ₹1,499 per unit (Covers magnetic mounting, CT clamping, baseline FFT motor fingerprinting).
* **Hardware Recovery:** Gross profit generated on unit deployment + ₹499 – ₹799/month recurring SaaS monitoring fee.
* **Payback Period for MSME Owner:**
  * Average daily loss during machine breakdown in Howrah foundries: ₹20,000 – ₹75,000.
  * Payback period is **less than 2 hours** of avoided unplanned downtime on the very first detected bearing degradation incident.
