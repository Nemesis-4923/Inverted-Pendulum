[⬅ Trang chính](../README.md)

# 1. Mô phỏng MATLAB

| Thư mục | Trả lời câu hỏi | Chương | Trạng thái |
|---|---|---|---|
| [1_mo_hinh_he_ho](1_mo_hinh_he_ho/README.md) | Hệ mất ổn định nhanh cỡ nào, có điều khiển được không? | 2 | Có mô hình và số kiểm tra; chờ file MATLAB |
| [2_dong_co_encoder](2_dong_co_encoder/README.md) | Động cơ và encoder đã chọn có đáp ứng được không? | 3 | Có tóm tắt; chờ file MATLAB |
| [3_PID](3_PID/README.md) | PID giữ cân bằng tốt tới đâu? | 5 | Chưa thiết kế |
| [4_LQR](4_LQR/README.md) | LQR giữ cân bằng tốt tới đâu? | 5 | Chưa thiết kế |
| [5_so_sanh_PID_LQR](5_so_sanh_PID_LQR/README.md) | Bộ nào tốt hơn, trong điều kiện nào? | 5 | Chưa có |

Mỗi thư mục chứa file chạy (`.m`, `.slx`), hình kết quả và một `README.md` theo khung: **Mục đích → Mô hình và thông số → Cách chạy → Kết quả → Nhận xét**.

## Thông số dùng chung

Mọi mô phỏng dùng cùng một bộ thông số. Khi có số đo thật thì sửa bảng này trước, rồi chạy lại.

| Đại lượng | Ký hiệu | Giá trị | Nguồn |
|---|---|---|---|
| Chiều dài thanh | L | 0,400 m | Đo |
| Khối lượng thanh | m | 0,0872 kg | Đo |
| Trục quay tới trọng tâm | l_c | 0,207 m | Tính, với đầu thanh cách trục quay 7 mm theo CAD |
| Mômen quán tính quanh trục quay | I_p | 4,90 × 10⁻³ kg·m² | Tính |
| Khối lượng xe | M | 0,50 kg (thiết kế); khoảng 0,25 kg (ước lượng) | Cân lại sau khi lắp |
| Bán kính puli | r | 6,37 mm | GT2, 20 răng |
| Hệ số lực – điện áp | α | 0,513 N/V | Tính từ datasheet |
| Hệ số cản do sức điện động | β | 6,79 N·s/m | Tính từ datasheet |
| Khối lượng quy đổi của rotor | m_qđ | 0,204 kg | Giả định τ_m = 30 ms |
| Ma sát nhớt của xe | b | 1,0 N·s/m | Giả định |
| Vùng chết của động cơ | V_dz | 1,2 V | Giả định |
| Chu kỳ điều khiển | T_s | 5 ms | Chọn |

Các giá trị giả định sẽ được thay bằng số đo từ [bài thử 5](../3_phan_mem/tests/bai5_test_step/README.md) và bước nhận dạng trên xe.

**Quy ước dấu:** x dương sang phải, gốc ở giữa ray. θ = 0 khi thanh thẳng đứng lên, dương khi đầu thanh nghiêng về phía +x. V > 0 kéo xe về phía +x.
