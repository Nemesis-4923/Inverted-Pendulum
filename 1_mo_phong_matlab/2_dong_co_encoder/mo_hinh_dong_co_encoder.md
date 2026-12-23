[⬅ Mô phỏng MATLAB](../README.md)

# Mô hình động cơ và encoder

> **Ý chính**
> - Mô hình động cơ **khớp datasheet** ở cả hai đầu: 1358 rpm khi không tải (datasheet 1360), 1,3 A khi kẹt.
> - **Bỏ qua được điện cảm**: dòng điện ổn định trong khoảng 1 ms, nhanh hơn phần cơ hơn 100 lần. Nhờ vậy lực kéo chỉ còn phụ thuộc điện áp và vận tốc.
> - Encoder 2000 xung/vòng đo góc mịn **0,045°**, nhưng vận tốc tính ra rất nhiễu nên **bắt buộc phải lọc**.

## 1. Mục đích

Xây dựng mô hình động cơ và encoder từ datasheet, kiểm tra độ đúng, rồi rút gọn để ghép vào mô hình con lắc.

## 2. Mô hình

### 2.1 Động cơ

Mọi đại lượng quy về trục ra của hộp số:

```math
L\frac{di}{dt} = V - Ri - K_e\,\omega,
\qquad
J\frac{d\omega}{dt} = K_t\, i - b_m\,\omega - \tau_{t}
```

Các hằng số lấy từ điểm kẹt và điểm không tải của datasheet:

```math
R = \frac{V}{I_s} = \frac{12}{1{,}3} = 9{,}23\ \Omega,
\qquad
K_e = \frac{V - R I_{0}}{\omega_{0}} = 0{,}0804\ \text{V·s/rad},
\qquad
K_t = \frac{T_s}{I_s} = 0{,}0302\ \text{N·m/A}
```

Bỏ điện cảm $`L`$ và quy đổi qua puli bán kính $`r`$, được lực kéo xe:

```math
F = \alpha V - \beta\dot{x} - m_{qd}\,\ddot{x}
```

```math
\alpha = \frac{K_t}{R\,r} = 0{,}513\ \text{N/V},
\qquad
\beta = \frac{1}{r^2}\left(\frac{K_t K_e}{R} + b_m\right) = 6{,}79\ \text{N·s/m},
\qquad
m_{qd} = \frac{J}{r^2} = 0{,}204\ \text{kg}
```

### 2.2 Encoder

Encoder $`P`$ xung/vòng, đếm cả bốn cạnh của hai kênh A, B:

```math
\Delta\theta = \frac{360°}{4P},
\qquad
\theta_{do} = N\,\Delta\theta
```

Vận tốc lấy bằng sai phân rồi qua bộ lọc thông thấp 20 Hz:

```math
\omega_k = \frac{\theta_k - \theta_{k-1}}{T_s},
\qquad
\hat{\omega}_k = a\,\hat{\omega}_{k-1} + (1-a)\,\omega_k,
\qquad
a = e^{-2\pi f_c T_s} = 0{,}534
```

**Cách chạy:** tải [2_Motor_Encoder_Model.zip](2_Motor_Encoder_Model.zip), chạy `run_DongCo.m` và `run_Encoder.m`.

## 3. Kết quả

### 3.1 Động cơ

![Bước điện áp](hinh/M1_buoc_dien_ap.png)

*Hình 1. Bước điện áp 12 V, đặt tải 0,02 N·m lúc 0,2 s. Hai đường có và không có điện cảm gần như trùng nhau.*

![Đặc tính](hinh/M2_dac_tinh.png)

*Hình 2. Đặc tính mômen – tốc độ. Chấm đen là datasheet.*

| Đại lượng | Mô phỏng | Datasheet |
|---|---|---|
| Tốc độ không tải | 1358 rpm | 1360 rpm |
| Dòng không tải | 0,06 A | 0,06 A |
| Tốc độ, dòng khi có tải 0,02 N·m | 668 rpm; 0,69 A | – |
| Lực kéo khi xe đứng yên | 6,16 N | – |
| Vận tốc xe khi không tải | 0,907 m/s | – |

### 3.2 Encoder

![Kênh A, B](hinh/E1_kenh_AB.png)

*Hình 3. Tiến 3 vạch rồi quay ngược: số đếm tăng tới 12, giảm về 4, đúng chiều.*

![Vận tốc](hinh/E2_dao_dong_2000.png)

*Hình 4. Con lắc dao động 2°, 1 Hz. Trên: góc đo theo bậc 0,045°. Dưới: vận tốc trước và sau lọc.*

| Encoder | Bước góc | Bước vận tốc | Sai số vận tốc, chưa lọc | Sau lọc |
|---|---|---|---|---|
| **2000 xung/vòng** | 0,045° | 9 °/s | 3,8 °/s | 1,5 °/s |
| 600 xung/vòng | 0,150° | 30 °/s | 12,8 °/s | 4,8 °/s |

## 4. Nhận xét

- **Điện cảm bỏ qua được** vì hằng số thời gian điện nhỏ hơn cơ rất nhiều:

```math
\tau_e = \frac{L}{R} = 0{,}22\ \text{ms} \;\ll\; \tau_m = 30\ \text{ms}
```

- **Lọc là đánh đổi giữa nhiễu và trễ.** Bộ lọc giảm sai số vận tốc khoảng 2,5 lần, nhưng thêm trễ. Sai phân và lọc cộng lại trễ 8,2 ms, là phần lớn nhất trong tổng trễ của hệ.
- **Encoder 2000 xung/vòng tốt hơn 600 khoảng 3 lần** về nhiễu vận tốc. Đây là lý do dùng loại 2000 cho góc con lắc.
- $`L = 2`$ mH và $`\tau_m = 30`$ ms là **giả định**, phải thay bằng số đo ở [bài thử 5](../../3_phan_mem/tests/bai5_test_step/README.md).

<details><summary><b>Sơ đồ Simulink</b></summary>

![Động cơ](hinh/DC_1_tong_the.png)

*So sánh động cơ đủ và động cơ rút gọn.*

![Có L](hinh/DC_2_co_L.png)

*Động cơ đủ, có điện cảm.*

![Bỏ L](hinh/DC_3_bo_L.png)

*Động cơ rút gọn, bỏ điện cảm.*

![Encoder](hinh/ENC_1_tong_the.png)

*Mô hình encoder.*

![Ước lượng vận tốc](hinh/ENC_2_van_toc.png)

*Khối ước lượng vận tốc.*

</details>
