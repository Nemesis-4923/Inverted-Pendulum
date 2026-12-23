"""Vẽ sơ đồ nguyên lý và sơ đồ đi dây. Chạy: pip install schemdraw matplotlib; python ve_so_do.py"""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch
import schemdraw
import schemdraw.elements as elm

plt.rcParams["font.family"] = "DejaVu Sans"
plt.rcParams["svg.hashsalt"] = "pendulum"
RED, BLK, GRN, BLU, ORG, BRN, GRY = "#c62828", "#222222", "#2e7d32", "#1565c0", "#e07b00", "#795548", "#777777"


def luu(fig, ten):
    fig.savefig(ten + ".svg", bbox_inches="tight", metadata={"Date": None})
    fig.savefig(ten + ".png", dpi=170, bbox_inches="tight")


# ---------------------------------------------------------------- Hình 1
def nguyen_ly():
    fig, ax = plt.subplots(figsize=(21, 7.6))
    ax.set_aspect("equal"); ax.axis("off")
    d = schemdraw.Drawing(canvas=ax, show=False)
    d.config(fontsize=10, lw=1.4, unit=2)

    def line(*pts, color="black", lw=1.4):
        for a, b in zip(pts, pts[1:]):
            d.add(elm.Line().at(a).to(b).color(color).linewidth(lw))

    def dot(p): d.add(elm.Dot().at(p))
    def gnd(p): d.add(elm.Ground().at(p))
    def vdd(p, t, c="black"): d.add(elm.Vdd().at(p).label(t, color=c).color(c))
    def txt(p, t, size=10, color="black", ha="left", va="center", **k):
        ax.text(p[0], p[1], t, fontsize=size, color=color, ha=ha, va=va, **k)

    def box(x, y, w, h, title, sub="", fc="#f7f7f7"):
        ax.add_patch(plt.Rectangle((x, y), w, h, fc=fc, ec="black", lw=1.6, zorder=0))
        txt((x + w / 2, y + h + .2), title, 11.5, ha="center", va="bottom", weight="bold", linespacing=1.3)
        if sub: txt((x + w / 2, y + .3), sub, 9, GRY, ha="center")

    # Mega
    box(12, 0, 6, 15, "U1  Arduino Mega 2560 R3", "KHÔNG cấp 12 V vào VIN")
    trai = {"D2  (INT4)": 13.5, "D3  (INT5)": 12.5, "D18 (INT3)": 6.7, "D19 (INT2)": 5.7,
            "D20 (INT1)": 1.9, "D21 (INT0)": 1.0}
    for t, y in trai.items(): txt((12.15, y), t)
    phai = {"D11 (OC1A)": 12.5, "D12 (OC1B)": 11.5, "D8  (PH5)": 10.5, "5V": 6.5, "GND": 5.5, "USB": 2}
    for t, y in phai.items(): txt((17.85, y), t, ha="right")

    # Encoder
    def encoder(y0, ten, sub, j, ya, yb, r1, r2):
        box(0, y0, 3.6, 4.6, "")
        txt((-.1, y0 + 4.75), ten, 10.5, va="bottom", weight="bold", linespacing=1.25)
        ys = {"nâu  V+": y0 + 4, "đen  A": ya, "trắng  B": yb, "xanh  0 V": y0 + 1.5, "cam  Z": y0 + .85}
        for t, y in ys.items(): txt((3.45, y), t, ha="right")
        y = y0 + 4
        line((3.6, y), (6.7, y), color=RED); vdd((6.7, y), "+12 V", RED)
        txt((4.4, y + .2), j + ".1", 8, GRY, ha="center")
        y = y0 + 1.5
        line((3.6, y), (5.2, y)); gnd((5.2, y)); txt((4.4, y + .2), j + ".2", 8, GRY, ha="center")
        y = y0 + .85
        line((3.6, y), (4, y)); d.add(elm.NoConnect().at((4, y)))
        line((3.6, ya), (12, ya), color=GRN); line((3.6, yb), (12, yb), color=BLU)
        txt((4.4, ya + .2), j + ".3", 8, GRY, ha="center"); txt((4.4, yb + .2), j + ".4", 8, GRY, ha="center")
        for x, yy, r in ((8, ya, r1), (10, yb, r2)):
            d.add(elm.Resistor().at((x, yy)).to((x, ya + 2.1)).label(r + "\n2,2k", loc="bottom", fontsize=9))
            dot((x, yy)); vdd((x, ya + 2.1), "+5 V")

    encoder(10, "B1  Encoder góc θ\nE6B2-CWZ6C 2000 P/R", "", "J2", 13.5, 12.5, "R1", "R2")
    encoder(3.2, "B2  Encoder vị trí x\nE6B2-CWZ6C 600 P/R", "", "J3", 6.7, 5.7, "R3", "R4")

    # Hall
    ax.add_patch(plt.Rectangle((0, .1), 3.6, 2.6, fc="#fafafa", ec=GRY, lw=1.2, ls="--", zorder=0))
    txt((1.8, 2.05), "Hall của M1 (J5)", 8.8, ha="center", weight="bold")
    txt((1.8, 1.0), "nối tạm khi thử\ntrên bàn; cấp 5 V", 8.5, GRY, ha="center")
    for y in (1.9, 1.0):
        ax.plot([3.6, 12], [y, y], color=GRY, lw=1.2, ls="--")
    txt((7.8, 2.1), "Hall A", 8.5, GRY, ha="center"); txt((7.8, 1.2), "Hall B", 8.5, GRY, ha="center")

    # IBT-2
    box(27, 4, 5, 10.2, "U2  IBT-2 (2 × BTS7960)")
    L = {"1 RPWM": 12.5, "2 LPWM": 11.5, "3 R_EN": 10.5, "4 L_EN": 9.7, "5 R_IS": 8.7, "6 L_IS": 8, "7 VCC": 6.5, "8 GND": 5.5}
    for t, y in L.items(): txt((27.15, y), t)
    R = {"B+": 13, "M+": 10.6, "M−": 8.8, "B−": 5.5}
    for t, y in R.items(): txt((31.85, y), t, ha="right", weight="bold")
    line((18, 12.5), (27, 12.5), color=ORG); line((18, 11.5), (27, 11.5), color=ORG)
    # EN
    line((18, 10.5), (19, 10.5), color=ORG)
    for x, n in ((19, "JP1"), (21.2, "JP2")):
        ax.add_patch(plt.Rectangle((x, 10.28), 1.3, .44, fc="white", ec=ORG, lw=1.4, zorder=3))
        txt((x + .65, 10.5), n, 8.5, ha="center", zorder=4)
    line((20.3, 10.5), (21.2, 10.5), color=ORG); line((22.5, 10.5), (27, 10.5), color=ORG)
    txt((20.75, 9.85), "nối tắt; sau này có thể\nthay bằng công tắc\nhành trình NC", 8, GRY, ha="center", va="top")
    line((26.2, 10.5), (26.2, 9.7), (27, 9.7), color=ORG); dot((26.2, 10.5)); dot((24.2, 10.5))
    d.add(elm.Resistor().at((24.2, 10.5)).to((24.2, 8.3)).label("R5\n10 kΩ", loc="bottom", fontsize=9)); gnd((24.2, 8.3))
    for y in (8.7, 8):
        line((27, y), (26.5, y)); d.add(elm.NoConnect().at((26.5, y)))
    line((18, 6.5), (27, 6.5), color=RED); dot((19.5, 6.5)); vdd((19.5, 6.5), "+5 V")
    line((18, 5.5), (27, 5.5)); dot((19.5, 5.5)); gnd((19.5, 5.5))
    txt((23.6, 6.75), "J4.4", 8, GRY, ha="center"); txt((23.6, 5.75), "J4.5", 8, GRY, ha="center")
    txt((23.6, 12.72), "J4.1", 8, GRY, ha="center"); txt((23.6, 11.72), "J4.2", 8, GRY, ha="center")
    txt((25.2, 10.72), "J4.3", 8, GRY, ha="center")
    # USB
    line((18, 2), (20.5, 2), color=BLU)
    ax.add_patch(plt.Rectangle((20.5, 1.3), 4, 1.4, fc="#eef4fb", ec="black", lw=1.4))
    txt((22.5, 2), "Laptop (USB)\n5 V, lệnh, dữ liệu", 9.5, ha="center")

    # Động lực
    line((32, 10.6), (34, 10.6), color=ORG, lw=2.2); line((32, 8.8), (34, 8.8), color=ORG, lw=2.2)
    d.add(elm.Motor().at((34, 10.6)).to((34, 8.8)))
    txt((34.9, 9.7), "M1\nJGA25-370\n12 V, 1360 rpm", 9.5)
    line((32, 13), (39.6, 13), color=RED, lw=2.2); line((32, 5.5), (48, 5.5), lw=2.2)
    # tụ
    line((39.6, 13), (39.6, 10.4), color=RED); line((39.6, 8), (39.6, 5.5))
    d.add(elm.Capacitor(polar=True).at((39.6, 10.4)).to((39.6, 8)).label("C1\n1000 µF\n25 V", loc="bottom", fontsize=9))
    dot((39.6, 13)); dot((39.6, 5.5))
    # nút dừng khẩn NC + nguồn
    line((39.6, 13), (41, 13), color=RED, lw=2.2)
    ax.plot([41, 43.1], [13, 12.88], color="black", lw=2.2); ax.plot([42.9, 42.9], [12.72, 13.05], color="black", lw=2)
    ax.plot([42, 42], [12.98, 13.7], color="black", lw=1.3, ls="--"); ax.plot([41.5, 42.5], [13.7, 13.7], color=RED, lw=5)
    d.add(elm.Dot(open=True).at((41, 13))); d.add(elm.Dot(open=True).at((42.9, 13)))
    txt((42, 14.3), "S1  Dừng khẩn (NC)", 10, ha="center", weight="bold")
    line((43, 13), (48, 13), color=RED, lw=2.2)
    box(46.2, 6.6, 3.6, 5.4, ""); txt((48, 9.3), "PS1\nNguồn\n12 VDC\n≥ 3 A", 10.5, ha="center", weight="bold")
    line((48, 13), (48, 12), color=RED, lw=2.2); line((48, 6.6), (48, 5.5), lw=2.2)
    dot((46.2, 13)); vdd((46.2, 13), "+12 V", RED)
    txt((46.6, 15.0), "nhánh W6: lấy TRƯỚC S1,\nqua J1.1 cấp hai encoder", 8.5, RED, ha="left")
    dot((48, 5.5)); gnd((48, 5.5))
    txt((48, 4.1), "Điểm mass chung:\ncọc âm nguồn 12 V", 9, ha="center", weight="bold")
    d.draw(show=False)
    ax.set_xlim(-.6, 52); ax.set_ylim(-.6, 17.6)
    luu(fig, "hinh1_so_do_nguyen_ly"); plt.close(fig)


