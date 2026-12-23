"""Vẽ sơ đồ nối dây cho từng bài thử, lưu thẳng vào thư mục của bài. Chạy: python ve_so_do_bai_thu.py"""
from pathlib import Path
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import FancyBboxPatch

plt.rcParams["font.family"] = "DejaVu Sans"
TESTS = Path(__file__).resolve().parents[1] / "3_phan_mem" / "tests"
RED, BLK, ORG, BRN, BLU, GRY = "#c62828", "#222222", "#e07b00", "#795548", "#1565c0", "#9e9e9e"
YEL, GRN, PINK = "#d4a800", "#2e7d32", "#d81b60"      # PINK = 5 V của Mega


class Hinh:
    def __init__(s, x0, x1, y0, y1, title, k=.62):
        s.fig, s.ax = plt.subplots(figsize=((x1 - x0) * k, (y1 - y0) * k))
        s.ax.set_xlim(x0, x1); s.ax.set_ylim(y0, y1); s.ax.set_aspect("equal"); s.ax.axis("off")
        s.ax.text(x0 + .2, y1 - .5, title, fontsize=13, weight="bold", va="center")

    def box(s, x, y, w, h, t="", fc="#f3f5f7", size=10.5, tx=None, ty=None, z=2):
        s.ax.add_patch(FancyBboxPatch((x, y), w, h, boxstyle="round,pad=0,rounding_size=.15", fc=fc, ec="black", lw=1.6, zorder=z))
        s.ax.text(tx if tx is not None else x + w / 2, ty if ty is not None else y + h / 2, t, ha="center", va="center", fontsize=size, weight="bold", zorder=5)

    def pin(s, x, y, t, side):
        """side: phía của khối mà chân nằm (l, r, t, b); chữ ghi vào bên trong khối."""
        s.ax.plot(x, y, "s", color="white", mec="black", ms=8, zorder=6)
        dx, dy, ha, va, rot = {"l": (.3, 0, "left", "center", 0), "r": (-.3, 0, "right", "center", 0),
                               "t": (0, -.3, "center", "top", 90), "b": (0, .3, "center", "bottom", 90)}[side]
        s.ax.text(x + dx, y + dy, t, ha=ha, va=va, rotation=rot, fontsize=9.5, zorder=6)

    def wire(s, pts, c, n=None, at=None, lw=2.4, ls="-"):
        s.ax.plot(*zip(*pts), color=c, lw=lw, ls=ls, zorder=3, solid_joinstyle="round")
        if n is not None:
            s.ax.text(*at, str(n), fontsize=9, ha="center", va="center", color="white", weight="bold", zorder=8,
                      bbox=dict(boxstyle="circle,pad=.22", fc=c, ec="white", lw=1))

    def dot(s, x, y): s.ax.plot(x, y, "o", color="black", ms=6, zorder=7)

    def res(s, x, y, t, vert=False):
        w, h = (.62, 1.0) if vert else (1.15, .56)
        s.ax.add_patch(plt.Rectangle((x - w / 2, y - h / 2), w, h, fc="#fff4d6", ec="black", lw=1.4, zorder=5))
        s.ax.text(x, y, t, fontsize=8.5, ha="center", va="center", rotation=90 if vert else 0, zorder=6)

    def note(s, x, y, t, c=GRY, ha="left", size=9.5):
        s.ax.text(x, y, t, fontsize=size, color=c, ha=ha, va="center", zorder=8)

    def save(s, *bai):
        for b in bai: s.fig.savefig(TESTS / b / "so_do.png", dpi=130, bbox_inches="tight", facecolor="white")
        plt.close(s.fig)


def bai1():
    h = Hinh(-.3, 16, 0, 8, "Bài 1: chỉ có Mega và 2 dây cắm")
    h.box(.3, 2.9, 2.8, 1.6, "Laptop", "#eaf1fb"); h.wire([(3.1, 3.7), (5, 3.7)], BLU); h.note(4.05, 4.05, "USB", BLU, "center")
    h.box(5, .7, 5, 6, "Arduino\nMega 2560", tx=6.9)
    for y, t in ((5.8, "D46"), (4.9, "D45"), (2.6, "D19"), (1.7, "D18")): h.pin(10, y, t, "r")
    h.wire([(10, 5.8), (12, 5.8), (12, 1.7), (10, 1.7)], GRN, 1, (12, 3.75))
    h.wire([(10, 4.9), (11.1, 4.9), (11.1, 2.6), (10, 2.6)], ORG, 2, (11.1, 3.75))
    h.note(12.7, 3.75, "KHÔNG cắm gì khác:\nkhông encoder,\nkhông driver,\nkhông nguồn 12 V", RED)
    h.save("bai1_test_isr_load")


