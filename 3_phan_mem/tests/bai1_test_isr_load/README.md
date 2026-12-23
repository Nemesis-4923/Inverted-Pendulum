[⬅ Phần mềm và các bài thử](../../README.md)

# Bài 1. Thử khả năng đếm xung của Arduino Mega

Chương trình: `bai1_test_isr_load.ino`

> **Ý chính**
> - Mega phải đếm đủ khoảng **42 600 cạnh/s** mà vẫn kịp vòng điều khiển 5 ms. Kết quả quyết định giữ Mega hay đổi vi điều khiển.
> - Mô phỏng: **đạt**, còn dư khoảng 25 %, CPU rảnh 73 %.
> - Yếu tố then chốt là ngắt encoder vị trí phải vào kịp trong **9,1 µs**. Vào trễ thì đếm sai mà không có cảnh báo.

## 1. Mục đích

Xác định Arduino Mega 2560 có đếm đủ xung của hai encoder ở tốc độ cao nhất của hệ, đồng thời vẫn chạy kịp vòng điều khiển 5 ms hay không. Kết quả quyết định **giữ Mega hay đổi vi điều khiển**, nên làm trước mọi bài khác.

## 2. Nội dung thử

Tốc độ xấu nhất của hệ là khi thanh đổ ở 12 rad/s (15 300 cạnh/s) cùng lúc xe chạy 0,91 m/s (27 300 cạnh/s), tổng khoảng 42 600 cạnh/s. Quay tay không tạo được tốc độ này, nên Mega **tự phát hai tín hiệu encoder giả** bằng Timer3 và Timer5. Vì biết chính xác số xung đã phát nên so được với số xung đếm được.

Trong lúc đếm, Mega chạy một tải tương đương vòng điều khiển: đọc encoder, lọc vận tốc, tính LQR, đặt PWM, gửi 37 byte mỗi 5 ms. Mỗi mức tốc độ thử với hai độ lệch pha giữa A và B: 90° (lý tưởng) và 45° (xấu nhất Omron cho phép, 90° ± 45°).

**Các bước:**

1. Nối dây theo mục 4, nạp chương trình.
2. Mở Serial Monitor, 500000 baud, Newline.
3. Gửi `g`, chờ khoảng 15 giây, chép bảng kết quả.

**Tiêu chí đạt**, xét ở mức 1.00 với cả hai độ lệch pha:

| Đại lượng | Yêu cầu | Cột trong bảng in ra |
|---|---|---|
| Sai lệch số đếm | ≤ 3 đếm | `goc_lech`, `vitri_lech` |
| Số lỗi phát hiện | 0 | `loi_goc`, `loi_vitri` |
| CPU rảnh | > 50 % | `CPU_ranh_%` |
| Độ lệch nhịp 5 ms | ≤ 50 µs | `do_lech_nhip_us` |
| Số nhịp bị lỡ | 0 | `lo_nhip` |

Đạt cả năm thì cột `ket_qua` ghi `DAT`.

## 3. Thiết bị

| Thiết bị | SL | Vai trò trong bài |
|---|---|---|
| Arduino Mega 2560 | 1 | Vừa phát tín hiệu giả, vừa đếm |
| Dây cắm | 2 | Đưa tín hiệu giả vào chân encoder vị trí |
| Laptop, cáp USB | 1 | Cấp nguồn, nhận kết quả |

## 4. Cách kết nối

> ⚠️ **Tháo encoder, shield và driver khỏi Mega.** Ở bài này D2, D3 là ngõ ra; encoder còn nối sẽ gây ngắn mạch.

| Dây | Từ | Đến | Tín hiệu |
|---|---|---|---|
| 1 | D46 | D18 | Kênh A giả của encoder vị trí |
| 2 | D45 | D19 | Kênh B giả của encoder vị trí |

Encoder góc không cần dây: Timer3 phát thẳng ra D2, D3, cũng chính là hai chân đang đếm.

## 5. Sơ đồ

![Hình 1. Sơ đồ nối dây bài 1](so_do.png)

*Hình 1. Sơ đồ nối dây bài 1.*

## 6. Kết quả

### 6.1 Mô phỏng (simavr, ATmega2560 16 MHz)

| Mức | Tổng cạnh/s | Pha | Lệch góc | Lệch vị trí | CPU rảnh | Lệch nhịp | Kết quả |
|---|---|---|---|---|---|---|---|
| 1.00 | 42 607 | 90° | −1 | 0 | 73,1 % | 20 µs | Đạt |
| 1.00 | 42 607 | 45° | 0 | 0 | 73,1 % | 16 µs | Đạt |
| 1.25 | 53 315 | 45° | 0 | −1 | 68,2 % | 20 µs | Đạt |
| 1.50 | 63 981 | 90° | 0 | −1 | 64,0 % | 12 µs | Đạt |
| 1.50 | 63 981 | 45° | 0 | **−730** | 64,0 % | 12 µs | Mất xung |
| 2.00 | 85 230 | 90° | −1 | 0 | 54,3 % | 20 µs | Đạt |

### 6.2 Phần cứng thật

Ngày đo: ……

| Mức | Pha | Lệch góc | Lệch vị trí | CPU rảnh | Lệch nhịp | Lỡ nhịp | Kết quả |
|---|---|---|---|---|---|---|---|
| 1.00 | 90° | | | | | | |
| 1.00 | 45° | | | | | | |
| 1.25 | 45° | | | | | | |
| 1.50 | 45° | | | | | | |

## 7. Nhận xét

**Từ mô phỏng:**

- Mega đáp ứng yêu cầu ở trường hợp xấu nhất, còn dư ít nhất 25 % về tốc độ.
- Giới hạn là **thời gian chờ của ngắt vị trí**, không phải năng lực tính toán: ở mức 1.50 CPU vẫn rảnh 64 % mà đã sai. Cách đếm ×2 ngắt ở cạnh A rồi đọc mức B; ngắt vào trễ tới khi B đã đổi mức thì bộ đếm trừ thay vì cộng. Ở mức 1.00, pha 45°, khoảng thời gian cho phép chỉ 9,1 µs.
- Lỗi này **không được cờ lỗi nào báo** (`loi_vitri` vẫn bằng 0), nên phải bảo đảm từ khâu thiết kế.
- Gửi dữ liệu bằng `Serial.write()` (dùng ngắt) làm kênh vị trí sai 195 trong 27 313 đếm ở mức 1.00, pha 45°. Gửi từng byte trong `loop()` thì đủ. Firmware điều khiển phải dùng cách thứ hai.

**Phần cứng thật:** *chưa có số đo; bổ sung sau khi điền bảng 6.2.* Cần trả lời:

- Mức 1.00 có đạt ở cả hai pha không? Nếu không, kiểm tra lại hai dây cắm, chạy lại, rồi mới xét ESP32.
- Mức cao nhất còn đạt là bao nhiêu, chênh với mô phỏng ra sao?
