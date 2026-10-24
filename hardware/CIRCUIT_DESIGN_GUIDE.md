# Yantra-Pulse — Hardware Circuit & Schematic Engineering Guide

**Product:** Retrofit Predictive Maintenance SensorPod for Industrial MSME Belts (Howrah, Liluah, Belur)  
**Target Hardware BOM Budget:** ₹2,200 – ₹2,800 INR  
**KiCad Project Files:** [YantraPulse_SensorPod.kicad_pro](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/YantraPulse_SensorPod.kicad_pro)  
**Exported Schematic PDF:** [YantraPulse_Schematic.pdf](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/exports/YantraPulse_Schematic.pdf)  
**Exported Schematic Vector SVG:** [YantraPulse_SensorPod.svg](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/exports/YantraPulse_SensorPod.svg)  
**Exported Board SVG:** [YantraPulse_PCB_Top.svg](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/exports/YantraPulse_PCB_Top.svg)

---

## 1. Circuit Architecture Overview

The Yantra-Pulse SensorPod is engineered for harsh industrial environments (foundries, heavy machining lathe clusters, pump houses) where machines generate severe electrical noise, voltage dips, and voltage transients, and where **factory broadband/Wi-Fi is either unreliable or non-existent**.

```
  Industrial 12V-24V DC In
            │
  ┌─────────▼────────────────────────────────────────┐
  │ TVS SMAJ24A + PTC Fuse 1.5A + P-FET AO3401 Prot  │
  └─────────┬────────────────────────────────────────┘
            │ +12V_CLEAN
  ┌─────────▼────────────────────────────────────────┐
  │ MP1584 Step-Down Buck Converter (5.0V @ 2.0A)     │
  └─────────┬────────────────────────────┬───────────┘
            │ +5V_MAIN                   │ +5V_MAIN
  ┌─────────▼──────────────┐   ┌─────────▼───────────┐
  │ AMS1117-3.3 Linear LDO │   │ GSM 1000µF Bulk Cap │
  └─────────┬──────────────┘   └─────────┬───────────┘
            │ +3.3V_SYS                  │ VBAT (4.0V-4.2V)
  ┌─────────▼────────────────────────────▼───────────┐
  │              ESP32-WROOM-32D MCU                 │
  │ Core 0: 2048-pt FFT (1X, 2X, 3X, Bearing Band)   │
  │ Core 1: GSM Multilingual SMS + Voice Call Dialer │
  └───┬─────────────┬──────────────┬─────────────┬───┘
      │ I2C         │ ADC1_CH6     │ UART2       │ GPIOs
  ┌───▼──────────┐  ┌───▼──────────┐ ┌─▼──────────┐ ┌▼────────────────┐
  │ MPU-9250 9AX │  │ SCT-013 CT   │ │ SIM800L /  │ │ 90dB Buzzer    │
  │ Motion IMU   │  │ Conditioning │ │ A7670C 4G  │ │ Tri-Color LEDs │
  │ Pod Head     │  │ Front-End    │ │ Modem      │ │ 0.96" OLED     │
  └──────────────┘  └──────────────┘ └────────────┘ └────────────────┘
```

---

## 2. Deep-Dive: Sub-Circuit Specifications & Calculations

