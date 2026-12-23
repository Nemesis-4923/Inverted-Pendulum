# Con lắc ngược trên xe đẩy: so sánh PID và LQR

**Cart–Inverted Pendulum: Design, Fabrication and Comparison of PID and LQR Controllers**

![Status](https://img.shields.io/badge/status-in%20progress-orange)
![Platform](https://img.shields.io/badge/MCU-Arduino%20Mega%202560-blue)
![Control](https://img.shields.io/badge/control-PID%20%7C%20LQR-green)

Đồ án thiết kế, chế tạo hệ con lắc ngược trên xe đẩy, triển khai hai bộ điều khiển **PID** và **LQR** trên cùng phần cứng rồi so sánh trong cùng điều kiện. Repo này lưu kết quả mô phỏng MATLAB, thiết kế phần cứng, phần mềm và kết quả chạy thực tế.

## Điểm chính

- **Bài toán khó ở tốc độ:** con lắc lệch gấp e lần chỉ sau khoảng 0,16 s, nên hệ đo góc và tính toán lại mỗi 5 ms.
- **So sánh công bằng:** PID và LQR dùng chung phần cứng, chu kỳ, bộ lọc, giới hạn ±12 V và kịch bản thử. Chỉ khác luật điều khiển.
- **Thiết bị đủ khả năng (mô phỏng):** trường hợp xấu nhất xe đi 67 mm trên giới hạn 160 mm.
- **Chưa có kết quả trên mô hình thật.** Bước tiếp theo là [năm bài thử phần tử](3_phan_mem/README.md).

<!-- Thay bằng ảnh mô hình thật khi hoàn thiện:
![Mô hình hoàn chỉnh](4_ket_qua_thuc_nghiem/hinh/mo_hinh.jpg) -->

## Nội dung

| Thư mục | Có gì | Chương trong quyển | Trạng thái |
|---|---|---|---|
| [1_mo_phong_matlab](1_mo_phong_matlab/README.md) | Mô hình toán, mô phỏng hệ hở, động cơ, encoder, PID, LQR | 2, 5 | Đã có mô hình; chờ tải file MATLAB |
| [2_phan_cung](2_phan_cung/README.md) | Sơ đồ mạch, bảng nối dây, tính toán, danh sách thiết bị | 3 | Đã có thiết kế, chưa lắp |
| [3_phan_mem](3_phan_mem/README.md) | Chương trình Arduino: năm bài thử, thư viện dùng chung | 4 | Đã có chương trình thử, chưa chạy trên board thật |
| [4_ket_qua_thuc_nghiem](4_ket_qua_thuc_nghiem/README.md) | Số đo, đồ thị, ảnh, video chạy thật | 4, 6 | Chưa có |

Chưa quen GitHub? Xem [cách tải kết quả lên](HUONG_DAN_GITHUB.md).

## Hệ thống

```
           ┌──────────────┐   x, θ    ┌──────────────────┐
           │  2 encoder   │──────────▶│ Arduino Mega 2560│
           │  quang       │           │  (PID hoặc LQR)  │
           └──────▲───────┘           └────────┬─────────┘
                  │                            │ PWM
┌─────────────────┴──────┐  đai GT2  ┌─────────▼────────┐
│ Xe + con lắc trên ray  │◀──────────│ BTS7960 + động cơ│
└────────────────────────┘           └──────────────────┘
```

| Khối | Thiết bị |
|---|---|
| Vi điều khiển | Arduino Mega 2560 R3 |
| Đo góc con lắc θ | Encoder Omron E6B2-CWZ6C, 2000 P/R |
| Đo vị trí xe x | Encoder Omron E6B2-CWZ6C, 600 P/R, puli GT2 20 răng |
| Động cơ | JGA25-370, 12 V, 1360 rpm, hộp số 4,4:1 |
| Driver | BTS7960 (IBT-2) |
| Nguồn | 12 VDC, có nút dừng khẩn cắt điện driver |
| Cơ khí | Khung nhôm 2020; trục Ø8, con trượt SCS8UU; thanh thép Ø6 dài 400 mm |

**Phạm vi:** chỉ giữ cân bằng. Con lắc được đặt gần thẳng đứng bằng tay rồi thả; hệ phải phục hồi sau tác động nhẹ. Không làm swing-up, bộ quan sát hay bộ lọc Kalman.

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

## Kết quả chính

_Bổ sung khi có số liệu: đồ thị góc và vị trí, bảng so sánh PID với LQR._

## Tài liệu tham khảo

- Messner, W., Tilbury, D. – *Control Tutorials for MATLAB and Simulink (CTMS)*: Inverted Pendulum.
- Åström, K. J., Murray, R. M. – *Feedback Systems: An Introduction for Scientists and Engineers*, 2nd ed., Princeton University Press, 2021.
- Åström, K. J., Hägglund, T. – *Advanced PID Control*, ISA, 2006.
- Anderson, B. D. O., Moore, J. B. – *Optimal Control: Linear Quadratic Methods*, Dover, 2007.
- Open-Source Inverted Pendulum (Hackster.io) – tham khảo cấu hình khung 2020 + trục Ø8.
