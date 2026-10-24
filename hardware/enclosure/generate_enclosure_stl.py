#!/usr/bin/env python3
"""
Professional Industrial Enclosure STL Generator for Yantra-Pulse Rev A
Uses trimesh and manifold3d boolean CSG to build watertight, 3D-printable STL models:
1. YantraPulse_Base.stl       (Lower chassis with PCB standoffs, magnetic base pocket, port cutouts)
2. YantraPulse_Lid.stl        (Top cover with OLED window, LED lightpipes, buzzer sound grill, flush screw counterbores)
3. YantraPulse_Assembly.stl   (Complete enclosure assembly ready for 3D printing & CAD visualization)
"""

import os
import math
import numpy as np
import trimesh

OUTPUT_DIR = os.path.dirname(os.path.abspath(__file__))
os.makedirs(OUTPUT_DIR, exist_ok=True)

# ---------------------------------------------------------------------------
# GEOMETRIC SPECIFICATIONS (mm)
# ---------------------------------------------------------------------------
PCB_W = 80.0
PCB_D = 56.0
PCB_THICK = 1.6

WALL = 2.5
FLOOR = 3.0
CLEARANCE = 1.0  # 1mm perimeter clearance around PCB

INNER_W = PCB_W + CLEARANCE * 2  # 82.0 mm
INNER_D = PCB_D + CLEARANCE * 2  # 58.0 mm
BASE_INNER_H = 12.0               # Lower cavity depth
LID_INNER_H = 16.0                # Upper cavity depth (clears 15mm 1000uF cap)

OUTER_W = INNER_W + WALL * 2     # 87.0 mm
OUTER_D = INNER_D + WALL * 2     # 63.0 mm
BASE_OUTER_H = BASE_INNER_H + FLOOR # 15.0 mm
LID_OUTER_H = LID_INNER_H + FLOOR   # 19.0 mm
CORNER_RADIUS = 4.0

# PCB Standoff Positions relative to PCB origin (0, 0)
PCB_HOLES = [
    (3.5, 3.5),
    (76.5, 3.5),
    (3.5, 52.5),
    (76.5, 52.5)
]

def pcb_to_enc(px, py):
    """Map PCB coordinate (0 to PCB_W, 0 to PCB_D) to centered enclosure coordinates."""
    enc_x = (px - PCB_W / 2.0)
    enc_y = (py - PCB_D / 2.0)
    return enc_x, enc_y

def create_rounded_box(w, d, h, r):
    """Creates a solid watertight rounded-corner box using boolean union."""
    b1 = trimesh.creation.box(extents=[w - 2*r, d, h])
    b2 = trimesh.creation.box(extents=[w, d - 2*r, h])
    res = b1.union(b2)
    for cx in [-(w/2.0 - r), (w/2.0 - r)]:
        for cy in [-(d/2.0 - r), (d/2.0 - r)]:
            c = trimesh.creation.cylinder(radius=r, height=h, sections=32)
            c.apply_translation([cx, cy, 0])
            res = res.union(c)
    return res