### Block 1: Industrial Power Supply & Transient Protection
* **Input Range:** 12V to 24V DC (KF128 screw terminal). Designed for standard industrial 12V/24V PLC and machine control rails.
* **TVS Surge Suppression:** **SMAJ24A** transient voltage suppressor diode rated for 400W peak pulse power. Clamps high-voltage inductive switching spikes (breakdown begins around 26.7V, protecting the MP1584's 30V absolute maximum input).
* **Overcurrent Protection:** Resettable PPTC Fuse ($F_1$, 1.5A trip, 0.75A hold) in 1206 SMD package.
* **Reverse-Polarity Protection:** **AO3401A P-Channel MOSFET ($Q_1$)** installed on high-side. Because $V_{gs(\text{max})} = \pm 12\text{V}$, the gate is clamped by a **10V Zener Diode ($DZ_1$, BZT52C10)** and biased via a $100\text{ k}\Omega$ pull-down resistor ($R_1$). This eliminates diode forward drops while preventing gate oxide breakdown under 24V inputs.
* **Step-Down Buck Regulator:** **MP1584EN ($U_2$)** high-efficiency step-down converter:
  * Pin 7: $V_{\text{IN}}$, Pin 8: BST (Bootstrap with $100\text{ nF}$ ceramic $C_3$).
  * Feedback divider: $R_3 = 210\text{ k}\Omega\ 1\%$ and $R_4 = 40.2\text{ k}\Omega\ 1\%$ precisely sets $V_{\text{OUT}} = 5.0\text{V}$.
  * Power Inductor ($L_1$): **15 µH 3A** shielded power inductor.
  * Freewheeling Diode ($D_2$): **SS34** 3A 40V Schottky barrier diode.
  * Frequency resistor ($R_5$): $100\text{ k}\Omega$; Compensation ($C_5$): $150\text{ pF}$.
* **Clean 3.3V System LDO:** **AMS1117-3.3 ($U_3$)** SOT-223 regulator delivering up to 800mA for the ESP32 and sensitive analog circuitry, decoupled by $10\mu\text{F}$ and $100\text{nF}$ capacitors.

---

### Block 2: Non-Invasive Current Transformer (SCT-013) Analog Front-End
The SCT-013-000 sensor is clamped non-invasively around one AC phase line of the 20–50 HP induction motor.

1. **Burden Resistor ($R_B$) Calculation:**
   * The SCT-013-000 has a turns ratio of $100\text{A} : 50\text{mA}$ ($2000 : 1$).
   * For a peak motor current of $70\text{A}$ ($50\text{ HP}$ induction motor at full load):
     $$I_{\text{secondary\_peak}} = \frac{70\text{ A} \times \sqrt{2}}{2000} \approx 0.0495\text{ A}$$
   * ESP32 ADC dynamic range is $0\text{V}$ to $3.3\text{V}$, biased around $V_{\text{bias}} = 1.65\text{V}$. The maximum permissible AC peak swing is $1.65\text{V}$.
   * Burden resistor value:
     $$R_B = \frac{V_{\text{peak}}}{I_{\text{sec\_peak}}} = \frac{1.65\text{V}}{0.0495\text{A}} \approx 33.3\ \Omega \implies \mathbf{33\ \Omega,\ 1\%\ 1/4W\ Metal\ Film}$$
2. **Virtual Ground DC Offset Network:**
   * Two precision $10\text{ k}\Omega\ 1\%$ resistors in a voltage divider from $3.3\text{V}$ to $\text{GND}$ create a virtual ground reference at exactly $1.65\text{V}$.
   * A $10\mu\text{F}$ low-ESR ceramic capacitor decouples this midpoint to GND, sinking AC ripple to ground and maintaining rock-solid DC bias.
3. **ADC Over-Voltage Clamping Protection:**
   * In industrial environments, sudden motor stalls or short-circuits can induce massive current surges ($>500\text{A}$) causing the secondary to spike beyond $3.3\text{V}$ or swing negative below $0\text{V}$.
   * A **BAT54S** dual series Schottky diode is placed directly at the ADC input pin (anode to GND, cathode to 3.3V, midpoint to signal). It securely clamps transients between $-0.3\text{V}$ and $+3.6\text{V}$, protecting ESP32 GPIO34 from latch-up and destruction.
4. **Anti-Aliasing Filter:**
   * $R_f = 1\text{ k}\Omega$ and $C_f = 10\text{ nF}$ form a passive low-pass filter with cutoff frequency $f_c \approx 15.9\text{ kHz}$, eliminating VFD (Variable Frequency Drive) switching harmonics.

---

### Block 3: Vibration Sensor Interfacing (MPU-9250 9-Axis MotionTracking IMU)
* **Mounting Consideration:** The sensor pod housing features an M6 threaded stud or rare-earth neodymium magnetic base (25 kg pull-force) for rigid acoustic coupling directly onto the motor bearing end-bell casing.
* **Interface:** Fast-mode I2C ($400\text{ kHz}$) using GPIO21 (SDA) and GPIO22 (SCL).
* **Pull-Up Resistors:** $4.7\text{ k}\Omega$ metal film resistors pulled to $+3.3\text{V}$.
* **Sampling Bandwidth:** Up to 3200 Hz Output Data Rate (ODR) with high-pass filtering to isolate machine vibrations from low-frequency structural floor rumble.

---

### Block 4: Cellular Telephony & Offline Telemetry (SIM800L / A7670C)
* **The Problem:** 2G/4G GSM modems draw rapid $2.0\text{A}$ current bursts during RF transmission bursts (duration $\sim 577\mu\text{s}$). If the power rail dips below $3.4\text{V}$, the modem suffers brownout and reboots.
* **The Solution:** A dedicated **$1000\mu\text{F}\ 10\text{V}$ Low-ESR Electrolytic Capacitor** in parallel with a **$100\mu\text{F}$ Tantalum capacitor** placed directly at the GSM module power pins ($V_{\text{BAT}}$).
* **UART Communications:** Driven via ESP32 Hardware UART2 (TX2 = GPIO17, RX2 = GPIO16). Level shifter ensures stable $3.3\text{V} \leftrightarrow 2.8\text{V}$ signaling.
* **Antenna:** High-gain external omnidirectional magnetic-mount whip antenna (3 dBi) mounted on the exterior of the factory machine control panel.

---

### Block 5: Shop-Floor Audio & Visual Indicators
* **Piezo Buzzer (90dB+ @ 10cm):** Driven by an **NPN S8050 / 2N2222** transistor on GPIO25 with a $1\text{ k}\Omega$ base resistor. A **1N4148** freewheeling diode is connected in anti-parallel across the buzzer coil to suppress inductive kickback voltages.
* **ISO 10816 Tri-Color Status LEDs:**
  * **Green (GPIO12):** ISO Zone A/B Normal.
  * **Yellow (GPIO14):** ISO Zone C Warning (Bearing degradation or Misalignment).
  * **Red (GPIO27):** ISO Zone D Emergency Trip (Bearing seizure risk or Current overload >25%).

---

## 3. How to Open and Inspect in KiCad 10

1. Launch KiCad 10 on your system.
2. Select **File -> Open Project** and navigate to:  
   `c:\Users\goura\OneDrive\Desktop\projects\Yantra-Pulse\hardware\kicad\YantraPulse_SensorPod.kicad_pro`
3. Click on the Schematic Editor to open `YantraPulse_SensorPod.kicad_sch`.
4. Click on the PCB Editor to open `YantraPulse_SensorPod.kicad_pcb`.
5. Run ERC (Electrical Rules Check) or export updated drawings using:
   ```powershell
   & "C:\Program Files\KiCad\10.0\bin\kicad-cli.exe" sch export pdf "hardware/kicad/YantraPulse_SensorPod.kicad_sch" -o "hardware/kicad/exports/YantraPulse_Schematic.pdf"
   ```