def bai2():
    h = Hinh(-.3, 21.5, .6, 10.6, "Bài 2: nguồn 12 V và nút dừng khẩn")
    h.box(0, 1.8, 2.8, 6, "Nguồn\n12 V", tx=1.2); h.pin(2.8, 6.2, "+", "r"); h.pin(2.8, 2.8, "−", "r")
    h.box(5.2, 5.5, 2.8, 1.4, "Nút dừng\nkhẩn (NC)", "#ffe3e0")
    h.wire([(2.8, 6.2), (5.2, 6.2)], RED, 1, (4.4, 6.2)); h.wire([(8, 6.2), (11.4, 6.2)], RED, 2, (8.8, 6.2))
    h.wire([(2.8, 2.8), (16, 2.8)], BLK, 3, (6.6, 2.8))
    h.wire([(10, 6.2), (10, 2.8)], BLK); h.box(9.55, 3.9, .9, 1.4, "C1", "#dfe9f7", 9.5, z=4); h.note(9.4, 4.9, "+", RED, "right", 12)
    h.note(9.35, 4.1, "1000 µF", BLK, "right", 8.5)
    h.wire([(11.4, 6.2), (11.4, 2.8)], BLK); h.res(11.4, 4.6, "10k", True)
    h.dot(10, 6.2); h.dot(10, 2.8); h.dot(11.4, 2.8); h.note(11.65, 6.2, "điểm đo B+", RED, "left", 9)
    h.wire([(3.5, 6.2), (3.5, 8.4), (16, 8.4)], RED, 4, (3.5, 7.4)); h.dot(3.5, 6.2)
    for x in (5.2, 7.2, 9.2): h.res(x, 8.4, "2,2k")
    h.wire([(10, 8.4), (16, 8.4)], GRN, 5, (14.6, 8.4)); h.dot(13.4, 8.4)
    h.wire([(13.4, 8.4), (13.4, 2.8)], GRN); h.res(13.4, 4.6, "2,2k", True); h.dot(13.4, 2.8)
    h.box(16, 1.8, 4.6, 7.4, "Arduino\nMega 2560", tx=18.7); h.pin(16, 8.4, "A0", "l"); h.pin(16, 2.8, "GND", "l")
    h.note(18.3, 1.35, "USB nối laptop", BLU, "center")
    h.save("bai2_test_supply")


def bai3():
    h = Hinh(-.3, 19, -4.4, 11, "Bài 3: hai encoder")
    n = 3
    for y0, t, pa, pb in ((5.2, "Encoder góc\n2000 P/R", "D2", "D3"), (.4, "Encoder vị trí\n600 P/R", "D18", "D19")):
        h.box(0, y0, 3.6, 4, t, tx=1.35, size=9.5)
        y = [y0 + 3.4, y0 + 2.6, y0 + 1.6, y0 + .7]
        for yy, m in zip(y, ("nâu", "xanh", "đen", "trắng")): h.pin(3.6, yy, m, "r")
        h.wire([(3.6, y[0]), (5.4, y[0])], BRN, n, (4.4, y[0])); h.dot(5.4, y[0])
        h.wire([(3.6, y[1]), (6.3, y[1])], BLU, n + 1, (4.4, y[1])); h.dot(6.3, y[1])
        for yy, c, k, x, p in ((y[2], BLK, 2, 8.4, pa), (y[3], GRY, 3, 10, pb)):
            h.wire([(3.6, yy), (11.7, yy)], c, n + k, (4.4, yy)); h.wire([(11.7, yy), (14, yy)], c, ls=(0, (2, 1.2)))
            h.wire([(x, yy), (x, y[0])], PINK, lw=1.8); h.res(x, y0 + 2.6, "2,2k", True); h.dot(x, yy); h.dot(x, y[0])
            h.pin(14, yy, p, "l")
        h.wire([(8.4, y[0]), (12.6, y[0])], PINK); n += 4
    h.wire([(12.6, 3.8), (12.6, 8.6), (14, 8.6)], PINK, 11, (12.6, 5.2)); h.dot(12.6, 8.6)
    h.box(14, -2, 4.4, 11.6, "Arduino\nMega 2560", tx=16.7); h.pin(14, 8.6, "5V", "l"); h.pin(14, -1.3, "GND", "l")
    h.box(0, -4, 3.6, 3, "Nguồn 12 V", tx=1.5); h.pin(3.6, -1.7, "+", "r"); h.pin(3.6, -3.3, "−", "r")
    h.wire([(3.6, -1.7), (5.4, -1.7), (5.4, 8.6)], RED, 1, (4.4, -1.7))
    h.wire([(3.6, -3.3), (6.3, -3.3), (6.3, 7.8)], BLK, 2, (4.4, -3.3)); h.wire([(6.3, -1.3), (14, -1.3)], BLK, 12, (10, -1.3)); h.dot(6.3, -1.3)
    h.note(7.2, -2.6, "Nét đứt: CHỈ nối sau khi đã đo\nmức điện áp ở bước 1", RED); h.note(16.2, -2.5, "USB nối laptop", BLU, "center")
    h.save("bai3_test_encoder")


