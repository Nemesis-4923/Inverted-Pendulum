[⬅ Mô phỏng MATLAB](../README.md)

# Mô hình toán và hệ hở

> **Ý chính**
> - Hệ **không ổn định**: thả từ 1°, con lắc đổ hẳn (90°) chỉ sau **0,84 s**.
> - Mô hình tuyến tính **bám sát mô hình phi tuyến tới khoảng 20°**, nên dùng được để thiết kế PID và LQR.
> - Chỉ một đầu vào là đủ **điều khiển được hoàn toàn** cả vị trí xe lẫn góc con lắc.

## 1. Mục đích

Lập mô hình hệ xe – con lắc, kiểm tra mô hình có đúng quy luật vật lý không, và xác định góc lệch tới bao nhiêu thì mô hình tuyến tính còn tin được.

## 2. Mô hình

Giả thiết: thanh cứng, đai không giãn, bỏ qua ma sát ở trục quay. Thông số ở [bảng chung](../README.md#thông-số-dùng-chung).

**Phương trình chuyển động** (một cho lực ngang, một cho mômen quanh trục quay):

```math
\begin{aligned}
(M+m)\,\ddot{x} + m l_c\cos\theta\;\ddot{\theta} &= F - b\dot{x} + m l_c\,\dot{\theta}^2\sin\theta \\
m l_c\cos\theta\;\ddot{x} + I_p\,\ddot{\theta} &= m g l_c\sin\theta
\end{aligned}
```

**Mô hình phi tuyến (B2)**, giải ra hai gia tốc:

```math
\ddot{x} = \frac{I_p Q_1 - m l_c\cos\theta\; Q_2}{D},
\qquad
\ddot{\theta} = \frac{(M+m)\,Q_2 - m l_c\cos\theta\; Q_1}{D}
```

```math
Q_1 = F - b\dot{x} + m l_c\,\dot{\theta}^2\sin\theta,
\qquad
Q_2 = m g l_c\sin\theta,
\qquad
D = (M+m)I_p - (m l_c\cos\theta)^2
```

**Mô hình tuyến tính (B1)**, lấy quanh $`\theta = 0`$ với $`D_0 = (M+m)I_p - (m l_c)^2`$:

```math
\frac{d}{dt}
\begin{bmatrix} x \\ \dot{x} \\ \theta \\ \dot{\theta} \end{bmatrix}
=
\begin{bmatrix}
0 & 1 & 0 & 0 \\
0 & -\dfrac{I_p b}{D_0} & -\dfrac{(m l_c)^2 g}{D_0} & 0 \\
0 & 0 & 0 & 1 \\
0 & \dfrac{m l_c b}{D_0} & \dfrac{(M+m)\,m g l_c}{D_0} & 0
\end{bmatrix}
\begin{bmatrix} x \\ \dot{x} \\ \theta \\ \dot{\theta} \end{bmatrix}
+
\begin{bmatrix} 0 \\ \dfrac{I_p}{D_0} \\ 0 \\ -\dfrac{m l_c}{D_0} \end{bmatrix} F
```

**Khi có động cơ**, đầu vào đổi từ lực $`F`$ sang điện áp $`V`$:

```math
F = \alpha V - \beta\dot{x} - m_{qd}\,\ddot{x}
```

Khi đó chỉ cần thay $`M+m`$ bằng $`M+m+m_{qd}`$, $`b`$ bằng $`b+\beta`$, và nhân ma trận đầu vào với $`\alpha`$.

## 3. Cách chạy

Tải [1_IP_Model.zip](<1_IP_Model(Nonlinear B1 vs Linear B2).zip>), giải nén, chạy `run_IP_B1B2.m`.

## 4. Kết quả

### 4.1 Các cực của hệ

| | Đầu vào lực $`F`$ | Đầu vào điện áp $`V`$ |
|---|---|---|
| Cực (rad/s), $`M = 0{,}5`$ kg | 0; **+6,30**; −1,69; −6,53 | 0; **+6,11**; −5,69; −11,17 |
| Hạng ma trận điều khiển được | 4 | 4 |

### 4.2 Thả con lắc từ 1°, không có lực

![Thả con lắc](hinh/T1_tha_con_lac.png)

*Hình 1. Góc con lắc và vị trí xe khi thả từ 1°.*

| Con lắc đi tới | 5° | 10° | 20° | 45° | 90° |
|---|---|---|---|---|---|
| Mô hình phi tuyến (s) | 0,362 | 0,474 | 0,585 | 0,718 | 0,839 |
| Mô hình tuyến tính (s) | 0,362 | 0,474 | 0,584 | 0,713 | 0,823 |

### 4.3 Đẩy xe bằng lực 1 N trong 0,1 s

![Xung lực](hinh/T2_xung_luc.png)

*Hình 2. Đẩy xe sang phải, con lắc đổ sang trái.*

## 5. Nhận xét

- **Mô hình đúng quy luật vật lý.** Hình 1: con lắc đổ sang phải thì xe bị đẩy lùi sang trái. Hình 2: đẩy xe sang phải thì con lắc đổ sang trái.
- **Hệ mất ổn định theo hàm mũ.** Cực dương 6,30 rad/s ứng với hằng số thời gian

```math
\tau = \frac{1}{p} = \frac{1}{6{,}30} \approx 0{,}16\ \text{s}
```

  Cứ 0,16 s góc lệch tăng gấp $`e \approx 2{,}7`$ lần. Bộ điều khiển phải nhanh hơn nhiều so với mức này; chu kỳ 5 ms ngắn hơn khoảng 30 lần.
- **Mô hình tuyến tính đủ tin cậy trong vùng làm việc.** Tới 20° hai mô hình chỉ lệch khoảng 1 ms. Hai đường chỉ tách rõ từ khoảng 45°, khi con lắc đã không cứu được nữa.

<details><summary><b>Sơ đồ Simulink</b></summary>

![Tổng thể](hinh/so_do_tong_the.png)

*Hai mô hình nhận cùng một lực F để so sánh.*

![Phi tuyến](hinh/so_do_phi_tuyen_B2.png)

*Bên trong mô hình phi tuyến B2.*

![Tuyến tính](hinh/so_do_tuyen_tinh_B1.png)

*Bên trong mô hình tuyến tính B1.*

</details>
