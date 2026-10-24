# Yantra-Pulse — Industrial Protective Enclosure (Rev A)

**Product:** Heavy-Duty Industrial Protective Enclosure for Yantra-Pulse SensorPod  
**Target Environment:** Harsh MSME Factory Floors (Howrah Foundries, Liluah Machining Clusters, Belur Rolling Mills)  
**Mounting:** Magnetic Base Coupling (25 kg pull-force) / M6 Central Acoustic Stud  
**Interactive 3D WebGL Viewer:** [enclosure_3d_viewer.html](enclosure_3d_viewer.html)  

---

## 📸 Visual Gallery & 3D CAD Renders

#### Standalone 3D CAD Product Model (Fusion 360 / SolidWorks Viewport Style):
<p align="center">
  <img src="yantra_pulse_cad_product_render.jpg" alt="Yantra-Pulse Standalone 3D CAD Product Model" width="550" />
</p>

#### Real-World Deployment Preview (Rugged IP65 Enclosure on Induction Motor):
![Yantra-Pulse Enclosure Motor Mount Deployment](yantra_pulse_prototype_enclosure.jpg)

#### 3D STL CAD Model Views:
| Assembled Isometric View ($87.0 \times 63.0 \times 33.0\text{ mm}$) | Exploded Assembly & Standoff Alignment |
| :---: | :---: |
| ![Yantra-Pulse Assembled Enclosure](enclosure_isometric_assembled.png) | ![Yantra-Pulse Exploded Enclosure](enclosure_exploded_view.png) |

| Base Chassis (PCB Standoffs, N52 Magnet Pocket) | Top Lid (OLED Display Window, 3x LEDs, Buzzer Grill) |
| :---: | :---: |
| ![Base Chassis CAD](enclosure_base_cad.png) | ![Top Lid CAD](enclosure_lid_cad.png) |

---

## 1. 3D STL CAD Model Files

| File | Purpose | Key Specifications |
| :--- | :--- | :--- |
| [`YantraPulse_Base.stl`](YantraPulse_Base.stl) | Lower Chassis Base | 4x M3 PCB standoffs, 25.5mm magnetic base pocket, M6 center stud, DC & CT jack cutouts |
| [`YantraPulse_Lid.stl`](YantraPulse_Lid.stl) | Upper Top Enclosure Lid | 0.96" OLED bezel, 3x LED lightpipe tunnels, 5-hole acoustic buzzer grill, M3 counterbores |
| [`YantraPulse_Assembly.stl`](YantraPulse_Assembly.stl) | Mated Full Assembly | Complete watertight CAD solid ready for slicer preview and mechanical clearance check |
| [`generate_enclosure_stl.py`](generate_enclosure_stl.py) | Python CAD Generator | Parametric CSG mesh script powered by `trimesh` & `manifold3d` |
| [`enclosure_3d_viewer.html`](enclosure_3d_viewer.html) | Standalone WebGL Viewer | Interactive Three.js 3D viewer (rotate, orbit, zoom in browser with zero CAD installation) |

---

## 2. Mechanical Dimensions & Tolerances

```
     ┌─────────────────────── 87.0 mm ──────────────────────┐
     │                                                      │
 ┌───┴──────────────────────────────────────────────────────┴───┐ ▲
 │  [DC Terminal]       [Status LEDs]   [Buzzer Grill] [OLED]   │ │
 │       │                    │               │          │      │ │
 │  ┌────▼────┐          ┌────▼────┐     ┌────▼────┐ ┌───▼───┐  │ │ 63.0 mm
 │  │ 12V-24V │          │ G Y R   │     │ ( * * ) │ │ 0.96" │  │ │
 │  └─────────┘          └─────────┘     └─────────┘ └───────┘  │ │
 │                                                              │ │
 │  [SCT-013 Jack]                   [ESP32 Internal Area]      │ │
 │  (3.5mm Port)                         (Antenna Slot)         │ │
 └───┬──────────────────────────────────────────────────────┬───┘ ▼
     │◄───────── 82.0 mm (Inner Cavity Width) ─────────────►│
```

