import csv
import json
import math
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from matplotlib.patches import Circle, Polygon

with open("scenario.json") as f:
    scen = json.load(f)

rows = []
with open("telemetry.csv") as f:
    reader = csv.DictReader(f)
    for r in reader:
        rows.append({
            "t": float(r["time_s"]),
            "lat": float(r["true_lat"]),
            "lon": float(r["true_lon"]),
            "heading": float(r["heading_deg"]),
            "dist": float(r["distance_m"]),
            "speed": float(r["speed_mps"])
        })

lat0, lon0 = rows[0]["lat"], rows[0]["lon"]
m_per_deg_lat = 111320.0
m_per_deg_lon = 111320.0 * math.cos(math.radians(lat0))

def to_xy(lat, lon):
    return (lon - lon0) * m_per_deg_lon, (lat - lat0) * m_per_deg_lat

xs, ys = zip(*[to_xy(r["lat"], r["lon"]) for r in rows])
gx, gy = to_xy(scen["goal"]["lat"], scen["goal"]["lon"])

fig, ax = plt.subplots(figsize=(9, 9))
fig.patch.set_facecolor("#0b192c")
ax.set_facecolor("#0f2942")

# Engelleri ve güvenlik sınırlarını çiz
for i, obs in enumerate(scen["obstacles"]):
    ox, oy = to_xy(obs["lat"], obs["lon"])
    r = obs["radius_m"]
    ax.add_patch(Circle((ox, oy), r + 15, color="#ff4d4d", alpha=0.12, linestyle="--"))
    ax.add_patch(Circle((ox, oy), r, color="#e63946", alpha=0.85,
                        label="Engel / Şamandıra" if i == 0 else ""))

# Başlangıç ve Hedef noktaları
ax.scatter([0], [0], color="#2ec4b6", s=100, zorder=5, label="Başlangıç")
ax.scatter([gx], [gy], color="#ffbe0b", marker="*", s=260, zorder=6, label="Hedef (Waypoint)")

# Hareketli iz ve sonar halkası
trail_line, = ax.plot([], [], color="#4cc9f0", linewidth=2.2, label="İDA Rotası")
sonar_circle = Circle((0, 0), 22, fill=False, edgecolor="#4cc9f0", linestyle=":", alpha=0.5)
ax.add_patch(sonar_circle)

# Çok katmanlı gemi silueti: ana gövde, güverte/köprü üstü ve pruva feneri
hull_poly = Polygon([[0, 0]], closed=True, facecolor="#f8f9fa", edgecolor="#00b4d8", linewidth=1.4, zorder=7)
cabin_poly = Polygon([[0, 0]], closed=True, facecolor="#1d3557", edgecolor="#90e0ef", linewidth=1.0, zorder=8)
bow_light, = ax.plot([], [], marker="o", markersize=4, color="#ffbe0b", zorder=9)

ax.add_patch(hull_poly)
ax.add_patch(cabin_poly)

hud_text = ax.text(0.02, 0.97, "", transform=ax.transAxes, color="white",
                   fontsize=10, verticalalignment="top", family="monospace",
                   bbox=dict(boxstyle="round", facecolor="#08121e", alpha=0.8))

ax.set_xlim(-65, 65)
ax.set_ylim(-15, 165)
ax.set_aspect("equal")
ax.grid(True, color="#1d3f5e", linestyle="-", linewidth=0.6)
ax.tick_params(colors="white")
ax.set_xlabel("Doğu - Batı (Metre)", color="white")
ax.set_ylabel("Kuzey - Güney (Metre)", color="white")
ax.set_title("KTÜ İDA Otonom Navigasyon Simülasyonu (Canlı)", color="white", fontsize=13, pad=12)
ax.legend(loc="lower right", facecolor="#08121e", labelcolor="white")

def transform_pts(pts, x, y, heading_deg):
    rad = math.radians(90 - heading_deg)
    c, s = math.cos(rad), math.sin(rad)
    return [(x + px * c - py * s, y + px * s + py * c) for px, py in pts]

def get_ship_parts(x, y, heading_deg):
    # Tekne boyu ~9m, eni ~3.6m (sivri burun, kavisli borda, düz kıç)
    hull_local = [
        (4.8,  0.0),   # Sivri pruva (burun)
        (2.4,  1.4),   # Sağ baş omuzluk
        (-1.5, 1.8),   # Sağ borda (geniş gövde)
        (-4.2, 1.3),   # Sağ kıç omuzluk
        (-4.5, 0.0),   # Kıç orta (dümen)
        (-4.2, -1.3),  # Sol kıç omuzluk
        (-1.5, -1.8),  # Sol borda
        (2.4, -1.4),   # Sol baş omuzluk
    ]
    # Orta-arka kısımda kaptan köşkü / sensör kulesi
    cabin_local = [
        (1.0,  0.0),
        (-0.4, 0.85),
        (-2.4, 0.85),
        (-2.4, -0.85),
        (-0.4, -0.85),
    ]
    hull_pts = transform_pts(hull_local, x, y, heading_deg)
    cabin_pts = transform_pts(cabin_local, x, y, heading_deg)
    bow_pt = hull_pts[0]
    return hull_pts, cabin_pts, bow_pt

def update(frame):
    r = rows[frame]
    x, y = xs[frame], ys[frame]
    trail_line.set_data(xs[:frame + 1], ys[:frame + 1])

    hull_pts, cabin_pts, bow_pt = get_ship_parts(x, y, r["heading"])
    hull_poly.set_xy(hull_pts)
    cabin_poly.set_xy(cabin_pts)
    bow_light.set_data([bow_pt[0]], [bow_pt[1]])
    sonar_circle.center = (x, y)

    status = "ENGELDEN KACINIYOR!" if r["dist"] < 22.0 else "HEDEFE ILERLIYOR"
    hud_text.set_text(
        f"Süre   : {r['t']:4.1f} s\n"
        f"Hız    : {r['speed']:4.1f} m/s\n"
        f"Yön    : {r['heading']:5.1f}°\n"
        f"Sonar  : {r['dist']:5.1f} m\n"
        f"Durum  : {status}"
    )
    return trail_line, hull_poly, cabin_poly, bow_light, sonar_circle, hud_text

ani = FuncAnimation(fig, update, frames=len(rows), interval=60, blit=True, repeat=True)
plt.tight_layout()
plt.show()