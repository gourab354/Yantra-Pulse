# Yantra-Pulse Rev A — Industrial KiCad PCB & Hardware

**Product:** Retrofit Predictive Maintenance SensorPod for Industrial MSME Belts (Howrah, Liluah, Belur)  
**PCB Dimensions:** 80.0 mm x 56.0 mm, 2-Layer, 1.6 mm FR-4  
**Design Metrics:** 54 footprints, 35 nets, 360 track segments, 66 vias, unbroken GND pours on F.Cu & B.Cu, ESP32 antenna keep-out  
**Target Hardware BOM Budget:** ₹2,200 – ₹2,800 INR (~$27 – $34 USD)  
**KiCad Project Files:** [yantra_pulse.kicad_pro](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/yantra_pulse.kicad_pro) | [yantra_pulse.kicad_pcb](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/yantra_pulse.kicad_pcb)  
**Interactive Web PCB Inspector:** [interactive_pcb_viewer.html](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/Pics/interactive_pcb_viewer.html)  

---

## 1. PCB Layout & Manufacturing Preview

#### Complete Board Layout Preview (F.Cu, B.Cu, Silkscreen & Drill Vias):
![Yantra-Pulse Layout Preview](Pics/yantra_pulse_layout_preview.png)

#### KiCad CAD Layer View (Red F.Cu Copper Zones with Thermal Relief Spokes & Green B.Cu Tracks):
![Front Copper CAD View](Pics/FRONT_COPPER.svg)

#### Back Copper Ground Shield (B.Cu - Solid Ground Pour & Switching Return):
![Back Copper Ground Layer](Pics/BACK_COPPER.svg)

---

## 2. 3D Printable Industrial Enclosure & CAD Renders

#### Standalone 3D CAD Product Model (Viewport Render):
<p align="center">
  <img src="Pics/yantra_pulse_cad_product_render.jpg" alt="Yantra-Pulse Standalone 3D CAD Product Model" width="550" />
</p>

#### Prototype SensorPod Enclosure Deployed on Industrial Motor:
![Yantra-Pulse Enclosure Motor Mount Deployment](Pics/yantra_pulse_prototype_enclosure.jpg)

#### 3D STL CAD Model Views:
| Assembled Isometric View ($87.0 \times 63.0 \times 33.0\text{ mm}$) | Exploded Assembly & Standoff Alignment |
| :---: | :---: |
| ![Yantra-Pulse Assembled Enclosure](Pics/enclosure_isometric_assembled.png) | ![Yantra-Pulse Exploded Enclosure](Pics/enclosure_exploded_view.png) |

| Base Chassis (PCB Standoffs, N52 Magnet Pocket) | Top Lid (OLED Display Window, 3x LEDs, Buzzer Grill) |
| :---: | :---: |
| ![Base Chassis CAD](Pics/enclosure_base_cad.png) | ![Top Lid CAD](Pics/enclosure_lid_cad.png) |

> 🌐 **Interactive 3D WebGL Inspector:** Open [`hardware/enclosure/enclosure_3d_viewer.html`](enclosure/enclosure_3d_viewer.html) in any browser to rotate, pan, toggle wireframe, and inspect models directly in 3D!

---

## 3. Production Files & Deliverables

