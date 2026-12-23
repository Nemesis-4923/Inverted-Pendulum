[⬅ Mô phỏng MATLAB](../README.md)

# Bộ điều khiển LQR

> **Ý chính**
> - LQR **tự tính bộ hệ số tốt nhất** cho một tiêu chí đã chọn. Việc của người thiết kế là chọn trọng số, không phải dò từng hệ số.
> - Trên xe 1 kg, $`q_1 = 1,\ q_2 = 0{,}1,\ r = 1/36`$ đạt cả ba yêu cầu: ổn định 1,6 s, vọt lố 0,9 %, lực 6 N.
> - Đây là **ví dụ học trên xe 1 kg, chưa phải bộ LQR của con lắc**. Bộ LQR của đồ án chưa thiết kế.

## 1. Mục đích

Hiểu LQR tối ưu cái gì và mỗi trọng số ảnh hưởng ra sao, trên cùng chiếc xe 1 kg đã dùng cho [PID](../3_PID/README.md).

## 2. Nội dung mô phỏng

Trạng thái lệch $`z_1 = x - x_d`$, $`z_2 = v`$ và luật điều khiển:

```math
F = -K z = -k_1 z_1 - k_2 z_2
```

LQR chọn $`K`$ sao cho tổng điểm phạt nhỏ nhất:

```math
J = \int_0^\infty \left( q_1 z_1^2 + q_2 z_2^2 + r F^2 \right) dt
```

$`q_1`$ phạt lệch vị trí, $`q_2`$ phạt vận tốc, $`r`$ phạt lực. Nghiệm tìm từ phương trình Riccati:

```math
A^T P + P A - P B r^{-1} B^T P + Q = 0,
\qquad
K = r^{-1} B^T P
```

Riêng xe này ($`M = b = 1`$) giải tay được:

```math
k_1 = \sqrt{\frac{q_1}{r}},
\qquad
k_2 = -1 + \sqrt{1 + 2k_1 + \frac{q_2}{r}}
```

**Cách chạy:** tải [3_PID_LQR_Basics.zip](<3_PID_LQR_Basics(Cart 1kg).zip>), chạy `run_Hoc.m`; tự thử trọng số bằng `thu_LQR(q1, q2, r)`.

## 3. Kết quả

### 3.1 LQR đúng là tốt nhất

![Bản đồ J](hinh/L2.png)

*Hình 1. Điểm phạt J của mọi cặp hệ số, với $`q_1 = 16,\ q_2 = 0,\ r = 1`$. Sao đỏ là nghiệm LQR, nằm đúng đáy.*

### 3.2 Mỗi trọng số làm gì?

![Quét trọng số](hinh/G6.png)

*Hình 2. Mỗi cột chỉ đổi một trọng số. Nét đứt là giới hạn 6 N.*

| Tăng | Kết quả |
|---|---|
| $`q_1`$ | Tới đích nhanh hơn, tốn lực hơn |
| $`q_2`$ | Êm hơn, ít vọt lố, chậm hơn |
| $`r`$ | Tiết kiệm lực, chậm hơn |

### 3.3 Chỉnh trọng số theo yêu cầu

Yêu cầu: ổn định trong 2 s, vọt lố không quá 2 %, lực không quá 6 N. Giữ $`r = 1/36`$.

![Các vòng chỉnh](hinh/G4.png)

*Hình 3. Bốn vòng chỉnh; đường xanh đậm là kết quả cuối.*

| Vòng | $`q_1`$ | $`q_2`$ | $`K`$ | Ổn định sau | Vọt lố | Lực | Đạt |
|---|---|---|---|---|---|---|---|
| 1 | 1 | 1 | [6,0; 6,0] | 4,1 s | 0 % | 6 N | Chưa: chậm |
| 2 | 4 | 1 | [12,0; 6,8] | 2,1 s | 0 % | 12 N | Chưa: quá lực |
| 3 | 1 | 0 | [6,0; 2,6] | 2,4 s | 3,3 % | 6 N | Chưa: vọt lố |
| **4** | **1** | **0,1** | **[6,0; 3,1]** | **1,6 s** | **0,9 %** | **6 N** | **Đạt** |

