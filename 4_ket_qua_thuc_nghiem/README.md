[⬅ Trang chính](../README.md)

# 4. Kết quả thực nghiệm

**Trạng thái: chưa có số đo.** Bảng bên dưới điền dần khi thử.

| Thư mục | Để gì |
|---|---|
| [du_lieu](du_lieu/README.md) | File CSV ghi từ Mega |
| [hinh](hinh/README.md) | Đồ thị, ảnh lắp mạch, liên kết video |

## 1. Thử từng phần tử (Chương 4)

Số đo ghi trong README của từng bài; bảng này chỉ tóm tắt.

| Bài | Kết luận | Ngày |
|---|---|---|
| [1. Khả năng đếm của Mega](../3_phan_mem/tests/bai1_test_isr_load/README.md) | | |
| [2. Nguồn và nút dừng khẩn](../3_phan_mem/tests/bai2_test_supply/README.md) | | |
| [3. Hai encoder](../3_phan_mem/tests/bai3_test_encoder/README.md) | | |
| [4. Driver và động cơ](../3_phan_mem/tests/bai4_test_motor/README.md) | | |
| [5. Thông số động cơ](../3_phan_mem/tests/bai5_test_step/README.md) | | |

## 2. Nhận dạng thông số hệ (Chương 4)

| Thông số | Dùng trong mô phỏng | Đo được | Chênh lệch |
|---|---|---|---|
| Khối lượng xe M | 0,50 kg | | |
| α | 0,513 N/V | | |
| β + b | 7,79 N·s/m | | |
| Vùng chết | 1,2 V | | |

## 3. So sánh PID và LQR trên mô hình thật (Chương 6)

Mỗi kịch bản lặp ít nhất 5 lần, ghi **trung bình ± độ lệch chuẩn** và số lần thành công, không chỉ lần tốt nhất.

| Mã | Kịch bản |
|---|---|
| S1 | Giữ cân bằng 30 giây trở lên |
| S2 | Thả từ góc lệch 3°, 5° |
| S3a | Cộng xung điện áp vào động cơ khi đang cân bằng |
| S3b | Lệch gốc góc 0,5°, 1° |
| S3c | Gõ nhẹ vào thanh |
| S3d | Thêm khối lượng ở đầu thanh |
| S4 | Xe bám theo vị trí đặt |
| S5 | An toàn. **Thử trước mọi kịch bản khác** |

| Kịch bản | Bộ điều khiển | Thời gian ổn định (s) | Góc lớn nhất (°) | Xe đi xa nhất (mm) | Điện áp hiệu dụng (V) | Thành công |
|---|---|---|---|---|---|---|
| S1 | PID | | | | | /5 |
| S1 | LQR | | | | | /5 |
| S2, 3° | PID | | | | | /5 |
| S2, 3° | LQR | | | | | /5 |
| S3a | PID | | | | | /5 |
| S3a | LQR | | | | | /5 |
| S4 | PID | | | | | /5 |
| S4 | LQR | | | | | /5 |

## 4. Nhận xét

*Viết khi có số liệu: PID và LQR khác nhau ở đâu, có khớp với mô phỏng không, vì sao lệch.*
