[⬅ Mô phỏng MATLAB](../README.md)

# Mô hình toán và hệ hở

> **Ý chính**
> - Hệ **không ổn định**: có cực +6,11 rad/s, góc lệch tăng gấp e lần sau khoảng **0,16 s**.
> - Hệ **điều khiển được hoàn toàn** chỉ bằng một điện áp động cơ.
> - Chu kỳ 5 ms nhanh hơn tốc độ đổ khoảng 30 lần, đủ để can thiệp.

## 1. Mục đích

Lập mô hình hệ xe – con lắc với đầu vào là **điện áp động cơ**, kiểm tra tính đúng đắn của mô hình và xác định hệ mất ổn định nhanh cỡ nào. Tốc độ này quyết định chu kỳ điều khiển và yêu cầu động cơ.

## 2. Mô hình và thông số

Giả thiết: thanh cứng, đai không giãn, bỏ qua điện cảm động cơ. Thông số lấy ở [bảng chung](../README.md#thông-số-dùng-chung).

**Lực kéo xe:** F = αV − βẋ − m_qđ·ẍ

**Phi tuyến**, với M_t = M + m + m_qđ và b_eq = b + β:

```
Q1 = αV − b_eq·ẋ + m·l_c·θ̇²·sinθ
Q2 = m·g·l_c·sinθ
D  = M_t·I_p − (m·l_c·cosθ)²
ẍ  = (I_p·Q1 − m·l_c·cosθ·Q2) / D
θ̈  = (M_t·Q2 − m·l_c·cosθ·Q1) / D
```

**Tuyến tính hóa quanh θ = 0**, trạng thái [x, ẋ, θ, θ̇]ᵀ, D₀ = M_t·I_p − (m·l_c)²:

```
A = [0      1               0               0
     0  −I_p·b_eq/D0   −(m·l_c)²·g/D0       0
     0      0               0               1
     0  m·l_c·b_eq/D0   M_t·m·g·l_c/D0      0]
B = (α/D0)·[0; I_p; 0; −m·l_c]
```

## 3. Cách chạy

*Bổ sung khi tải file MATLAB lên: tên file cần chạy, phiên bản MATLAB (R2023a).*

## 4. Kết quả

Tính trực tiếp từ công thức trên, dùng để đối chiếu với kết quả của MATLAB:

| | M = 0,5 kg | M = 0,25 kg |
|---|---|---|
| Các cực (rad/s) | 0; **+6,11**; −5,69; −11,17 | 0; **+6,13**; −5,78; −16,76 |
| Hạng ma trận điều khiển được | 4 | 4 |

*Hình: chờ tải lên (đáp ứng hệ hở khi thả thanh lệch, kiểm tra dấu).*

## 5. Nhận xét

- Hệ có một cực dương khoảng +6,1 rad/s nên **không ổn định**. Độ lệch góc tăng gấp e lần sau 1/6,11 ≈ 0,16 s, tức là bộ điều khiển phải phản ứng nhanh hơn nhiều so với mức này. Chu kỳ 5 ms nhỏ hơn khoảng 30 lần.
- Ma trận điều khiển được có hạng 4, bằng số trạng thái, nên chỉ một điện áp V có thể điều khiển cả vị trí xe lẫn góc con lắc.
- Khối lượng xe hầu như không ảnh hưởng tới cực không ổn định (6,11 so với 6,13), nhưng làm thay đổi hệ số của V: B(4) từ −2,61 lên −3,98. Vì vậy phải cân xe thật trước khi tính bộ điều khiển cuối cùng.