# ---------------------------------------------------------------------------
# 1. BUILD LOWER CHASSIS (BASE)
# ---------------------------------------------------------------------------
def build_base():
    print("Synthesizing YantraPulse_Base.stl...")
    
    # Outer solid box
    outer = create_rounded_box(OUTER_W, OUTER_D, BASE_OUTER_H, CORNER_RADIUS)
    outer.apply_translation([0, 0, BASE_OUTER_H / 2.0]) # Base sits on Z=0
    
    # Inner cavity cutout
    inner = create_rounded_box(INNER_W, INNER_D, BASE_INNER_H + 2.0, CORNER_RADIUS - 1.0)
    inner.apply_translation([0, 0, FLOOR + (BASE_INNER_H + 2.0) / 2.0])
    
    base_shell = outer.difference(inner)

    # 4x Internal PCB Standoff Bosses
    boss_r = 3.5
    boss_h = 4.0
    hole_r = 1.35  # M3 pilot hole (2.7mm dia for heat-set or direct thread)
    
    standoff_parts = []
    for ph_x, ph_y in PCB_HOLES:
        bx, by = pcb_to_enc(ph_x, ph_y)
        boss = trimesh.creation.cylinder(radius=boss_r, height=boss_h, sections=24)
        boss.apply_translation([bx, by, FLOOR + boss_h / 2.0])
        standoff_parts.append(boss)

    base = base_shell
    for s in standoff_parts:
        base = base.union(s)

    # 4x Corner Assembly Screw Bosses for lid fastening
    cb_x = OUTER_W / 2.0 - WALL - 4.0
    cb_y = OUTER_D / 2.0 - WALL - 4.0
    cb_positions = [
        (cb_x, cb_y),
        (-cb_x, cb_y),
        (-cb_x, -cb_y),
        (cb_x, -cb_y)
    ]
    cb_h = BASE_INNER_H
    corner_bosses = []
    for cx, cy in cb_positions:
        cb = trimesh.creation.cylinder(radius=4.2, height=cb_h, sections=24)
        cb.apply_translation([cx, cy, FLOOR + cb_h / 2.0])
        corner_bosses.append(cb)

    for cb in corner_bosses:
        base = base.union(cb)

    # Subtract Screw Holes from Standoffs and Corner Bosses
    cuts = []
    # Standoff holes
    for ph_x, ph_y in PCB_HOLES:
        bx, by = pcb_to_enc(ph_x, ph_y)
        hole = trimesh.creation.cylinder(radius=hole_r, height=boss_h + 4.0, sections=16)
        hole.apply_translation([bx, by, FLOOR + boss_h / 2.0 + 1.0])
        cuts.append(hole)

    # Corner boss holes (M3 pilot: 1.4mm radius x 10mm depth)
    for cx, cy in cb_positions:
        cb_hole = trimesh.creation.cylinder(radius=1.45, height=cb_h + 2.0, sections=16)
        cb_hole.apply_translation([cx, cy, FLOOR + cb_h / 2.0 + 1.0])
        cuts.append(cb_hole)

    # Bottom Face: 25.5mm diameter x 4.0mm deep Neodymium Magnet Mounting Pocket
    mag_pocket = trimesh.creation.cylinder(radius=12.75, height=4.2, sections=36)
    mag_pocket.apply_translation([0, 0, 2.0])
    cuts.append(mag_pocket)
    
    # Center Acoustic Transfer Stud Hole (M6 = 6.2mm diameter through)
    acoustic_hole = trimesh.creation.cylinder(radius=3.1, height=FLOOR + 2.0, sections=24)
    acoustic_hole.apply_translation([0, 0, FLOOR / 2.0])
    cuts.append(acoustic_hole)

    # Port Cutouts on Walls:
    # 1. DC 12-24V Screw Terminal Port (J1 at PosX=8, PosY=47)
    j1_x, j1_y = pcb_to_enc(8.0, 47.0)
    j1_cutout = trimesh.creation.box(extents=[WALL * 3, 13.0, 9.5])
    j1_cutout.apply_translation([-OUTER_W / 2.0, j1_y, FLOOR + 4.0 + 4.75])
    cuts.append(j1_cutout)
    
    # 2. SCT-013 3.5mm CT Audio Jack Port (J2 at PosX=8, PosY=6.5)
    j2_x, j2_y = pcb_to_enc(8.0, 6.5)
    j2_cutout = trimesh.creation.cylinder(radius=3.6, height=WALL * 3, sections=24)
    j2_cutout.apply_transform(trimesh.transformations.rotation_matrix(math.pi/2.0, [0, 1, 0]))
    j2_cutout.apply_translation([-OUTER_W / 2.0, j2_y, FLOOR + 4.0 + 3.0])
    cuts.append(j2_cutout)

    # 3. Cellular Antenna Bulkhead Port (Right wall X = +OUTER_W/2 at PosY=27)
    ant_x, ant_y = pcb_to_enc(75.5, 27.0)
    ant_cutout = trimesh.creation.cylinder(radius=3.5, height=WALL * 3, sections=24)
    ant_cutout.apply_transform(trimesh.transformations.rotation_matrix(math.pi/2.0, [0, 1, 0]))
    ant_cutout.apply_translation([OUTER_W / 2.0, ant_y, FLOOR + 4.0 + 6.0])
    cuts.append(ant_cutout)

    for c in cuts:
        base = base.difference(c)

    base_path = os.path.join(OUTPUT_DIR, "YantraPulse_Base.stl")
    base.export(base_path)
    print(f"-> Exported Base STL: {base_path} (Faces: {len(base.faces)}, Watertight: {base.is_watertight})")
    return base