def bai45():
    h = Hinh(-.3, 24, -1.9, 13, "Bài 4 và Bài 5: driver và động cơ (kẹp chặt động cơ, chưa gắn đai)")
    h.box(0, 6.2, 2.6, 5, "Nguồn\n12 V", tx=1.1); h.pin(2.6, 10, "+", "r"); h.pin(2.6, 7.2, "−", "r")
    h.box(4.6, 9.3, 2.8, 1.4, "Nút dừng\nkhẩn (NC)", "#ffe3e0")
    h.wire([(2.6, 10), (4.6, 10)], RED, 1, (4.0, 10)); h.wire([(7.4, 10), (10.5, 10)], RED, 2, (8.1, 10))
    h.wire([(2.6, 7.2), (10.5, 7.2)], BLK, 3, (5.6, 7.2))
    h.wire([(9.2, 10), (9.2, 7.2)], BLK); h.box(8.75, 7.9, .9, 1.4, "C1", "#dfe9f7", 9.5, z=4); h.note(8.6, 8.95, "+", RED, "right", 12); h.dot(9.2, 10); h.dot(9.2, 7.2)
    h.box(10.5, 5.2, 6, 6.2, "IBT-2\n(BTS7960)", ty=9.4); h.pin(10.5, 10, "B+", "l"); h.pin(10.5, 7.2, "B−", "l"); h.pin(16.5, 10, "M+", "r"); h.pin(16.5, 9, "M−", "r")
    h.box(19, 7.4, 4, 3.8, "Động cơ\nJGA25-370", ty=10.4); h.wire([(16.5, 10), (19, 10)], ORG, 4, (17.4, 10)); h.wire([(16.5, 9), (19, 9)], ORG, 5, (18.1, 9))
    h.pin(19, 10, "", "l"); h.pin(19, 9, "", "l")
    # điều khiển
    h.box(3.6, -1.4, 19.8, 3.2, "Arduino Mega 2560", ty=-.8)
    for x, t, c, k, p in ((11.4, "1 RPWM", ORG, 6, "D11"), (12.2, "2 LPWM", ORG, 7, "D12"), (15.2, "8 GND", BLK, 9, "GND"), (16, "7 VCC", PINK, 10, "5V")):
        h.pin(x, 5.2, t, "b"); h.pin(x, 1.8, p, "t"); h.wire([(x, 5.2), (x, 1.8)], c, k, (x, 2.7))
    for x, t in ((13, "3 R_EN"), (13.8, "4 L_EN")): h.pin(x, 5.2, t, "b")
    h.wire([(13, 5.2), (13, 1.8)], ORG, 8, (13, 2.7)); h.wire([(13.8, 5.2), (13.8, 4.5), (13, 4.5)], ORG); h.dot(13, 4.5); h.pin(13, 1.8, "D8", "t")
    h.wire([(13, 3.6), (15.2, 3.6)], BLK, lw=1.8); h.res(14.1, 3.6, "10k"); h.dot(13, 3.6); h.dot(15.2, 3.6)
    for x, t, c, k, p in ((19.6, "xanh dương", PINK, 11, "5V"), (20.5, "đen", BLK, 12, "GND"), (21.4, "vàng", YEL, 13, "D20"), (22.3, "xanh lá", GRN, 14, "D21")):
        h.pin(x, 7.4, t, "b"); h.pin(x, 1.8, p, "t"); h.wire([(x, 7.4), (x, 1.8)], c, k, (x, 4.6))
    h.note(20.95, 5.5, "Hall", GRY, "center")
    # cầu chia
    h.wire([(3.2, 10), (3.2, 3)], RED, 15, (3.2, 8.4)); h.dot(3.2, 10)
    for y in (6.2, 5, 3.8): h.res(3.2, y, "2,2k", True)
    h.wire([(3.2, 3.1), (3.2, 2.7), (5, 2.7), (5, 1.8)], GRN, 16, (4.1, 2.7)); h.dot(5, 2.7); h.wire([(5, 2.7), (7.4, 2.7)], GRN, lw=1.8); h.res(6.2, 2.7, "2,2k")
    h.wire([(7.4, 7.2), (7.4, 1.8)], BLK, 17, (7.4, 5)); h.dot(7.4, 7.2); h.dot(7.4, 2.7); h.pin(5, 1.8, "A0", "t"); h.pin(7.4, 1.8, "GND", "t")
    h.note(1.1, 4.4, "Cầu chia\nđo 12 V", GRY, "center")
    h.save("bai4_test_motor", "bai5_test_step")


bai1(); bai2(); bai3(); bai45()
