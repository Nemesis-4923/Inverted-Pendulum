[⬅ Mô phỏng MATLAB](../README.md)

# Yêu cầu điều khiển

> **Ý chính**
> - Từ lúc thả ở 5°, bộ điều khiển chỉ có khoảng **0,33 s** trước khi con lắc vượt 20°.
> - Giữ được con lắc từ 5° cần khoảng **5,8 N** và xe đi **43 mm**: nằm trong giới hạn 6 N và 160 mm.
> - **Phải điều khiển cả vị trí xe.** Nếu chỉ điều khiển góc, gốc góc lệch 0,5° đã làm xe chạy hết 200 mm sau 2,2 s.

## 1. Mục đích

Tìm ra bộ điều khiển phải đạt những mức nào, dựa trên cách hệ vận động thật, để làm căn cứ chọn động cơ, encoder và so sánh PID với LQR.

## 2. Nội dung mô phỏng

1. **Hệ hở, chưa có điều khiển:** thả tay, đẩy nhẹ vào thanh, thay đổi thông số.
2. **Hệ kín với một bộ LQR tham chiếu**, giới hạn lực ±6 N. Bộ này chỉ là công cụ đo, không phải bộ điều khiển của đồ án.

Lực đẩy tay $`F_d`$ đặt ở độ cao $`h = 0{,}35`$ m, cộng vào hai phương trình:

```math
Q_1 = F + F_d - b\dot{x} + m l_c\,\dot{\theta}^2\sin\theta,
\qquad
Q_2 = m g l_c\sin\theta + F_d\,h\cos\theta
```

**Cách chạy:** tải [4_IP_Requirements.zip](<4_IP_Requirements(Y1-Y6).zip>), chạy `run_KichBan.m` (hệ hở), `DeSau_VongKin/run_KichBan.m` (hệ kín), `tinh_YeuCau.m` (thay số).

## 3. Kết quả

### 3.1 Hệ hở: có bao nhiêu thời gian để cứu?

![Hệ hở](hinh/YC_he_ho.png)

*Hình 1. Hàng trên: góc con lắc, nét đứt là mốc 20°. Hàng dưới: vị trí xe.*

| Tác động | Thời gian tới 20° |
|---|---|
| Thả từ 3° / 5° / 9° | 410 / 328 / 228 ms |
| Đẩy nhẹ 5 / 10 / 15 mN·s | 444 / 336 / 278 ms |
| Thả từ 3°, xe nhẹ 0,25 kg | 398 ms |
| Thả từ 3°, ma sát ray gấp 5 lần | 418 ms |
| Thả từ 3°, thêm 22 g ở đỉnh thanh | 437 ms |

### 3.2 Hệ kín: cần lực và hành trình bao nhiêu?

![Hệ kín](hinh/YC_vong_kin.png)

*Hình 2. Từ trên xuống: góc, vị trí xe, lực kéo. Nét đứt là giới hạn ±6 N.*

| Tác động | Lực lớn nhất | Xe đi xa nhất | Ổn định sau |
|---|---|---|---|
| Thả từ 3° | 3,5 N | 26 mm | 1,0 s |
| Thả từ 5° | 5,8 N | 43 mm | 1,2 s |
| Thả từ 9° | 6,0 N (chạm giới hạn) | 83 mm | 1,3 s |
| Đẩy nhẹ 10 mN·s | 2,3 N | 61 mm | 1,4 s |
| Đẩy nhẹ 15 mN·s | 3,4 N | 91 mm | 1,5 s |
| Gốc góc lệch 0,5° / 1° | 4,0 / 4,6 N | 27 / 40 mm | xe dừng lệch −19 / −39 mm |

### 3.3 Bảng yêu cầu

| Mã | Yêu cầu | Tối thiểu | Vừa đủ |
|---|---|---|---|
| Y1 | Thả tay từ góc lệch vẫn đứng | 3° | 5° |
| Y2 | Đẩy nhẹ ở độ cao 0,35 m vẫn đứng | 5 mN·s | 10 mN·s |
| Y3 | Lực kéo xe | $`\lvert F\rvert \le 6`$ N | như bên |
| Y4 | Hành trình khi thử | $`\lvert x\rvert \le 160`$ mm | như bên |
| Y5 | Tổng trễ của vòng điều khiển | $`\le 20`$ ms | như bên |
| Y6 | Ổn định: $`\lvert\theta\rvert \le 1°`$, $`\lvert x\rvert \le 50`$ mm | sau 5 s | sau 3 s |

## 4. Nhận xét

- **Thông số sai lệch không phải mối lo chính.** Xe nhẹ đi một nửa hay ma sát tăng 5 lần chỉ làm thời gian đổ thay đổi vài phần trăm (Hình 1, cột phải). Góc lệch ban đầu mới là yếu tố quyết định.
- **Trễ làm mất khả năng cứu.** Trong thời gian trễ $`T_d`$ góc lệch tăng thêm

```math
\left(e^{\,T_d/\tau} - 1\right)\times 100\,\%
\;\Rightarrow\;
T_d = 20\ \text{ms} \text{ làm góc tăng } 13\,\%,\quad 30\ \text{ms} \text{ làm tăng } 21\,\%
```

- **Vì sao phải có vòng vị trí.** Gốc góc lệch $`\delta = 0{,}5°`$ làm xe luôn tăng tốc về một phía để giữ con lắc ở vị trí tưởng là thẳng đứng:

```math
a = g\tan\delta = 0{,}086\ \text{m/s}^2,
\qquad
t = \sqrt{\frac{2 \times 0{,}2}{a}} \approx 2{,}2\ \text{s}
```

  Khi có phản hồi vị trí, xe chỉ dừng lệch 19 mm rồi đứng yên (Hình 2, cột phải).

<details><summary><b>Sơ đồ Simulink</b></summary>

![Hệ hở](hinh/YC_so_do_he_ho.png)

*Hệ hở.*

![Hệ kín](hinh/YC_so_do_vong_kin.png)

*Hệ kín với bộ điều khiển tham chiếu.*

</details>
