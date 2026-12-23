[⬅ Phần mềm và các bài thử](../../README.md)

# Bài 4. Thử driver và động cơ

Chương trình: `bai4_test_motor.ino`

> **Ý chính**
> - Động cơ phải quay được hai chiều và quan trọng hơn là **luôn dừng được**.
> - Mô phỏng: chương trình chạy đúng hai chiều, dừng đúng khi có lệnh. An toàn phần cứng phải thử trên mạch thật.
> - Yếu tố then chốt là **bước 1 và 2**: trục không được nhúc nhích khi Mega chưa có điện hoặc đang nạp chương trình.

## 1. Mục đích

- Xác nhận driver BTS7960 điều khiển được động cơ theo hai chiều.
- Xác nhận động cơ **dừng được** bằng lệnh, bằng nút dừng khẩn, và **không tự chạy** khi Mega chưa có điện hoặc đang nạp chương trình.
- Kiểm tra nguồn khi đảo chiều đột ngột, là lúc dòng lớn nhất (khoảng 2,6 A theo tính toán).

## 2. Nội dung thử

Đặt điện áp lên động cơ từ Serial Monitor và đọc số xung Hall để biết động cơ có quay, quay chiều nào, nhanh bao nhiêu. Mỗi lần chạy tự dừng sau tối đa 2 giây. Khi thử đảo chiều, Mega đo điện áp nguồn qua cầu chia như bài 2.

**Các bước và tiêu chí đạt:**

| # | Thực hiện | Đạt khi |
|---|---|---|
| 1 | Rút dây 16 khỏi A0, chưa cắm USB. Bật 12 V, đo EN–GND và M+–M− | EN < 0,5 V; M+–M− ≈ 0 V; trục đứng yên |
| 2 | Tắt 12 V, cắm lại dây 16. Cắm USB, bật 12 V, nạp chương trình | Trục không nhúc nhích trong lúc nạp |
| 3 | `h`, quay tay **trục ra** đúng 10 vòng, lấy số đếm chia 10 | Ghi vào `HALL_CPR_OUT` trong `config.h`, nạp lại |
| 4 | `v 3 1000`, rồi `v -3 1000` | Quay hai chiều, số đếm trái dấu, `loi` = 0 |
| 5 | `v 3 2000`, giữa chừng gửi `x` | Dừng ngay |
| 6 | `v 3 2000`, giữa chừng nhấn nút dừng khẩn | Dừng |
| 7 | `d` | Ghi vùng chết hai chiều, ba lần |
| 8 | `r 12` | `min` ≥ 11 V, `max` < 20 V |

## 3. Thiết bị

| Thiết bị | SL | Vai trò trong bài |
|---|---|---|
| Driver BTS7960 (IBT-2) | 1 | Đối tượng thử |
| Động cơ JGA25-370, có Hall | 1 | Đối tượng thử |
| Nguồn 12 VDC, nút dừng khẩn | 1 | Cấp và cắt điện cho driver |
| Tụ 1000 µF / 25 V (C1) | 1 | Ổn định điện áp sát driver |
| Điện trở 10 kΩ | 1 | Giữ driver tắt khi Mega chưa điều khiển |
| Điện trở 2,2 kΩ | 4 | Cầu chia đo nguồn |
| Arduino Mega 2560, laptop | 1 | Phát PWM, đọc Hall |
| Đồng hồ vạn năng | 1 | Đo EN, M+–M− |

**Tháo encoder ra. Kẹp chặt động cơ xuống bàn, tháo puli và đai, để tay gần nút dừng khẩn.**

## 4. Cách kết nối