# ---------------------------------------------------------------- Hình 2
def di_day():
    fig, ax = plt.subplots(figsize=(16.5, 10.5)); ax.axis("off"); ax.set_aspect("equal")

    def box(x, y, w, h, t, fc="#f5f5f5", size=10, ty=None, **k):
        ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0,rounding_size=.15", fc=fc, ec=k.get("ec", "black"), lw=1.5, zorder=2))
        ax.text(x + w / 2, ty if ty is not None else y + h / 2, t, ha="center", va="center", fontsize=size, zorder=4)

    def wire(pts, c, lw, n=None, at=None):
        ax.plot(*zip(*pts), color=c, lw=lw, zorder=3, solid_joinstyle="round")
        if n:
            ax.text(*at, n, fontsize=8.5, ha="center", va="center", zorder=6, color="white", weight="bold",
                    bbox=dict(boxstyle="round,pad=.22", fc=c, ec="none"))

    def term(x, y, t, dx=0, dy=0, ha="center"):
        ax.plot(x, y, "s", color="white", mec="black", ms=7, zorder=5)
        ax.text(x + dx, y + dy, t, fontsize=8.5, ha=ha, va="center", zorder=6)

    # vùng
    ax.add_patch(plt.Rectangle((-.3, 6.9), 23.1, 6.6, fc="#fdf1ef", ec="none", zorder=0))
    ax.add_patch(plt.Rectangle((-.3, -.6), 23.1, 7.1, fc="#eef5ee", ec="none", zorder=0))
    ax.text(0, 13.1, "VÙNG ĐỘNG LỰC: dây to, ngắn", fontsize=10, color=RED, weight="bold", va="center")
    ax.text(0, -.25, "VÙNG TÍN HIỆU: đi tách khỏi dây động cơ", fontsize=10, color=GRN, weight="bold", va="center")

    box(.3, 8.2, 3.2, 3.8, "PS1\nNguồn 12 V")
    term(3.5, 11, "+", -.35); term(3.5, 9, "−", -.35)
    ax.text(3.35, 8.45, "điểm mass\nchung", fontsize=8, ha="right", va="center", zorder=6)
    box(7, 10.3, 2.8, 1.5, "S1 dừng khẩn\n(tiếp điểm NC)", "#ffe3e0"); term(7, 11, ""); term(9.8, 11, "")
    box(13.5, 8, 4, 4, "U2\nIBT-2\n(BTS7960)")
    term(13.5, 11, "B+", .45); term(13.5, 9, "B−", .45); term(17.5, 11, "M+", -.45); term(17.5, 9, "M−", -.45)
    box(11.7, 9.45, .9, 1.1, "C1", "#dfe9f7", 9)
    wire([(12.15, 11), (12.15, 10.55)], RED, 2.2); wire([(12.15, 9.45), (12.15, 9)], BLK, 2.2)
    box(19.7, 8.7, 2.8, 2.6, "M1\nđộng cơ\nJGA25-370")
    wire([(3.5, 11), (7, 11)], RED, 3.4, "W1", (5.6, 11)); wire([(9.8, 11), (13.5, 11)], RED, 3.4, "W2", (10.9, 11))
    wire([(3.5, 9), (13.5, 9)], BLK, 3.4, "W3", (8.4, 9))
    wire([(17.5, 11), (19.7, 11)], ORG, 2.8, "W4", (18.6, 11)); wire([(17.5, 9), (19.7, 9)], ORG, 2.8, "W5", (18.6, 9))

    # shield
    box(6.4, .5, 9.6, 4.9, "", "#ffffff"); ax.text(11.2, 3.35, "Proto shield cắm trên U1 Arduino Mega 2560\nR1–R4 (2,2 kΩ), R5 (10 kΩ), JP1, JP2", ha="center", va="center", fontsize=10.5, zorder=4, weight="bold")
    ax.text(11.2, 2.3, "+12 V chỉ có ở J1.1, J2.1, J3.1", ha="center", fontsize=9, color=RED, zorder=4)
    for x, t in ((8, "J1.1"), (9.1, "J1.2")): term(x, 5.4, t, 0, -.38)
    wire([(4.3, 11), (4.3, 6.9), (8, 6.9), (8, 5.4)], RED, 1.8, "W6", (5.9, 6.9))
    wire([(3.5, 9), (3.5, 6.2), (9.1, 6.2), (9.1, 5.4)], BLK, 1.8, "W7", (5.0, 6.2))
    names = ["J4.1", "J4.2", "J4.3", "J4.4", "J4.5"]
    cols = [ORG, ORG, ORG, RED, BLK]
    hdr = ["RPWM", "LPWM", "R_EN+L_EN", "VCC", "GND"]
    for i in range(5):
        xs, xd = 10.7 + i * 1.1, 13.7 + i * .9
        yy = 6.0 + (4 - i) * .3
        term(xs, 5.4, names[i], 0, -.38); term(xd, 8, "", 0, 0)
        ax.text(xd, 8.18, hdr[i], fontsize=7.2, rotation=90, ha="center", va="bottom", zorder=6)
        wire([(xs, 5.4), (xs, yy), (xd, yy), (xd, 8)], cols[i], 1.4)
        ax.text(xs, 5.75, f"W{16+i}", fontsize=7.5, ha="center", va="center", color="white", weight="bold", zorder=6, bbox=dict(boxstyle="round,pad=.15", fc=cols[i], ec="none"))

    # encoder
    for y0, t, j, w0 in ((3.4, "B1 encoder góc\n2000 P/R\n(trên xe)", "J2", 8), (.3, "B2 encoder vị trí\n600 P/R\n(đầu bị động)", "J3", 12)):
        box(.3, y0, 3, 2.3, t, size=9.5)
        for k, (c, n) in enumerate(((BRN, "nâu"), (BLU, "xanh"), (BLK, "đen"), ("#9e9e9e", "trắng"))):
            y = y0 + 1.95 - k * .47
            ys = y if j == "J3" else y - .35
            wire([(3.3, y), (3.8 + .1 * k, y), (3.8 + .1 * k, ys), (6.4, ys)], c, 1.6)
            ax.text(4.75, ys + .15, f"W{w0+k} {n}", fontsize=7.5, ha="center", va="center", zorder=6)
            term(6.4, ys, f"{j}.{k+1}", .5)
    # laptop, Hall
    box(18.6, .9, 3.6, 1.5, "Laptop\n(chỉ USB cấp cho Mega)", "#eef4fb", 9.5)
    wire([(16, 1.65), (18.6, 1.65)], BLU, 2, "W25", (17.3, 1.65))
    box(18.6, 3.3, 3.6, 1.9, "Hall của M1\n(J5, chỉ nối tạm\nkhi thử trên bàn)", "#fafafa", 9, ec=GRY)
    ax.plot([16, 18.6], [4.25, 4.25], color=GRY, lw=1.6, ls="--", zorder=3)
    ax.text(17.3, 4.5, "W21–W24", fontsize=8, ha="center", color=GRY)
    ax.set_xlim(-.4, 22.9); ax.set_ylim(-.8, 13.6)
    luu(fig, "hinh2_so_do_di_day"); plt.close(fig)


nguyen_ly()
di_day()