# ---------------------------------------------------------------------------
# 2. BUILD UPPER TOP COVER (LID)
# ---------------------------------------------------------------------------
def build_lid():
    print("Synthesizing YantraPulse_Lid.stl...")
    
    # Outer solid box for lid
    outer_lid = create_rounded_box(OUTER_W, OUTER_D, LID_OUTER_H, CORNER_RADIUS)
    outer_lid.apply_translation([0, 0, LID_OUTER_H / 2.0])
    
    # Inner cavity cutout
    inner_lid = create_rounded_box(INNER_W, INNER_D, LID_INNER_H + 2.0, CORNER_RADIUS - 1.0)
    inner_lid.apply_translation([0, 0, (LID_INNER_H + 2.0) / 2.0 - 1.0])
    
    lid_shell = outer_lid.difference(inner_lid)

    # 4x M3 Counterbored Screw Holes (Matching Base Corner Bosses)
    cb_x = OUTER_W / 2.0 - WALL - 4.0
    cb_y = OUTER_D / 2.0 - WALL - 4.0
    cb_positions = [
        (cb_x, cb_y),
        (-cb_x, cb_y),
        (-cb_x, -cb_y),
        (cb_x, -cb_y)
    ]
    cuts = []
    for cx, cy in cb_positions:
        # Through hole (3.4mm diameter)
        thru = trimesh.creation.cylinder(radius=1.7, height=LID_OUTER_H * 2, sections=20)
        thru.apply_translation([cx, cy, LID_OUTER_H / 2.0])
        # Counterbore (6.6mm diameter x 3.5mm deep at top)
        cb_head = trimesh.creation.cylinder(radius=3.3, height=4.0, sections=24)
        cb_head.apply_translation([cx, cy, LID_OUTER_H - 1.8])
        cuts.append(thru)
        cuts.append(cb_head)

    # 1. 3x Status LED Lightpipe Holes (D3 Green, D4 Yellow, D5 Red at PosX=24, 28.5, 33; PosY=4)
    for lx_pcb in [24.0, 28.5, 33.0]:
        lx, ly = pcb_to_enc(lx_pcb, 4.0)
        hole = trimesh.creation.cylinder(radius=1.6, height=FLOOR * 3, sections=20)
        hole.apply_translation([lx, ly, LID_OUTER_H - FLOOR / 2.0])
        cuts.append(hole)

    # 2. Buzzer Sound Resonance Grill (BZ1 at PosX=39, PosY=7)
    bz_x, bz_y = pcb_to_enc(39.0, 7.0)
    # Center acoustic hole
    c_hole = trimesh.creation.cylinder(radius=1.8, height=FLOOR * 3, sections=20)
    c_hole.apply_translation([bz_x, bz_y, LID_OUTER_H - FLOOR / 2.0])
    cuts.append(c_hole)
    # 4 radial acoustic holes
    for ang in [0, math.pi/2, math.pi, 3*math.pi/2]:
        gx = bz_x + 3.8 * math.cos(ang)
        gy = bz_y + 3.8 * math.sin(ang)
        gh = trimesh.creation.cylinder(radius=1.1, height=FLOOR * 3, sections=16)
        gh.apply_translation([gx, gy, LID_OUTER_H - FLOOR / 2.0])
        cuts.append(gh)

    # 3. 0.96" I2C OLED Display Bezel Window (J4 at PosX=65, PosY=49)
    oled_x, oled_y = pcb_to_enc(60.0, 42.0)
    oled_window = trimesh.creation.box(extents=[30.0, 18.0, FLOOR * 3])
    oled_window.apply_translation([oled_x, oled_y, LID_OUTER_H - FLOOR / 2.0])
    # Recessed bezel lip
    oled_bezel = trimesh.creation.box(extents=[34.0, 22.0, 1.4])
    oled_bezel.apply_translation([oled_x, oled_y, LID_OUTER_H - 0.7])
    cuts.append(oled_window)
    cuts.append(oled_bezel)

    # 4. Industrial Brand Inset Pocket on Top Face
    brand_inset = trimesh.creation.box(extents=[46.0, 12.0, 0.8])
    brand_inset.apply_translation([0, -14.0, LID_OUTER_H - 0.4])
    cuts.append(brand_inset)

    lid = lid_shell
    for c in cuts:
        lid = lid.difference(c)

    lid_path = os.path.join(OUTPUT_DIR, "YantraPulse_Lid.stl")
    lid.export(lid_path)
    print(f"-> Exported Lid STL: {lid_path} (Faces: {len(lid.faces)}, Watertight: {lid.is_watertight})")
    return lid

# ---------------------------------------------------------------------------
# 3. BUILD COMPLETE ASSEMBLED ENCLOSURE
# ---------------------------------------------------------------------------
def build_assembly(base, lid):
    print("Synthesizing YantraPulse_Assembly.stl...")
    lid_assembled = lid.copy()
    # Invert lid so its open side mates with base top edge
    lid_assembled.apply_transform(trimesh.transformations.rotation_matrix(math.pi, [1, 0, 0]))
    lid_assembled.apply_translation([0, 0, BASE_OUTER_H + LID_OUTER_H])

    assembly = base.union(lid_assembled)
    assembly_path = os.path.join(OUTPUT_DIR, "YantraPulse_Assembly.stl")
    assembly.export(assembly_path)
    print(f"-> Exported Assembly STL: {assembly_path} (Faces: {len(assembly.faces)}, Watertight: {assembly.is_watertight})")
    return assembly

if __name__ == "__main__":
    print("=================================================================")
    print(" SYNTHESIZING PROFESSIONAL INDUSTRIAL ENCLOSURE STL MODELS       ")
    print(" System: Yantra-Pulse Industrial Predictive Maintenance SensorPod")
    print(" Engine: trimesh + manifold3d (Watertight Manifold CSG)          ")
    print("=================================================================")
    base_mesh = build_base()
    lid_mesh = build_lid()
    assembly_mesh = build_assembly(base_mesh, lid_mesh)
    print("=================================================================")
    print(" ALL 3D STL MODELS GENERATED SUCCESSFULLY!                       ")
    print("=================================================================")
