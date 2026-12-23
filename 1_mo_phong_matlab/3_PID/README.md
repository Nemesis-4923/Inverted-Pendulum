[⬅ Mô phỏng MATLAB](../README.md)

# Bộ điều khiển PID

**Trạng thái: chưa thiết kế.**

> **Ý chính**
> - Bắt buộc có **vòng vị trí** bên cạnh vòng góc. Nếu chỉ điều khiển góc, gốc góc lệch 0,5° làm xe trôi hết 200 mm sau khoảng 2,2 s.

## 1. Mục đích

Thiết kế PID giữ được con lắc thẳng đứng và xe gần giữa ray, làm một trong hai bộ điều khiển để so sánh.

## 2. Mô hình và thông số

Cấu trúc đề xuất, hai vòng song song: u = PID_θ(e_θ) + PID_x(e_x). Chỉnh vòng góc trước, sau đó thêm vòng vị trí chậm hơn 5–10 lần để hai vòng không tranh nhau.

| Hệ số | K_p | K_i | K_d |
|---|---|---|---|
| Vòng góc | | | |
| Vòng vị trí | | | |

## 3. Cách chạy

## 4. Kết quả

| Bài thử | Thời gian ổn định (s) | Góc lớn nhất (°) | Xe đi xa nhất (mm) | Điện áp lớn nhất (V) |
|---|---|---|---|---|
| Thả từ 3° | | | | |
| Thả từ 5° | | | | |
| Đẩy nhẹ 5 mN·s | | | | |
| Đẩy nhẹ 10 mN·s | | | | |

## 5. Nhận xét
