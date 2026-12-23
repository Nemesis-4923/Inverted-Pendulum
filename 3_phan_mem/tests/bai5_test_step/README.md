[⬅ Phần mềm và các bài thử](../../README.md)

# Bài 5. Đo thông số động cơ

Chương trình: `bai5_test_step.ino`

> **Ý chính**
> - Đo **K_e, vùng chết, τ_m, R** của động cơ thật để thay các số đang giả định trong mô hình.
> - Mô phỏng: phương pháp tìm lại đúng thông số đã đặt, sai số không quá 5 %.
> - Yếu tố then chốt là khớp **đường thẳng ω theo V**: độ dốc cho K_e, giao điểm cho vùng chết.

## 1. Mục đích

Đo bốn thông số của động cơ thật để thay các giá trị giả định trong mô hình toán: hằng số sức điện động **K_e**, vùng chết **V_dz**, hằng số thời gian cơ **τ_m** và điện trở phần ứng **R**.

## 2. Nội dung thử

**Trước khi bắt đầu:** `HALL_CPR_OUT` trong `config.h` là số đã đo ở bài 4, `V_SUPPLY` là điện áp nguồn đo được.

### 2.1 Đáp ứng bước, tìm K_e, V_dz, τ_m

Đặt điện áp đột ngột từ 0 lên V, ghi góc quay mỗi 1 ms trong 600 ms.

1. Nạp `bai5_test_step.ino`.
2. Gửi `s 3`, `s 6`, `s 9`, `s 12`, `s -3`, `s -6`, `s -9`, `s -12`, mỗi mức ba lần.
3. Gửi `p` khi muốn lấy dữ liệu CSV của lần cuối để vẽ đồ thị.

Cách tính: ở tốc độ xác lập, bỏ qua ma sát nhớt,

```math
\omega = \frac{V - V_{dz}}{K_e},
\qquad
\omega = 2\pi\,\frac{n}{N_{Hall}}
```

trong đó $`n`$ là tốc độ đọc được (đếm/s), $`N_{Hall}`$ là `HALL_CPR_OUT`,

nên vẽ $`\omega`$ theo $`V`$ được một đường thẳng: $`K_e`$ = 1 / độ dốc, $`V_{dz}`$ là giao điểm với trục $`V`$.

Hằng số τ không tính từ vận tốc, vì mỗi mili giây Hall chỉ có khoảng 4 đếm, lấy sai phân sẽ rất thô. Góc quay sau bước điện áp là

```math
q(t) = \omega_0\,(t - \tau) + \omega_0\,\tau\, e^{-t/\tau}
```

Khi $`t`$ lớn, đường này thành đường thẳng cắt trục thời gian đúng tại $`t = \tau`$, nên chương trình khớp đoạn 300–600 ms rồi lấy giao điểm.

### 2.2 Giữ trục, tìm R

Khi trục bị giữ, sức điện động bằng 0 nên $`R = V/I`$. Cách này tốt hơn ohm kế, vì điện trở tiếp xúc của chổi than thay đổi theo dòng.

1. Tắt nguồn, mắc ampe kế (thang 10 A) nối tiếp dây 4.
2. Nạp lại chương trình bài 4. Giữ chặt trục ra, gửi `v 3 2000`, đọc dòng I.
3. Lặp lại ở 5 vị trí trục, lấy trung bình.

**Tiêu chí đạt:** có đủ bốn thông số; ba lần đo cùng mức lệch nhau không quá 10 %.

## 3. Thiết bị

Như [bài 4](../bai4_test_motor/README.md#3-thiết-bị). Mục 2.2 dùng thêm thang đo dòng 10 A của đồng hồ.

## 4. Cách kết nối

Giữ nguyên mạch bài 4, không đổi dây nào; [bảng nối dây ở đây](../bai4_test_motor/README.md#4-cách-kết-nối). Riêng mục 2.2: tháo dây 4, nối M+ → ampe kế → cực động cơ.

## 5. Sơ đồ

![Hình 5. Sơ đồ nối dây bài 5](so_do.png)

*Hình 5. Sơ đồ nối dây bài 5, giống bài 4.*

## 6. Kết quả

### 6.1 Mô phỏng (động cơ giả, thông số giả định)

| V | Tốc độ (đếm/s) | ω (rad/s) | τ (ms) |
|---|---|---|---|
| 3 | 685,1 | 22,2 | 40,2 |
| 6 | 1826,5 | 59,3 | 40,2 |
| 9 | 2974,4 | 96,5 | 40,8 |
| 12 | 4144,2 | 134,5 | 41,9 |
| −12 | −4144,5 | −134,5 | 41,4 |

| Thông số | Đặt vào động cơ giả | Tìm lại | Sai số |
|---|---|---|---|
| K_e | 0,080 V·s/rad | 0,080 V·s/rad | < 1 % |
| V_dz | 1,20 V | 1,23 V | 3 % |
| τ | 40 ms | 40,2–41,9 ms | ≤ 5 % |

### 6.2 Phần cứng thật

Ngày đo: …… · `V_SUPPLY` = …… V · `HALL_CPR_OUT` = ……

| V | Tốc độ (đếm/s) | ω (rad/s) | τ lần 1 | lần 2 | lần 3 |
|---|---|---|---|---|---|
| 3 | | | | | |
| 6 | | | | | |
| 9 | | | | | |
| 12 | | | | | |
| −3 | | | | | |
| −6 | | | | | |
| −9 | | | | | |
| −12 | | | | | |

| Vị trí trục | 1 | 2 | 3 | 4 | 5 | Trung bình |
|---|---|---|---|---|---|---|
| I (A) | | | | | | |
| R = 3 / I (Ω) | | | | | | |

| Thông số | Đang dùng trong mô hình | Đo được |
|---|---|---|
| K_e (quy về trục ra) | 0,080 V·s/rad (tính từ datasheet) | |
| V_dz | 1,2 V (giả định) | |
| τ_m | 30–50 ms (giả định) | |
| R | 9,23 Ω (tính từ datasheet) | |

## 7. Nhận xét

**Từ mô phỏng:**

- Phương pháp tìm lại đúng các thông số đã đặt, sai số không quá 5 %, nên dùng được cho động cơ thật.
- V_dz lấy từ đường thẳng (1,23 V) sát giá trị đặt hơn lệnh `d` của bài 4 (1,45 V), vì lệnh `d` phải đợi trục quay đủ nhanh mới nhận ra. Dùng giá trị từ đường thẳng để bù vùng chết.
- Đây là kiểm chứng phương pháp, không phải kết quả về động cơ thật.

**Phần cứng thật:** *chưa có số đo; bổ sung sau khi điền bảng 6.2.* Cần trả lời:

- Các điểm (V, ω) có nằm trên một đường thẳng không? Hai chiều quay có giống nhau không?
- Bốn thông số lệch bao nhiêu so với giá trị đang dùng?
- Tính lại $`m_{qd} = \tau_m F_s / v_{nl}`$ và cập nhật mô hình trước khi thiết kế PID, LQR.
