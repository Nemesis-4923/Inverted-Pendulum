[⬅ Phần mềm và các bài thử](../../README.md)

# Bài 2. Thử nguồn 12 V và nút dừng khẩn

Chương trình: `bai2_test_supply.ino`

> **Ý chính**
> - Nhả nút dừng khẩn làm tụ 1000 µF nạp đột ngột, có thể **kéo sụt nguồn của encoder** và làm mất gốc đo.
> - Cần đo: điện áp thấp nhất phải **≥ 6 V**. Dưới mức 4,75 V encoder ngừng hoạt động đúng.
> - Yếu tố then chốt là tụ phải **xả hết (khoảng 30 giây)** trước mỗi lần đo, nếu không kết quả đẹp hơn thực tế.

## 1. Mục đích

- Kiểm tra nguồn 12 V và tiếp điểm NC của nút dừng khẩn có đúng yêu cầu thiết kế.
- Xác định điện áp cấp cho encoder **sụt tới đâu khi nhả nút dừng khẩn**, để biết encoder có bị tắt và mất gốc đo hay không.

## 2. Nội dung thử

Encoder và driver dùng chung nguồn 12 V. Khi nhả nút dừng khẩn, tụ C1 (1000 µF) đang rỗng được nạp đột ngột nên kéo điện áp nguồn xuống trong thời gian ngắn. Đồng hồ không bắt kịp hiện tượng này, vì vậy dùng Mega đo qua cầu chia điện áp, khoảng 13 µs một mẫu, và ghi lại giá trị nhỏ nhất.

**Các bước và tiêu chí đạt:**

| # | Thực hiện | Đạt khi |
|---|---|---|
| 1 | Đọc nhãn nguồn | 12 V DC, ≥ 3 A |
| 2 | Chưa cấp điện, đo thông mạch hai cực của nút | Thông khi nhả, hở khi nhấn |
| 3 | Cắm USB, nạp chương trình, bật 12 V, đo nguồn bằng đồng hồ | 11,4–12,6 V |
| 4 | Gửi `c 12.05` (thay bằng số trên đồng hồ), rồi `m` | Khớp đồng hồ trong 0,1 V |
| 5 | **Nhấn và giữ** nút, đo B+ bằng đồng hồ | Sau khoảng 30 giây còn < 1 V |
| 6 | Vẫn nhấn nút, gửi `t`, rồi **nhả nút** trong vòng 10 giây | `min` ≥ 6 V |
| 7 | Lặp lại bước 5–6 thêm hai lần | `min` ≥ 6 V cả ba lần |

Mức 6 V là đề xuất, lấy dư so với mức tối thiểu 4,75 V của encoder (5 V − 5 %, datasheet Omron).

## 3. Thiết bị

| Thiết bị | SL | Vai trò trong bài |
|---|---|---|
| Nguồn 12 VDC | 1 | Đối tượng thử |
| Nút dừng khẩn, tiếp điểm NC | 1 | Đối tượng thử |
| Tụ 1000 µF / 25 V (C1) | 1 | Tạo dòng nạp như trong mạch thật |
| Điện trở 2,2 kΩ | 4 | Cầu chia 4:1, đưa 12 V xuống 3 V |
| Điện trở 10 kΩ | 1 | Xả C1 khi nhấn nút |
| Arduino Mega 2560, laptop | 1 | Đo và ghi điện áp |
| Đồng hồ vạn năng | 1 | Hiệu chỉnh, đo B+ |

Chưa cần driver, động cơ, encoder.

## 4. Cách kết nối

> ⚠️ C1 phải đúng cực. Cắm USB **trước**, bật 12 V **sau**.

| Dây | Từ | Đến |
|---|---|---|
| 1 | Nguồn (+) | Nút dừng khẩn, cực NC thứ nhất |
| 2 | Nút dừng khẩn, cực NC thứ hai | Chân **dương** của C1 và một đầu điện trở 10 kΩ (điểm B+) |
| 3 | Nguồn (−) | Chân âm của C1, đầu kia của 10 kΩ, GND của Mega |
| 4 | Nguồn (+), **trước** nút dừng khẩn | Ba điện trở 2,2 kΩ nối tiếp |
| 5 | Cuối ba điện trở | A0; và qua điện trở 2,2 kΩ thứ tư xuống GND |

Dây 4 lấy điện ở đúng chỗ sẽ cấp cho encoder, nên điện áp đo được cũng là điện áp encoder nhận.

## 5. Sơ đồ

![Hình 2. Sơ đồ nối dây bài 2](so_do.png)

*Hình 2. Sơ đồ nối dây bài 2.*

## 6. Kết quả

### 6.1 Mô phỏng

Mô phỏng chỉ kiểm tra **chương trình đo**, không dự đoán được nguồn thật. Cho sụt giả 5,5 V trong 2 ms:

| Đại lượng | Đặt | Chương trình đo được |
|---|---|---|
| Điện áp nhỏ nhất | 5,50 V | 5,49 V |
| Thời gian dưới 6 V | 2000 µs | 1996 µs |

### 6.2 Phần cứng thật

Ngày đo: …… · Nhãn nguồn: …… V, …… A

| Đại lượng | Lần 1 | Lần 2 | Lần 3 |
|---|---|---|---|
| Điện áp nguồn không tải (V) | | | |
| B+ sau 30 giây nhấn nút (V) | | | |
| `min` khi nhả nút (V) | | | |
| Thời gian dưới 10 V (µs) | | | |
| Thời gian dưới 6 V (µs) | | | |

## 7. Nhận xét

**Từ mô phỏng và tính toán:**

- Chương trình bắt được cú sụt cỡ mili giây với sai số 0,01 V và 4 µs, đủ dùng cho bài này.
- Nguồn 3 A cần khoảng 4 ms để nạp C1 từ 0 lên 12 V ($`t = CV/I`$), nên nếu có sụt thì thời gian sụt vào cỡ mili giây.
- C1 xả qua 10 kΩ với hằng số thời gian 10 giây, cần khoảng 25 giây để xuống dưới 1 V. Nhả nút sớm hơn thì tụ chưa rỗng và kết quả sẽ tốt hơn thực tế.

**Phần cứng thật:** *chưa có số đo; bổ sung sau khi điền bảng 6.2.* Cần trả lời:

| Nếu thấy | Kết luận |
|---|---|
| `min` ≥ 6 V | Encoder không bị tắt khi nhả nút |
| `min` < 6 V | Vẫn dùng được, nhưng việc đặt lại gốc là bắt buộc |
| Nguồn tự ngắt, hoặc nhãn < 3 A | Đổi nguồn, nên chọn 12 V / 5 A |

Dù kết quả thế nào, vẫn giữ quy tắc vận hành: nhấn nút dừng khẩn xong thì đặt lại gốc.