| File | Location | Purpose |
| :--- | :--- | :--- |
| **Board Layout** | [`hardware/kicad/yantra_pulse.kicad_pcb`](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/yantra_pulse.kicad_pcb) | Production board: 54 footprints, 35 nets, 360 tracks, 66 vias, GND zones |
| **KiCad Project** | [`hardware/kicad/yantra_pulse.kicad_pro`](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/yantra_pulse.kicad_pro) | Project file: 0.2mm clearance, 0.25mm signal / 0.5mm power widths |
| **BOM File** | [`hardware/kicad/bom.csv`](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/bom.csv) | Full itemized bill of materials with footprints & designators |
| **Pick & Place CPL** | [`hardware/kicad/positions.csv`](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/kicad/positions.csv) | SMT centroid coordinates (X, Y, rotation, side) for automated assembly |
| **Layout Render** | [`hardware/Pics/yantra_pulse_layout_preview.png`](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/Pics/yantra_pulse_layout_preview.png) | High-resolution full board render preview |
| **Web Inspector** | [`hardware/Pics/interactive_pcb_viewer.html`](file:///c:/Users/goura/OneDrive/Desktop/projects/Yantra-Pulse/hardware/Pics/interactive_pcb_viewer.html) | Standalone interactive inspector (Zero KiCad installation required) |

---

## 3. Design Verification & Engineering Rules

- **Clearance Verification:** Verified with 0 same-layer clearance violations at 0.2 mm. Every net with 2+ pads is fully routed with 100% completion.
- **Ground Integrity:** Every GND via and through-hole pad sits securely in the connected solid B.Cu ground plane for low impedance return path.
- **MP1584 Buck Regulator Circuitry:**
  - Pin 7 is **VIN** and Pin 8 is **BST** (Bootstrap).
  - Feedback voltage divider: $R_3 = 210\text{ k}\Omega$ and $R_4 = 40.2\text{ k}\Omega$ sets output to rock-solid **5.0V**.
  - Inductor $L_1$: **15 µH 3A** power inductor (optimal datasheet recommendation for 5V output under load steps).
  - Bootstrap: $100\text{ nF}$ ceramic capacitor ($C_3$).
  - Compensation: $150\text{ pF}$ capacitor ($C_5$) with SS34 Schottky freewheeling diode ($D_2$).
- **Input Voltage Range & Surge Suppression:**
  - Rated for **12V–24V DC Industrial Input** (KF128 screw terminal).
  - **SMAJ24A TVS Diode ($D_1$):** Clamps high-voltage inductive switching spikes (breakdown begins at 26.7V).
  - **Resettable PTC Fuse ($F_1$):** 1.5A trip rating.
  - **AO3401A P-MOSFET ($Q_1$) Reverse-Polarity Protection:** Gate protected by a **10V Zener Diode ($DZ_1$, BZT52C10)** and a **$100\text{ k}\Omega$ gate resistor ($R_1$)** to keep $V_{gs}$ strictly within the $\pm 12\text{V}$ maximum rating.
- **Cellular Modem Power Buffer:**
  - Dual **$1000\mu\text{F}\ 10\text{V}$ Low-ESR Radial ($C_{13}$)** + **$100\mu\text{F}$ Tantalum ($C_{14}$)** capacitor bank placed adjacent to the modem port ($J_6$) to absorb 2.0A RF transmission burst pulses without brownout.

---

## 4. Complete ESP32-WROOM-32D Pinout Mapping (U1)

| Subsystem / Function | ESP32 GPIO | Module Physical Pin | Circuit Reference & Notes |
| :--- | :---: | :---: | :--- |
| **SCT-013 Current Sensor** | **GPIO34** | Pin 6 | ADC1_CH6 via $33\Omega$ burden & $1.65\text{V}$ virtual ground |
| **ISO Status LED (Green)** | **GPIO25** | Pin 10 | $330\Omega$ limiting resistor ($R_{13}$), ISO Zone A/B Normal |
| **ISO Status LED (Yellow)** | **GPIO26** | Pin 11 | $330\Omega$ limiting resistor ($R_{14}$), ISO Zone C Warning |
| **ISO Status LED (Red)** | **GPIO27** | Pin 12 | $330\Omega$ limiting resistor ($R_{15}$), ISO Zone D Critical Trip |
| **90dB Piezo Buzzer** | **GPIO14** | Pin 13 | Driven by MMBT2222A NPN ($Q_2$) with $1\text{ k}\Omega$ base resistor ($R_{16}$) |
| **Modem PWRKEY** | **GPIO4** | Pin 26 | SIM800L / A7670C hardware power-on toggle |
| **Modem UART RX2** | **GPIO16** | Pin 27 | Hardware UART2 Receive from cellular modem |
| **Modem UART TX2** | **GPIO17** | Pin 28 | Hardware UART2 Transmit to cellular modem |
| **I2C Bus SDA** | **GPIO21** | Pin 33 | $4.7\text{ k}\Omega$ pull-up ($R_7$), MPU-9250 IMU & OLED Display |
| **I2C Bus SCL** | **GPIO22** | Pin 36 | $4.7\text{ k}\Omega$ pull-up ($R_8$), MPU-9250 IMU & OLED Display |
| **Programming UART RXD0** | **RXD0** | Pin 34 | FTDI / CP2102 programming & telemetry debug |
| **Programming UART TXD0** | **TXD0** | Pin 35 | FTDI / CP2102 programming & telemetry debug |
| **Boot Mode Select** | **GPIO0** | Pin 25 | Pull-up & flashing mode strap |
| **Hardware Reset** | **EN / CHIP_PU** | Pin 3 | Pull-up $10\text{ k}\Omega$ ($R_6$) with $100\text{ nF}$ filter cap ($C_{10}$) |

---

## 5. Manufacturing Specifications (JLCPCB / PCBWay Ready)

| Parameter | Specification |
| :--- | :--- |
| **Board Dimensions** | **80.00 mm x 56.00 mm** |
| **Layers** | **2 Layers (Top F.Cu, Bottom B.Cu)** |
| **Minimum Track / Clearance** | **0.25 mm / 0.20 mm** (Power tracks: 0.50 mm) |
| **Via Dimensions** | **0.80 mm diameter / 0.40 mm drill** |
| **Copper Weight** | **1.0 oz / 2.0 oz FR-4** |
| **Mounting Holes** | **4x M3 Plated Holes** at coordinates (4,4), (76,4), (4,52), (76,52) |
| **Antenna Protection** | **Dedicated keep-out zone** under ESP32 inverted-F PCB antenna |
