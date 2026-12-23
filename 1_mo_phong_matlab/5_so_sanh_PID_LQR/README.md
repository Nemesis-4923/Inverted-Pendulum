[⬅ Mô phỏng MATLAB](../README.md)

# So sánh PID và LQR trên mô phỏng

**Trạng thái: chưa có, chờ thiết kế xong [PID](../3_PID/README.md) và [LQR](../4_LQR/README.md).**

## 1. Mục đích

So sánh hai bộ điều khiển trong cùng điều kiện, làm cơ sở dự đoán cho kết quả [thực nghiệm](../../4_ket_qua_thuc_nghiem/README.md).

## 2. Điều kiện so sánh

Hai bộ dùng chung mô hình, chu kỳ 5 ms, bộ lọc vận tốc 20 Hz, giới hạn ±12 V, bù vùng chết và kịch bản thử. Chỉ khác luật điều khiển.

## 3. Cách chạy

## 4. Kết quả

| Bài thử | Bộ điều khiển | Thời gian ổn định (s) | Góc lớn nhất (°) | Xe đi xa nhất (mm) | Điện áp hiệu dụng (V) |
|---|---|---|---|---|---|
| Thả từ 5° | PID | | | | |
| | LQR | | | | |
| Đẩy nhẹ 10 mN·s | PID | | | | |
| | LQR | | | | |
| Điều kiện xấu (T3) | PID | | | | |
| | LQR | | | | |

## 5. Nhận xét
