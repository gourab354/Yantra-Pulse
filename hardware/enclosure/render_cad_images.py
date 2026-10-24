import os
import trimesh
import numpy as np
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d.art3d import Poly3DCollection
from matplotlib.colors import to_rgb

def shade_faces(mesh, base_color=(0.14, 0.55, 0.85), light_dir1=(0.6, 0.7, 1.0), light_dir2=(-0.7, -0.5, 0.6)):
    l1 = np.array(light_dir1) / np.linalg.norm(light_dir1)
    l2 = np.array(light_dir2) / np.linalg.norm(light_dir2)
    normals = mesh.face_normals
    diff1 = np.maximum(0, np.dot(normals, l1))
    diff2 = np.maximum(0, np.dot(normals, l2))
    ambient = 0.32
    shading = ambient + 0.55 * diff1 + 0.22 * diff2
    shading = np.clip(shading, 0.15, 1.0)
    
    rgb = np.array(base_color)
    face_colors = np.outer(shading, rgb)
    return face_colors

def set_axes_equal(ax, vertices):
    x, y, z = vertices[:, 0], vertices[:, 1], vertices[:, 2]
    max_range = np.array([x.max()-x.min(), y.max()-y.min(), z.max()-z.min()]).max() / 2.0
    mid_x = (x.max()+x.min()) * 0.5
    mid_y = (y.max()+y.min()) * 0.5
    mid_z = (z.max()+z.min()) * 0.5
    ax.set_xlim(mid_x - max_range, mid_x + max_range)
    ax.set_ylim(mid_y - max_range, mid_y + max_range)
    ax.set_zlim(mid_z - max_range, mid_z + max_range)

def render_assembled():
    base = trimesh.load('hardware/enclosure/YantraPulse_Base.stl')
    lid = trimesh.load('hardware/enclosure/YantraPulse_Lid.stl')
    
    # Position lid on top of base
    lid.apply_translation([0, 0, 15.0])
    
    fig = plt.figure(figsize=(10, 8), dpi=200)
    ax = fig.add_subplot(111, projection='3d')
    fig.patch.set_facecolor('#070b14')
    ax.set_facecolor('#070b14')
    
    base_colors = shade_faces(base, base_color=(0.12, 0.45, 0.75))
    lid_colors = shade_faces(lid, base_color=(0.18, 0.65, 0.95))
    
    poly_base = Poly3DCollection(base.vertices[base.faces], facecolors=base_colors, edgecolors='#0e2540', linewidths=0.2, alpha=0.98)
    poly_lid = Poly3DCollection(lid.vertices[lid.faces], facecolors=lid_colors, edgecolors='#1e4265', linewidths=0.25, alpha=0.98)
    
    ax.add_collection3d(poly_base)
    ax.add_collection3d(poly_lid)
    
    all_verts = np.vstack([base.vertices, lid.vertices])
    set_axes_equal(ax, all_verts)
    
    ax.view_init(elev=30, azim=-55)
    ax.set_axis_off()
    
    plt.title('Yantra-Pulse Enclosure — Assembled Isometric CAD View\nDimensions: 87.0 x 63.0 x 33.0 mm | Material: PETG/ABS',
              color='#e2e8f0', fontsize=12, fontweight='bold', pad=10, family='sans-serif')
    
    out_path = 'hardware/enclosure/enclosure_isometric_assembled.png'
    plt.tight_layout()
    plt.savefig(out_path, facecolor='#070b14', edgecolor='none', bbox_inches='tight')
    plt.close()
    print(f"Saved: {out_path}")

