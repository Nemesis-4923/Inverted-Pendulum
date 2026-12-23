[⬅ Trang chính](../README.md)

# 1. Mô phỏng MATLAB

| Thư mục | Trả lời câu hỏi | Chương |
|---|---|---|
| [1. Mô hình và hệ hở](1_mo_hinh_he_ho/README.md) | Hệ mất ổn định nhanh cỡ nào? | 2 |
| [1. Yêu cầu điều khiển](1_mo_hinh_he_ho/yeu_cau_dieu_khien.md) | Bộ điều khiển phải làm được gì? | 3 |
| [2. Mô hình động cơ, encoder](2_dong_co_encoder/mo_hinh_dong_co_encoder.md) | Động cơ và encoder hoạt động ra sao? | 2 |
| [2. Chọn động cơ, encoder](2_dong_co_encoder/README.md) | Thiết bị đã chọn có đủ không? | 3 |
| [3. PID](3_PID/README.md) | Từng thành phần P, I, D làm gì? | 5 |
| [4. LQR](4_LQR/README.md) | Trọng số Q, R quyết định điều gì? | 5 |
| [5. So sánh PID và LQR](5_so_sanh_PID_LQR/README.md) | Bộ nào tốt hơn, trong điều kiện nào? | 5 |

File MATLAB nằm trong các gói `.zip` của từng thư mục; [Simulation.zip](Simulation.zip) chứa tất cả. Hình trong `hinh/` là kết quả xuất từ MATLAB R2023a.

Các con số không in sẵn trên hình được **tính lại độc lập bằng Python** từ đúng mô hình và thông số trong file `.m`, và khớp với đồ thị MATLAB.

## Thông số dùng chung

Mô phỏng hệ con lắc dùng cùng một bộ thông số (ví dụ học PID, LQR ở mục 3 và 4 dùng xe 1 kg riêng). Khi có số đo thật thì sửa bảng này trước, rồi chạy lại.

| Đại lượng | Ký hiệu | Giá trị | Nguồn |
|---|---|---|---|
| Chiều dài thanh | $`L`$ | 0,400 m | Đo |
| Khối lượng thanh | $`m`$ | 0,0872 kg | Đo |
| Trục quay tới trọng tâm | $`l_c`$ | 0,207 m | Tính, với đầu thanh cách trục quay 7 mm theo CAD |
| Mômen quán tính quanh trục quay | $`I_p`$ | $`4{,}90\times10^{-3}`$ kg·m² | Tính |
| Khối lượng xe | $`M`$ | 0,50 kg (thiết kế); khoảng 0,25 kg (ước lượng) | Cân lại sau khi lắp |
| Bán kính puli | $`r`$ | 6,37 mm | GT2, 20 răng |
| Hệ số lực – điện áp | $`\alpha`$ | 0,513 N/V | Tính từ datasheet |
| Hệ số cản do sức điện động | $`\beta`$ | 6,79 N·s/m | Tính từ datasheet |
| Khối lượng quy đổi của rotor | $`m_{qd}`$ | 0,204 kg | Giả định $`\tau_m = 30`$ ms |
| Ma sát nhớt của xe | $`b`$ | 1,0 N·s/m | Giả định |
| Vùng chết của động cơ | $`V_{dz}`$ | 1,2 V | Giả định |
| Chu kỳ điều khiển | $`T_s`$ | 5 ms | Chọn |

Các giá trị giả định sẽ được thay bằng số đo từ [bài thử 5](../3_phan_mem/tests/bai5_test_step/README.md) và bước nhận dạng trên xe.

**Quy ước dấu:** $`x`$ dương sang phải, gốc ở giữa ray. $`\theta = 0`$ khi thanh thẳng đứng lên, dương khi đầu thanh nghiêng về phía $`+x`$. $`V > 0`$ kéo xe về phía $`+x`$.
