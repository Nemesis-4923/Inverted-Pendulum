[⬅ Mô phỏng MATLAB](../README.md)

# Bộ điều khiển PID

> **Ý chính**
> - **P** quyết định độ nhanh, **D** dập dao động, **I** xóa sai lệch do lực nhiễu không đổi.
> - Trên xe 1 kg, $`K_p = 4`$, $`K_d = 3`$ cho đáp ứng không vọt lố, ổn định sau 2,9 s.
> - Đây là **ví dụ học trên xe 1 kg, chưa phải bộ PID của con lắc**. Bộ PID của đồ án chưa thiết kế.

## 1. Mục đích

Hiểu vai trò của từng thành phần P, I, D trên một đối tượng đơn giản, trước khi áp dụng cho con lắc.

## 2. Nội dung mô phỏng

Xe khối lượng $`M = 1`$ kg, ma sát $`b = 1`$ N·s/m, cần chạy tới vị trí $`x_d = 1`$ m:

```math
M\dot{v} = F + d - b v, \qquad \dot{x} = v
```

```math
F = K_p\,e + K_i\int_0^t e\,dt - K_d\,v, \qquad e = x_d - x
```

Thành phần D lấy theo vận tốc $`v`$ thay cho $`\dot{e}`$ để lực không giật khi đổi vị trí đặt.

**Cách chạy:** tải [3_PID_LQR_Basics.zip](<../4_LQR/3_PID_LQR_Basics(Cart 1kg).zip>), chạy `run_Hoc.m`.

## 3. Kết quả

### 3.1 Chỉ có P

![Chỉ có P](hinh/P1.png)

*Hình 1. Tăng $`K_p`$: nhanh hơn nhưng vọt lố và dao động mạnh hơn.*

### 3.2 Thêm D

![Thêm D](hinh/P2.png)

*Hình 2. Giữ $`K_p = 4`$, tăng $`K_d`$: dao động mất dần.*

### 3.3 Thêm I

![Thêm I](hinh/P3.png)

*Hình 3. Lực nhiễu −1 N đặt vào lúc 8 s. Không có I, xe lệch vĩnh viễn.*

| Bộ hệ số | Vọt lố | Ổn định sau | Lực lớn nhất |
|---|---|---|---|
| $`K_p = 4`$ | 44 % | 7,1 s | 4 N |
| $`K_p = 16`$ | 67 % | 7,3 s | 16 N |
| $`K_p = 4,\ K_d = 1`$ | 16 % | 4,0 s | 4 N |
| $`K_p = 4,\ K_d = 3`$ | **0 %** | **2,9 s** | 4 N |
| $`K_p = 4,\ K_d = 6`$ | 0 % | 6,4 s | 4 N |

## 4. Nhận xét

- **Tăng P không làm hệ ổn định sớm hơn.** $`K_p`$ từ 4 lên 16 thì lực tăng 4 lần, nhưng thời gian ổn định gần như không đổi vì xe dao động nhiều hơn.
- **D có mức vừa đủ.** Tỉ số tắt dần của hệ này là

```math
\zeta = \frac{b + K_d}{2\sqrt{K_p M}}
```

  $`K_d = 3`$ cho $`\zeta = 1`$, tức là nhanh nhất mà không vọt lố. $`K_d = 6`$ hãm quá tay nên chậm hơn gấp đôi.
- **I cần khi có lực kéo lệch không đổi.** Không có I, xe dừng lệch $`d/K_p = 1/4 = 0{,}25`$ m (Hình 3, đường xanh ở 0,75 m). Có I thì về đúng đích, đổi lại vọt lố 17 % với $`K_i = 1`$ và 47 % với $`K_i = 4`$.

## 5. Áp dụng cho con lắc

Con lắc có hai đại lượng cần giữ nhưng chỉ một đầu vào, nên dùng hai vòng song song (đề xuất):

```math
V = \mathrm{PID}_\theta(e_\theta) + \mathrm{PID}_x(e_x)
```

Chỉnh vòng góc trước, sau đó thêm vòng vị trí chậm hơn 5–10 lần để hai vòng không tranh nhau. Vì sao bắt buộc có vòng vị trí: xem [yêu cầu điều khiển](../1_mo_hinh_he_ho/yeu_cau_dieu_khien.md#4-nhận-xét).

| Hệ số | $`K_p`$ | $`K_i`$ | $`K_d`$ |
|---|---|---|---|
| Vòng góc | | | |
| Vòng vị trí | | | |

| Bài thử | Ổn định sau (s) | Góc lớn nhất (°) | Xe đi xa nhất (mm) | Điện áp lớn nhất (V) |
|---|---|---|---|---|
| Thả từ 3° | | | | |
| Thả từ 5° | | | | |
| Đẩy nhẹ 5 mN·s | | | | |
| Đẩy nhẹ 10 mN·s | | | | |

<details><summary><b>Hình bổ sung và sơ đồ Simulink</b></summary>

![Ba thành phần](hinh/P4.png)

*Lực của từng thành phần. Sau khi có nhiễu, I tăng dần tới đúng 1 N để cân bằng, còn P và D về 0.*

![Sơ đồ PID](hinh/S1_PID.png)

*Bộ PID.*

![Xe 1 kg](hinh/S2_Xe.png)

*Mô hình xe 1 kg.*

</details>