## 4. Nhận xét

- **Quy tắc Bryson cho điểm xuất phát tốt.** Lấy mỗi trọng số bằng nghịch đảo bình phương mức lớn nhất cho phép, ví dụ lực tối đa 6 N thì $`r = 1/6^2 = 1/36`$. Từ đó chỉ cần vài vòng chỉnh.
- **Lực ban đầu do $`q_1/r`$ quyết định**, vì $`F(0) = k_1 = \sqrt{q_1/r}`$ khi xe cách đích 1 m. Muốn không vượt 6 N thì $`q_1/r \le 36`$. Đây là lý do vòng 2 thất bại.
- **Chỉ tỉ lệ giữa các trọng số có ý nghĩa.** $`q_1 = 144,\ r = 1`$ và $`q_1 = 16,\ r = 1/9`$ cho cùng $`K = [12;\ 4]`$ (hình L3 và L5 bên dưới).
- **Trên xe này LQR trùng dạng với PD**: $`k_1`$ là $`K_p`$, $`k_2`$ là $`K_d`$. Với con lắc, LQR phản hồi cả bốn trạng thái cùng lúc, là chỗ khác PID hai vòng.

## 5. Áp dụng cho con lắc

```math
V = -K \begin{bmatrix} x & \dot{x} & \theta & \dot{\theta} \end{bmatrix}^T,
\qquad
J = \sum_{k=0}^{\infty}\left( x_k^T Q\, x_k + R\,V_k^2 \right)
```

Rời rạc hóa mô hình với chu kỳ 5 ms (`c2d`), giải bằng `dlqr`. Tính với **khối lượng xe cân thật**, không dùng 0,5 kg thiết kế.

| | Giá trị |
|---|---|
| $`Q`$ | |
| $`R`$ | |
| $`K`$ | |

| Bài thử | Ổn định sau (s) | Góc lớn nhất (°) | Xe đi xa nhất (mm) | Điện áp lớn nhất (V) |
|---|---|---|---|---|
| Thả từ 3° | | | | |
| Thả từ 5° | | | | |
| Đẩy nhẹ 5 mN·s | | | | |
| Đẩy nhẹ 10 mN·s | | | | |

<details><summary><b>Hình bổ sung: ý nghĩa của J và nghiệm Riccati</b></summary>

![Ý nghĩa J](hinh/G1.png)

*Với $`K = [4;\ 3]`$: trạng thái, lực, và điểm phạt. J là toàn bộ diện tích tô màu, bằng 16.*

![Mặt phẳng trạng thái](hinh/G2.png)

*Chỉ phản hồi vị trí thì xoáy quanh đích; phản hồi thêm vận tốc thì về thẳng.*

![Riccati](hinh/G3.png)

*Bộ hệ số khác LQR luôn phải trả nhiều hơn 16.*

![Thử trọng số](hinh/G5.png)

*Một lần dùng `thu_LQR`: tăng $`q_1`$ từ 1 lên 4 làm lực vọt lên 12 N.*

</details>

<details><summary><b>Hình bổ sung: đổi từng trọng số</b></summary>

![q1](hinh/L3.png)

*L3. Tăng $`q_1`$.*

![q2](hinh/L4.png)

*L4. Tăng $`q_2`$.*

![r](hinh/L5.png)

*L5. Đổi $`r`$.*

</details>

<details><summary><b>Sơ đồ Simulink</b></summary>

![Sơ đồ LQR](hinh/S3_LQR.png)

*Bộ LQR.*

![Tính J](hinh/S4_J.png)

*Khối tính điểm phạt J.*

</details>