* **Outer Dimensions:** $87.0\text{ mm (Length)} \times 63.0\text{ mm (Width)} \times 33.0\text{ mm (Total Height)}$
* **Internal PCB Cavity:** $82.0\text{ mm} \times 58.0\text{ mm} \times 28.0\text{ mm}$ (Provides $1.0\text{ mm}$ perimeter expansion gap around the $80.0\text{ mm} \times 56.0\text{ mm}$ PCB).
* **Wall Thickness:** $2.5\text{ mm}$ heavy-duty perimeter walls.
* **Floor & Ceiling Thickness:** $3.0\text{ mm}$ reinforced impact-resistant planes.
* **Corner Radius:** $4.0\text{ mm}$ ergonomic beveled outer corners.

---

## 3. Industrial Motor Acoustic Coupling

To ensure accurate **ISO 10816** mechanical vibration transfer from the motor casing to the onboard MPU-9250 9-Axis IMU without dampening high-frequency bearing noise:
1. **Neodymium Magnetic Base Pocket:**
   * Bottom face features a precision recessed cup ($25.5\text{ mm diameter} \times 4.2\text{ mm depth}$) engineered to fit standard $25\text{ mm} \times 4\text{ mm}$ N52 disc magnets (25 kg pull-force).
   * Holds rigidly onto cast iron motor end-bells even under heavy 50 HP machine vibration.
2. **Central M6 Acoustic Transfer Stud Hole:**
   * A $6.2\text{ mm}$ through-hole allows mounting via an M6 threaded brass stud directly tapped into the motor bearing housing for critical high-speed turbine/blower installations.

---

## 4. Port Cutouts & Optical Alignment

1. **DC Power Port (Left Wall):**
   * $13.0\text{ mm wide} \times 9.5\text{ mm high}$ beveled rectangular cutout accommodating 2-pin KF128-5.08 screw terminals and up to 14 AWG industrial power cables.
2. **SCT-013 Current Sensor Jack (Left Wall):**
   * $7.2\text{ mm diameter}$ circular port allowing standard 3.5 mm molded stereo jacks to plug in flush without interference.
3. **Cellular Antenna Port (Right Wall):**
   * $7.0\text{ mm diameter}$ circular port sized for SMA female chassis bulkheads or IPEX-to-SMA pigtail fittings.
4. **Tri-Color ISO 10816 Status LEDs (Top Lid):**
   * 3x $3.2\text{ mm}$ vertical lightpipe ports positioned directly over Green ($D_3$), Yellow ($D_4$), and Red ($D_5$) LEDs.
5. **Acoustic Buzzer Sound Ports (Top Lid):**
   * 5-hole radial acoustic resonance grill centered directly over the $90\text{dB}$ piezo buzzer ($BZ_1$) to maximize alarm volume on noisy factory floors.
6. **OLED Readout Window (Top Lid):**
   * $30.0\text{ mm} \times 18.0\text{ mm}$ aperture with a recessed $34.0\text{ mm} \times 22.0\text{ mm} \times 1.4\text{ mm}$ bezel for mounting a transparent acrylic protective lens over the $0.96"$ SSD1306 display.

---

## 5. 3D Printing & Manufacturing Guidelines

| Slicer Parameter | Recommended Setting | Rationale |
| :--- | :--- | :--- |
| **Recommended Material** | **PETG / ABS / PA-CF (Carbon-Fiber Nylon)** | Motor end-bells can reach 60°C–80°C. Standard PLA will deform; PETG (Tg ~80°C) or ABS (Tg ~105°C) is required. |
| **Layer Height** | **0.20 mm** (0.16 mm for finer lid details) | Balances print speed with tight dimensional accuracy for standoffs. |
| **Perimeters / Walls** | **4 Walls** ($1.6\text{ mm}$ solid perimeter) | Ensures screw bosses do not delaminate when tightening M3 fasteners. |
| **Infill Density & Pattern** | **30% – 40% Gyroid or Grid** | Provides isotropic structural stiffness against mechanical drops and shock. |
| **Supports** | **Build plate only (Tree / Organic)** | Only required under the side wall port cutouts; standoffs and inner cavity print cleanly support-free. |

---

## 6. Fastening & Assembly Hardware Bill of Materials

* **PCB Mounting:** 4x M3 x 6mm button head screws (threaded into the $2.7\text{ mm}$ standoff pilot holes, or with M3 x 4mm brass heat-set threaded inserts).
* **Enclosure Closure:** 4x M3 x 20mm socket head cap screws (Allen key), fitting flush inside the top lid counterbores and threading securely into the base corner bosses.
* **Magnetic Base:** 1x $25\text{ mm} \times 4\text{ mm}$ N52 Neodymium pot magnet with M4 counterbore screw.
