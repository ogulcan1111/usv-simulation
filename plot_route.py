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

# Hareketli iz, sonar halkası ve tekne gövdesi
trail_line, = ax.plot([], [], color="#4cc9f0", linewidth=2.2, label="İDA Rotası")
sonar_circle = Circle((0, 0), 25, fill=False, edgecolor="#4cc9f0", linestyle=":", alpha=0.5)
ax.add_patch(sonar_circle)

boat_poly = Polygon([[0, 0], [0, 0], [0, 0]], closed=True, color="#ffffff", zorder=7)
ax.add_patch(boat_poly)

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

def get_boat_vertices(x, y, heading_deg):
    # Tekne burnu pruva açısına göre döner
    rad = math.radians(90 - heading_deg)
    L, W = 5.5, 2.4
    pts = [(L, 0), (-L * 0.7, W), (-L * 0.7, -W)]
    return [(x + px * math.cos(rad) - py * math.sin(rad),
             y + px * math.sin(rad) + py * math.cos(rad)) for px, py in pts]

def update(frame):
    r = rows[frame]
    x, y = xs[frame], ys[frame]
    trail_line.set_data(xs[:frame + 1], ys[:frame + 1])
    boat_poly.set_xy(get_boat_vertices(x, y, r["heading"]))
    sonar_circle.center = (x, y)

    status = "ENGELDEN KACINIYOR!" if r["dist"] < 25.0 else "HEDEFE ILERLIYOR"
    hud_text.set_text(
        f"Süre   : {r['t']:4.1f} s\n"
        f"Hız    : {r['speed']:4.1f} m/s\n"
        f"Yön    : {r['heading']:5.1f}°\n"
        f"Sonar  : {r['dist']:5.1f} m\n"
        f"Durum  : {status}"
    )
    return trail_line, boat_poly, sonar_circle, hud_text

ani = FuncAnimation(fig, update, frames=len(rows), interval=60, blit=True, repeat=True)
plt.tight_layout()
plt.show()