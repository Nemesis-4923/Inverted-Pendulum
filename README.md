# Con lắc ngược trên xe đẩy: so sánh PID và LQR

**Cart–Inverted Pendulum: Design, Fabrication and Comparison of PID and LQR Controllers**

![Status](https://img.shields.io/badge/status-in%20progress-orange)
![Platform](https://img.shields.io/badge/MCU-Arduino%20Mega%202560-blue)
![Control](https://img.shields.io/badge/control-PID%20%7C%20LQR-green)

Đồ án thiết kế, chế tạo hệ con lắc ngược trên xe đẩy, triển khai hai bộ điều khiển **PID** và **LQR** trên cùng phần cứng rồi so sánh trong cùng điều kiện. Repo này lưu kết quả mô phỏng MATLAB, thiết kế phần cứng, phần mềm và kết quả chạy thực tế.


<!-- Thay bằng ảnh mô hình thật khi hoàn thiện:
![Mô hình hoàn chỉnh](4_ket_qua_thuc_nghiem/hinh/mo_hinh.jpg) -->

## Nội dung

| Thư mục | Có gì | Chương trong quyển | Trạng thái |
|---|---|---|---|
| [1_mo_phong_matlab](1_mo_phong_matlab/README.md) | Mô hình toán, mô phỏng hệ hở, động cơ, encoder, PID, LQR | 2, 5 |
| [2_phan_cung](2_phan_cung/README.md) | Sơ đồ mạch, bảng nối dây, tính toán, danh sách thiết bị | 3 | 
| [3_phan_mem](3_phan_mem/README.md) | Chương trình Arduino: năm bài thử, thư viện dùng chung | 4 | 
| [4_ket_qua_thuc_nghiem](4_ket_qua_thuc_nghiem/README.md) | Số đo, đồ thị, ảnh, video chạy thật | 4, 6 |

Chưa quen GitHub? Xem [cách tải kết quả lên](HUONG_DAN_GITHUB.md).



| Khối | Thiết bị |
|---|---|
| Vi điều khiển | Arduino Mega 2560 R3 |
| Đo góc con lắc θ | Encoder Omron E6B2-CWZ6C, 2000 P/R |
| Đo vị trí xe x | Encoder Omron E6B2-CWZ6C, 600 P/R, puli GT2 20 răng |
| Động cơ | JGA25-370, 12 V, 1360 rpm, hộp số 4,4:1 |
| Driver | BTS7960 (IBT-2) |
| Nguồn | 12 VDC, có nút dừng khẩn cắt điện driver |
| Cơ khí | Khung nhôm 2020; trục Ø8, con trượt SCS8UU; thanh thép Ø6 dài 400 mm |

**Mục tiêu:** Giữ cân bằng con lắc ở vị trí cân bằng dưới tác động của nhiễu.

## Tiến độ

- [x] Phân tích mô hình cũ (Đồ án thiết kế II) và lập yêu cầu hệ thống
- [x] Mô hình MATLAB/Simulink ban đầu
- [x] Thiết kế và mua khung nhôm 2020
- [x] Chốt encoder góc con lắc
- [x] Chọn động cơ, driver, puli; chốt vi điều khiển và nguồn
- [x] Hoàn thiện chi tiết in 3D (gantry, pivot, giá encoder, giá động cơ)
- [x] Lắp ráp cơ khí và điện
- [ ] Kiểm định phần cứng, nhận dạng tham số mô hình
- [ ] Thiết kế và mô phỏng PID, LQR
- [ ] Triển khai thực nghiệm, cân bằng được trên mô hình thật
- [ ] So sánh PID và LQR theo kịch bản thử nghiệm

## Kết quả 

_...._


