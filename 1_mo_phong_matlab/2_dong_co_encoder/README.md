[⬅ Mô phỏng MATLAB](../README.md)

# Chọn động cơ và encoder

> **Ý chính**
> - Động cơ JGA25-370 (6,16 N; 0,91 m/s) **nằm sâu trong vùng đạt**: gấp khoảng 4 lần lực kẹt nhỏ nhất còn giữ được con lắc.
> - Encoder góc cần **ít nhất 1250 xung/vòng**, nếu không động cơ rung liên tục dù con lắc đã đứng yên. Đã chọn 2000.
> - Với thiết bị đã chọn, **cả 8 trường hợp thử đều đạt**; xe đi xa nhất 66 mm trên giới hạn 160 mm.

## 1. Mục đích

Từ [yêu cầu điều khiển](../1_mo_hinh_he_ho/yeu_cau_dieu_khien.md) suy ra động cơ và encoder tối thiểu, rồi kiểm tra lại thiết bị đã chọn trong điều kiện gần thực tế.

## 2. Nội dung mô phỏng

Hệ kín gồm [động cơ](mo_hinh_dong_co_encoder.md) có giới hạn ±12 V, mô hình con lắc phi tuyến, hai encoder, bộ lọc vận tốc và trễ tính toán một chu kỳ. Bộ điều khiển là một LQR tham chiếu, chỉ để thử thiết bị:

```math
V = -K_v \begin{bmatrix} x & \dot{x} & \theta & \dot{\theta} \end{bmatrix}^T,
\qquad
K_v = \begin{bmatrix} -60{,}0 & -59{,}5 & -156{,}7 & -23{,}2 \end{bmatrix}
```

Một thiết bị được coi là đạt khi, với cả hai bài thả từ 5° và đẩy nhẹ 10 mN·s, xe không đi quá 160 mm và sau 3 s thì $`\lvert\theta\rvert \le 1°`$, $`\lvert x\rvert \le 50`$ mm.

**Cách chạy:** tải [5_Motor_Encoder_Requirements.zip](5_Motor_Encoder_Requirements.zip), chạy `run_ThietBi.m`.

## 3. Kết quả

### 3.1 Động cơ nào đủ khỏe?

![Động cơ](hinh/TB1_dong_co.png)

*Hình 1. Trái: lực và vận tốc hệ thật sự cần, so với giới hạn động cơ. Phải: quét các động cơ khác nhau, ô xanh là đạt, sao đỏ là động cơ đã chọn.*

### 3.2 Encoder góc cần mịn cỡ nào?

![Encoder](hinh/TB2_encoder.png)

*Hình 2. Điện áp động cơ khi con lắc đang đứng yên. Encoder càng thô, động cơ càng rung.*

| Encoder góc (xung/vòng) | 200 | 600 | 1000 | 1500 | **2000** |
|---|---|---|---|---|---|
| Điện áp rung, hiệu dụng (V) | 5,9 | 2,4 | 1,5 | 1,0 | **0,7** |

### 3.3 Chu kỳ điều khiển

Tổng trễ gồm giữ mẫu, tính toán, và sai phân kèm lọc:

```math
T_d = \frac{T_s}{2} + T_s + \left(\frac{T_s}{2} + \frac{a\,T_s}{1-a}\right)
```

| $`T_s`$ | 5 ms | 7 ms | 10 ms |
|---|---|---|---|
| Tổng trễ $`T_d`$ | **15,7 ms** | 19,0 ms | 24,0 ms |
| So với yêu cầu 20 ms | Đạt | Sát giới hạn | Không đạt |

### 3.4 Kiểm tra lại với thiết bị đã chọn

| Bài thử | $`M = 0{,}5`$ kg | $`M = 0{,}25`$ kg, gốc góc lệch 0,5° |
|---|---|---|
| Thả từ 3° | 24 mm; 0,07 s | 23 mm; 0,32 s |
| Thả từ 5° | 45 mm; 0,46 s | 42 mm; 0,47 s |
| Đẩy nhẹ 5 mN·s | 33 mm; 0,52 s | 26 mm; 0,49 s |
| Đẩy nhẹ 10 mN·s | **66 mm; 0,67 s** | 56 mm; 0,62 s |

Mỗi ô ghi quãng xe đi xa nhất và thời gian ổn định. Cả 8 trường hợp đều đạt.

### 3.5 Thiết bị đã chọn

| | Yêu cầu đặt ra | Đã chọn |
|---|---|---|
| Lực kẹt | ≥ 4 N | 6,16 N |
| Vận tốc không tải | ≥ 0,8 m/s | 0,91 m/s |
| Encoder góc | ≥ 1250 xung/vòng | 2000 xung/vòng |
| Encoder vị trí | bước ≤ 0,5 mm | 600 xung/vòng: 0,017 mm (×4), 0,033 mm (×2) |
| Chu kỳ | ≤ 7 ms | 5 ms |

## 4. Nhận xét

- **Yêu cầu động cơ đã có dự phòng lớn.** Trên Hình 1, vùng đạt bắt đầu từ khoảng 1,5 N và 0,5 m/s. Yêu cầu 4 N và 0,8 m/s được đặt cao hơn để bù ma sát khô, độ rơ hộp số và sai số datasheet, là những thứ mô hình chưa có.
- **Thả từ 5° vẫn chạm giới hạn 12 V** trong khoảnh khắc đầu (Hình 1, đường xanh chạm vạch đen). Lực không thiếu, nhưng góc thả lớn hơn nhiều sẽ khó cứu.
- **Encoder thô gây hại ngay cả khi hệ đứng yên.** Mỗi lần góc nhảy một bậc, vận tốc tính ra nhảy vọt và động cơ giật theo. Mức 1250 xung/vòng ứng với điện áp rung bằng 10 % của 12 V.
- **Đếm vị trí ×2 thay cho ×4 không làm kết quả thay đổi** (tính lại độc lập). Firmware dùng ×2 để giảm tải cho Mega; mô hình Simulink dùng ×4.
- Tăng tổng trễ lên 20,7 ms, cả 8 trường hợp vẫn đạt (tính lại độc lập, chưa có trong file MATLAB).

<details><summary><b>Sơ đồ Simulink</b></summary>

![Sơ đồ](hinh/TB_so_do.png)

*Vòng kín: bộ điều khiển → động cơ → con lắc và xe → encoder.*

</details>