def render_exploded():
    base = trimesh.load('hardware/enclosure/YantraPulse_Base.stl')
    lid = trimesh.load('hardware/enclosure/YantraPulse_Lid.stl')
    
    # Elevate lid for exploded view
    lid.apply_translation([0, 0, 38.0])
    
    fig = plt.figure(figsize=(10, 9), dpi=200)
    ax = fig.add_subplot(111, projection='3d')
    fig.patch.set_facecolor('#070b14')
    ax.set_facecolor('#070b14')
    
    base_colors = shade_faces(base, base_color=(0.12, 0.45, 0.75))
    lid_colors = shade_faces(lid, base_color=(0.20, 0.70, 0.95))
    
    poly_base = Poly3DCollection(base.vertices[base.faces], facecolors=base_colors, edgecolors='#0e2540', linewidths=0.2, alpha=0.98)
    poly_lid = Poly3DCollection(lid.vertices[lid.faces], facecolors=lid_colors, edgecolors='#1e4265', linewidths=0.25, alpha=0.98)
    
    ax.add_collection3d(poly_base)
    ax.add_collection3d(poly_lid)
    
    # Draw dashed alignment guidelines between the four corners
    corners = [
        (3.5, 3.5),
        (83.5, 3.5),
        (3.5, 59.5),
        (83.5, 59.5)
    ]
    for cx, cy in corners:
        ax.plot([cx, cx], [cy, cy], [15.0, 38.0], color='#38bdf8', linestyle='--', linewidth=1.2, alpha=0.7)
    
    all_verts = np.vstack([base.vertices, lid.vertices])
    set_axes_equal(ax, all_verts)
    
    ax.view_init(elev=28, azim=-60)
    ax.set_axis_off()
    
    plt.title('Yantra-Pulse Enclosure — Exploded Assembly CAD View\nInternal PCB Standoffs, Port Cutouts & Counterbored Fasteners',
              color='#e2e8f0', fontsize=12, fontweight='bold', pad=10, family='sans-serif')
    
    out_path = 'hardware/enclosure/enclosure_exploded_view.png'
    plt.tight_layout()
    plt.savefig(out_path, facecolor='#070b14', edgecolor='none', bbox_inches='tight')
    plt.close()
    print(f"Saved: {out_path}")

def render_base():
    base = trimesh.load('hardware/enclosure/YantraPulse_Base.stl')
    fig = plt.figure(figsize=(9, 7), dpi=200)
    ax = fig.add_subplot(111, projection='3d')
    fig.patch.set_facecolor('#070b14')
    ax.set_facecolor('#070b14')
    
    base_colors = shade_faces(base, base_color=(0.14, 0.52, 0.82))
    poly = Poly3DCollection(base.vertices[base.faces], facecolors=base_colors, edgecolors='#0e2540', linewidths=0.25, alpha=0.98)
    ax.add_collection3d(poly)
    
    set_axes_equal(ax, base.vertices)
    ax.view_init(elev=42, azim=-55)
    ax.set_axis_off()
    
    plt.title('Base Chassis (Bottom Shell)\n4x M3 PCB Standoffs (4mm h) | Magnet Pocket (25.5mm dia) | Acoustic Stud (6.2mm)',
              color='#e2e8f0', fontsize=11, fontweight='bold', pad=10, family='sans-serif')
    
    out_path = 'hardware/enclosure/enclosure_base_cad.png'
    plt.tight_layout()
    plt.savefig(out_path, facecolor='#070b14', edgecolor='none', bbox_inches='tight')
    plt.close()
    print(f"Saved: {out_path}")

def render_lid():
    lid = trimesh.load('hardware/enclosure/YantraPulse_Lid.stl')
    fig = plt.figure(figsize=(9, 7), dpi=200)
    ax = fig.add_subplot(111, projection='3d')
    fig.patch.set_facecolor('#070b14')
    ax.set_facecolor('#070b14')
    
    lid_colors = shade_faces(lid, base_color=(0.20, 0.68, 0.95))
    poly = Poly3DCollection(lid.vertices[lid.faces], facecolors=lid_colors, edgecolors='#1e4265', linewidths=0.25, alpha=0.98)
    ax.add_collection3d(poly)
    
    set_axes_equal(ax, lid.vertices)
    ax.view_init(elev=35, azim=-50)
    ax.set_axis_off()
    
    plt.title('Top Lid (Upper Shell)\nOLED Bezel (30x18mm) | 3x LED Lightpipes | Buzzer Sound Grill | 4x Counterbored M3 Holes',
              color='#e2e8f0', fontsize=11, fontweight='bold', pad=10, family='sans-serif')
    
    out_path = 'hardware/enclosure/enclosure_lid_cad.png'
    plt.tight_layout()
    plt.savefig(out_path, facecolor='#070b14', edgecolor='none', bbox_inches='tight')
    plt.close()
    print(f"Saved: {out_path}")

if __name__ == '__main__':
    render_assembled()
    render_exploded()
    render_base()
    render_lid()
    print("All CAD renders generated successfully!")