> ⚠️ Dây **xanh dương của Hall là cực dương**, ngược với encoder Omron (xanh là 0 V).
> ⚠️ Màu dây động cơ lấy từ trang bán hàng ([Abra](https://abra-electronics.com/electromechanical/motors/gear-motors/metal-gearmotors/jga25-370-series/jga25-370-e.html), [manuals.plus](https://manuals.plus/asin/B0CG4DGQF6)), phải kiểm lại: hai cực động cơ đo với nhau được khoảng 9 Ω.
> ⚠️ Số chân 1–8 của IBT-2: đối chiếu với chữ in trên module.

| Nhóm | Dây | Từ | Đến |
|---|---|---|---|
| Động lực | 1, 2 | Nguồn (+) → nút dừng khẩn (NC) | B+ của IBT-2 |
| | 3 | Nguồn (−) | B− của IBT-2 |
| | C1 | Chân dương vào B+ | Chân âm vào B−, sát module |
| | 4, 5 | M+, M− | Hai cực động cơ (đỏ, trắng) |
| Điều khiển | 6 | D11 | 1 RPWM |
| | 7 | D12 | 2 LPWM |
| | 8 | D8 | 3 R_EN **và** 4 L_EN, kèm 10 kΩ xuống GND |
| | 9, 10 | GND, 5V | 8 GND, 7 VCC |
| Hall | 11, 12 | 5V, GND | Xanh dương, đen |
| | 13, 14 | D20, D21 | Vàng, xanh lá |
| Đo nguồn | 15 | Nguồn (+) | Ba điện trở 2,2 kΩ nối tiếp |
| | 16 | Cuối ba điện trở | A0; và qua điện trở 2,2 kΩ thứ tư xuống GND |
| | 17 | Nguồn (−) | GND của Mega |

Mega có nhiều chân 5V và GND, chân nào cũng dùng được (thêm 5V ở cạnh D22, D23).

## 5. Sơ đồ

![Hình 4. Sơ đồ nối dây bài 4](so_do.png)

*Hình 4. Sơ đồ nối dây bài 4 và bài 5.*

## 6. Kết quả

### 6.1 Mô phỏng (động cơ giả, thông số giả định)

| Lệnh | Kết quả |
|---|---|
| `v 3 1000` | 686 đếm/s, số đếm dương, 0 lỗi |
| `v -12 800` | −4146 đếm/s, số đếm âm, 0 lỗi |
| Gửi `x` khi đang chạy | Dừng, báo `da dung` |
| `d` | +1,45 V và −1,45 V |
| `r 12` | `min` 11,33 V; `max` 11,95 V (nội trở nguồn giả định 0,3 Ω) |

### 6.2 Phần cứng thật

Ngày đo: ……

| Đại lượng | Kết quả |
|---|---|
| EN–GND và M+–M− khi chưa cắm USB (V) | |
| Trục khi nạp chương trình (đứng yên / nhúc nhích) | |
| Số đếm Hall sau 10 vòng → `HALL_CPR_OUT` | |
| Tốc độ ở +3 V / −3 V (đếm/s) | |
| Dừng bằng lệnh / bằng nút dừng khẩn | |
| Vùng chết chiều dương, 3 lần (V) | |
| Vùng chết chiều âm, 3 lần (V) | |
| `min` / `max` khi đảo chiều (V) | |

## 7. Nhận xét

**Từ mô phỏng:** chương trình điều khiển đúng hai chiều, dừng đúng khi có lệnh và đo được điện áp nguồn lúc đảo chiều. Các con số thuộc về động cơ giả, **không phải** dự đoán cho động cơ thật. Bước 1, 2 và 6 phụ thuộc phần cứng nên mô phỏng không kiểm tra được.

**Phần cứng thật:** *chưa có số đo; bổ sung sau khi điền bảng 6.2.* Cần trả lời:

- Driver có luôn tắt khi Mega chưa điều khiển không? Đây là điều kiện an toàn, không đạt thì không làm tiếp.
- `HALL_CPR_OUT` có gần 194 không? (Hall 11 xung × 4 × hộp số 4,4; chỉ để đối chiếu, **không điền thay số đo**.)
- Vùng chết hai chiều có lệch nhau không?
- Nguồn có giữ được ≥ 11 V khi đảo chiều không?

Đạt thì giữ nguyên mạch, chuyển sang [bài 5](../bai5_test_step/README.md).

<details><summary><b>Khi không đạt</b></summary>

| Hiện tượng | Nguyên nhân thường gặp | Cách kiểm tra |
|---|---|---|
| Bước 1 trục quay hoặc EN > 0,5 V | Thiếu 10 kΩ, hoặc module có sẵn điện trở kéo lên | Tắt nguồn, đo điện trở EN–VCC trên module |
| Không quay, không có tiếng | EN không lên 5 V, hoặc nút dừng khẩn đang nhấn | Đo EN và B+ khi chạy `v 3 2000` |
| Quay nhưng `dem Hall 0` | Hall chưa có nguồn hoặc sai dây | Đo xanh dương–đen phải có 5 V |
| Chỉ quay một chiều | Đứt dây 6 hoặc 7 | Đo RPWM, LPWM |
| `min` dưới 11 V | Nguồn yếu hoặc dây nhỏ | Đo ngay tại cọc nguồn |
</details>
