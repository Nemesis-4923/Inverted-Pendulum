# Phần 1. Thiết kế mạch điện và cách đấu nối

Cập nhật: 23/12/2026. Trạng thái: **sơ đồ đã duyệt 23/12/2026; chưa lắp, chưa đo**. Bước tiếp theo: [Phần 2](02-thu-tung-phan-tu.md).

Nhãn nguồn: [DS] datasheet · [T] tính toán · [GĐ] giả định, chưa đo · [ĐX] đề xuất · [TK] đọc qua kết quả tìm kiếm, chưa mở trang gốc.

## 1. Các phần của công việc

| Phần | Nội dung | Kết quả | Đạt khi |
|---|---|---|---|
| **1. Thiết kế mạch** (tài liệu này) | Sơ đồ nguyên lý, bảng nối dây, kiểm tra nguội | Hình 1, Hình 2, bảng W1–W25 | Sơ đồ được duyệt; mục 6 đạt sau khi lắp |
| **2. Thử từng phần tử** | 2A nguồn và nút dừng khẩn · 2B encoder · 2C khả năng đếm của Mega · 2D driver và động cơ | `test_encoder`, `test_isr_load`, `test_motor`, `test_step`, số đo R, vùng chết, τ_m | Tiêu chí bước 1, 3–6 trong bản tổng hợp |
| **3. Thử tích hợp** | 3A thử nhiễu (động cơ chạy, encoder đứng yên) · 3B hàn shield, thử lại · 3C an toàn, chưa gắn con lắc | `test_safety` | Số đếm không đổi; mọi điều kiện ngắt tác động và chốt |
| **4. Thử hệ thống** | 4A nhận dạng α, β, b · 4B chỉnh PID, LQR trên mô phỏng · 4C chạy thật T1–T3, S1–S5 | Firmware điều khiển, file CSV, đồ thị | Y1–Y6 |

Phần 2C quyết định có giữ Mega hay không, nên làm **trước khi hàn shield**. Từ Phần 1 đến hết 3A chỉ lắp tạm trên breadboard và cọc vít.

## 2. Sơ đồ nguyên lý

![Hình 1](hinh1_so_do_nguyen_ly.svg)

*Hình 1. Sơ đồ nguyên lý. Các ký hiệu +12 V, +5 V, mass cùng tên là cùng một nút.*

Mạch gồm bốn khối:

| Khối | Cách nối | Lý do |
|---|---|---|
| Đo lường (B1, B2) | V+ lấy 12 V; A, B kéo lên 5 V của Mega qua 2,2 kΩ | Ngõ ra NPN cực thu hở chỉ kéo xuống 0 V, còn mức cao do điện trở quyết định. Nhờ đó encoder chạy 12 V mà tín hiệu vẫn 0–5 V |
| Điều khiển (U1) | Cấp điện bằng USB. D11, D12 phát PWM; D8 cho phép driver | D11, D12 cùng thuộc Timer1 nên hai kênh cùng tần số 20 kHz |
| Công suất (U2, M1, C1) | RPWM và LPWM chọn chiều; R_EN nối chung L_EN | Chỉ cần một chân để tắt cả hai nửa cầu |
| An toàn (S1, R5) | S1 cắt 12 V của driver; R5 kéo EN xuống LOW | S1 không phụ thuộc firmware. R5 giữ driver tắt khi Mega reset hoặc đang nạp chương trình |

## 3. Sơ đồ đi dây

![Hình 2](hinh2_so_do_di_day.svg)

*Hình 2. Sơ đồ đi dây, số dây khớp với bảng dưới.*

### 3.1 Dây động lực

| Dây | Từ | Đến | Màu, tiết diện [ĐX] | Điện áp |
|---|---|---|---|---|
| W1 | PS1 (+) | S1, cực NC thứ nhất | đỏ, 0,75 mm² | 12 V |
| W2 | S1, cực NC thứ hai | U2 B+ | đỏ, 0,75 mm² | 12 V; tắt dần về 0 V khi nhấn S1 |
| W3 | U2 B− | PS1 (−), điểm mass chung | đen, 0,75 mm² | 0 V |
| W4 | U2 M+ | M1, cực động cơ 1 | cam, 0,5 mm² | PWM 0–12 V |
| W5 | U2 M− | M1, cực động cơ 2 | cam sọc, 0,5 mm² | PWM 0–12 V |
| C1 | U2 B+ (cực +) | U2 B− (cực −) | chân tụ ngắn nhất có thể | 12 V, **đúng cực** |

Màu dây của M1 mới chỉ có theo trang bán hàng (Phần 2, mục 5). Xác định bằng ohm kế: cặp có điện trở khoảng 9 Ω [T] là hai cực động cơ, các dây còn lại thuộc Hall.

### 3.2 Nguồn encoder và encoder

| Dây | Từ | Đến trên shield | Nối tiếp tới | Màu | Điện áp |
|---|---|---|---|---|---|
| W6 | PS1 (+), trước S1 | J1.1 | J2.1, J3.1 | đỏ, 0,5 mm² | 12 V |
| W7 | PS1 (−), điểm mass chung | J1.2 | GND shield | đen, 0,5 mm² | 0 V |
| W8 | B1 V+ | J2.1 | 12 V | nâu [DS] | 12 V |
| W9 | B1 0 V | J2.2 | GND | xanh [DS] | 0 V |
| W10 | B1 A | J2.3 | **D2**, R1 lên 5 V | đen [DS] | 0/5 V |
| W11 | B1 B | J2.4 | **D3**, R2 lên 5 V | trắng [DS] | 0/5 V |
| W12 | B2 V+ | J3.1 | 12 V | nâu [DS] | 12 V |
| W13 | B2 0 V | J3.2 | GND | xanh [DS] | 0 V |
| W14 | B2 A | J3.3 | **D18**, R3 lên 5 V | đen [DS] | 0/5 V |
| W15 | B2 B | J3.4 | **D19**, R4 lên 5 V | trắng [DS] | 0/5 V |

- Dây đen của encoder là **tín hiệu A, không phải mass**. Đây là chỗ dễ nối nhầm nhất.
- Dây cam (Z): cắt gọn, bọc cách điện, để trống. Lưới chống nhiễu nối vào GND ở phía shield, đầu encoder để hở.
- J2, J3 phải là loại có khóa. Cắm ngược sẽ đưa 12 V vào ngõ ra B và làm hỏng encoder.

### 3.3 Điều khiển driver, Hall, USB

| Dây | Từ | Đến | Ghi chú |
|---|---|---|---|
| W16 | D11 (J4.1) | U2 chân 1 RPWM | |
| W17 | D12 (J4.2) | U2 chân 2 LPWM | |
| W18 | D8 → JP1 → JP2 → J4.3 | U2 chân 3 R_EN và 4 L_EN | R5 = 10 kΩ từ **J4.3** xuống GND |
| W19 | 5 V (J4.4) | U2 chân 7 VCC | Cấp cho IC đệm trên module |
| W20 | GND (J4.5) | U2 chân 8 GND | |
| W21, W22 | J5: 5 V, GND | Nguồn Hall của M1 | Chỉ khi thử trên bàn |
| W23, W24 | J5: D20, D21 | Hall A, B | Chỉ khi thử trên bàn |
| W25 | USB Mega | Laptop | Nguồn duy nhất của Mega |

Dây tín hiệu dùng loại 0,2–0,25 mm². Thứ tự chân 1–8 của IBT-2 lấy từ hướng dẫn trên mạng [TK]; **đối chiếu với chữ in trên module** trước khi nối. Chân 5, 6 (R_IS, L_IS) để hở.

**R5 phải nằm phía driver, sau JP2.** Nếu sau này thay JP1, JP2 bằng công tắc hành trình mà R5 nằm phía D8, thì khi công tắc mở chân EN bị thả nổi và driver có thể vẫn chạy.

### 3.4 Nối mass

W3 và W7 về riêng cọc âm của nguồn, để dòng động cơ không chạy qua dây mass của encoder. Mass logic (chân 8) và B− thường đã thông nhau trên module, nên W20 tạo một đường song song với W3. Vì vậy W3 phải to và ngắn: 0,5 m dây 0,75 mm² chỉ sụt khoảng 30 mV ở 2,6 A [T], quá nhỏ để làm sai mức logic 5 V.

## 4. Kiểm tra thiết kế

| Hạng mục | Tính | Giới hạn | Kết luận |
|---|---|---|---|
| Dòng nguồn, đỉnh | 2,6 + 2 × 0,08 = 2,76 A | Nguồn ≥ 3 A | Đạt, nhưng dư có 9 %. Nếu phải mua mới nên chọn 12 V / 5 A |
| Dòng driver | 2,6 A | Hạn dòng tối thiểu 33 A [DS] | Đạt. **Driver không bảo vệ được động cơ này**, chống kẹt phải do firmware |
| Tần số PWM | 20 kHz | ≤ 25 kHz [DS] | Đạt |
| Dòng ngõ ra encoder | 5 / 2,2 kΩ = 2,3 mA | ≤ 35 mA [DS] | Đạt |
| Mức thấp của A, B | ≤ 0,4 V [DS, TK] | < 1,5 V (0,3 × 5 V) | Đạt |
| Sườn lên của A, B | 2,2 kΩ × 300 pF [GĐ] = 0,7 µs | Khoảng cách A–B ngắn nhất ≈ 9 µs ở 13,6 kHz, lệch pha xấu nhất 45° | Đạt |
| Sụt áp dây 12 V | 2 m × 0,0175 / 0,75 × 2,6 A = 0,12 V | Nguồn không dưới 11 V | Đạt |
| Điện áp C1 khi động cơ hãm trả năng lượng | ≈ 21 V, xấu nhất [T] | 25 V (tụ), 27,5 V (driver) [DS] | Đạt |

Cách tính điện áp C1: xe 0,5 kg ở 0,907 m/s có 0,33 J (kể cả rotor quy đổi); tối đa khoảng 47 % về được tụ sau tổn hao trên R và ma sát nhớt b = 1 [GĐ]; V = √(12² + 2 × 0,154 / 0,001) ≈ 21 V, với giả thiết nguồn không nhận dòng ngược.

## 5. Các điểm phát hiện khi thiết kế

### 5.1 EN = LOW làm xe trôi tự do, không phanh

- **Căn cứ:** bảng trạng thái BTS7960, INH = 0 thì cả hai khóa đều OFF [DS, mục 4.4.5]. Động cơ hở mạch nên không có mô men hãm. Nhấn S1 cũng vậy, sau khi C1 xả xuống dưới 4,0–5,4 V [DS, mục 4.3.6].
- **Phanh được khi:** EN = HIGH, RPWM = LPWM = LOW. Hai khóa dưới cùng đóng, nối tắt động cơ.

| Quãng dừng [T] | Từ 0,3 m/s | Từ 0,5 m/s | Từ 0,907 m/s |
|---|---|---|---|
| Trôi, M = 0,5 kg | 44 mm | 106 mm | 276 mm |
| Phanh, M = 0,5 kg | 18 mm | 35 mm | 72 mm |
| Trôi, M = 0,25 kg | 30 mm | 72 mm | 189 mm |
| Phanh, M = 0,25 kg | 12 mm | 24 mm | 49 mm |

Tính từ M_t·dv/dt = −F_c − (b + β)·v, bỏ β khi trôi; b = 1 N·s/m, F_c = 1,2 V × 0,513 N/V = 0,62 N, m_qđ = 0,204 kg, đều là [GĐ].

- **Ảnh hưởng:** x_soft = 200 mm chừa 60 mm để dừng. Nếu chỉ kéo EN xuống LOW thì 60 mm chỉ đủ khi xe dưới khoảng 0,36 m/s (M = 0,5 kg).
- **Đề xuất cho firmware [ĐX]:** lỗi góc hoặc vượt x_soft → phanh khoảng 150 ms rồi mới EN = LOW và chốt lỗi. Treo chương trình hoặc reset → EN = LOW ngay nhờ R5. Mạch không phải đổi.
- **Đệm cao su cuối ray là bắt buộc**, vì nút dừng khẩn không làm xe dừng ngay.

### 5.2 Nhả nút dừng khẩn có thể làm mất gốc đo

Khi nhả S1, C1 đang rỗng được nạp đột ngột từ cùng nguồn với encoder. Nếu 12 V sụt dưới khoảng 5 V, encoder có thể khởi động lại và bộ đếm sai mà Mega không biết. Mức sụt phụ thuộc nguồn nên chưa tính được, phải đo ở Phần 2A. Quy tắc vận hành: **sau mỗi lần nhấn S1 phải đặt lại gốc**.

### 5.3 Nếu phải chuyển sang ESP32

IC đệm 74HC244 [TK] cấp 5 V cần mức cao khoảng 3,5 V, ngõ ra 3,3 V không bảo đảm. Khi đó cấp VCC của IBT-2 bằng 3,3 V: ngõ ra đệm vẫn trên ngưỡng 2,15 V của BTS7960 [DS].

### 5.4 Công tắc hành trình: chừa chỗ, chưa lắp (đã chốt 23/12/2026)

Chừa JP1, JP2 và chưa lắp. Công tắc chỉ kéo EN xuống LOW nên cũng không phanh xe (mục 5.1); lợi ích chính là ngắt lực khi firmware chạy sai, việc mà S1 và đệm cao su đã đỡ một phần. **Việc còn lại:** sửa yêu cầu R4.3 và S5e trong tài liệu yêu cầu kỹ thuật cho khớp. Nếu sau này muốn giữ nguyên hai yêu cầu đó thì lắp 2 công tắc NC vào đúng vị trí JP1, JP2.

## 6. Kiểm tra nguội trước khi cấp điện

Rút USB, tắt nguồn 12 V, **chưa cắm shield vào Mega**, chưa cắm encoder, chưa nối W16–W20 trừ khi có ghi.

| # | Đo giữa | Phải thấy |
|---|---|---|
| 1 | J1.1 và chân 5 V của shield | Hở mạch |
| 2 | J1.1 và từng chân D2, D3, D18, D19, VIN | Hở mạch |
| 3 | J1.1 và GND | Không ngắn mạch |
| 4 | D2, D3, D18, D19, mỗi chân với 5 V | ≈ 2,2 kΩ |
| 5 | J4.3 và GND | ≈ 10 kΩ |
| 6 | D8 và J4.3 | ≈ 0 Ω (qua JP1, JP2) |
| 7 | Hai cực của S1 | ≈ 0 Ω khi nhả, hở khi nhấn |
| 8 | U2 B+ và B− | Không ngắn mạch (số đo tăng dần do C1 nạp) |
| 9 | Cực + của C1 | Nối B+ |
| 10 | GND shield, U2 B−, cọc âm nguồn | Thông nhau |
| 11 | U2 R_EN, L_EN với VCC của module (tháo dây) | Hở hoặc ≫ 10 kΩ. Nếu module có sẵn điện trở kéo lên cỡ 10 kΩ thì R5 không đủ, phải tính lại |

**Lần cấp điện đầu tiên:** tháo W4, W5 khỏi động cơ. Bật 12 V khi chưa cắm USB, đo giữa M+ và M− phải ≈ 0 V. Sau đó mới cắm USB. Từng bước cụ thể nằm ở Phần 2.

## 7. Linh kiện cần chuẩn bị

| Linh kiện | SL | Ghi chú |
|---|---|---|
| Điện trở 2,2 kΩ, 1/4 W | 4 | R1–R4 |
| Điện trở 10 kΩ, 1/4 W | 1 | R5 |
| Tụ hóa 1000 µF / 25 V | 1 | C1 |
| Proto shield cho Mega | 1 | |
| Đầu nối 4 cực có khóa | 2 cặp | J2, J3 |
| Cọc vít 2 cực | 1 | J1 |
| Hàng rào 5 chân, 4 chân | 1 + 1 | J4, J5 |
| Hàng rào 2 chân + jumper | 2 | JP1, JP2 |
| Dây 0,75; 0,5; 0,25 mm² | theo khung | Cáp encoder không quá 2 m |
| Đệm cao su cuối ray | 2 | Bắt buộc (mục 5.1) |

## 8. Đối chiếu với các mạch đã công bố

Không tìm thấy dự án nào dùng đúng cả bộ Mega + BTS7960 + hai E6B2-CWZ6C. Từng phần của sơ đồ thì đều có tiền lệ. Tất cả nguồn trong bảng là [TK].

| Nguồn | Cách nối của họ | So với mạch này |
|---|---|---|
| [Arduino Get Started, BTS7960](https://arduinogetstarted.com/tutorials/arduino-bts7960-motor-driver) | RPWM D5, LPWM D6, R_EN và L_EN chung D7 | Cùng cấu trúc. Dùng D11, D12 để có 20 kHz từ Timer1 |
| [Handson Technology, BTS7960](https://www.handsontec.com/dataspecs/module/BTS7960%20Motor%20Driver.pdf) | R_EN, L_EN nối thẳng 5 V | Không theo: mất khả năng tắt driver bằng firmware |
| [Arduino Forum, E6B2](https://forum.arduino.cc/t/rotary-encoder-e6b2-how-can-i-connect-to-arduino/277231) | Đen = A, trắng = B, bỏ Z | Giống |
| [Arduino Forum, đo tốc độ bằng encoder](https://forum.arduino.cc/t/measuring-speed-and-distance-with-incremental-rotary-encoder/1144785) | Kéo lên 10 kΩ; gặp mất xung ở tốc độ cao | Dùng 2,2 kΩ cho sườn nhanh hơn, và phải thử đếm (Phần 2C) |
| [Hackster, zjor: con lắc ngược trên xe](https://www.hackster.io/zjor/inverted-pendulum-on-a-cart-199d6f) | Nâu V+, đen A, trắng B, cam Z, xanh GND | Giống |
| [GitHub, RibUnibo: con lắc ngược trên xe](https://github.com/RibUnibo/Inverted_pendulum_on_a_cart-CTRL2) | Mega, điều khiển hai vòng, chu kỳ 2 ms | Cho thấy Mega chạy được chu kỳ ngắn hơn 5 ms |
| [arXiv 2605.07712](https://arxiv.org/abs/2605.07712) | Mega, PID tầng, có thực nghiệm | Cùng bài toán; chưa đọc được phần mạch |

**Datasheet:** BTS7960 Rev. 1.1 (2004-12-07), đã đọc bản PDF ([bản của Infineon](https://www.infineon.com/assets/row/public/documents/10/57/infineon-bts7960-ds-en.pdf)). [Omron E6B2-C](https://www.fa.omron.co.jp/data_pdf/cat/e6b2-c_ds_e_6_3_csm491.pdf) chỉ đọc qua kết quả tìm kiếm.

## 9. Cần xác nhận

| # | Việc | Ảnh hưởng |
|---|---|---|
| 1 | Dòng ghi trên nhãn nguồn 12 V | Dưới 3 A phải đổi |
| 2 | Nút dừng khẩn có cặp cực NC, dòng DC ≥ 3 A | Không có thì phải thay |
| 3 | Chữ in thứ tự chân trên IBT-2 | Có thể đổi W16–W20 |
| 4 | Sửa yêu cầu R4.3, S5e theo mục 5.4 | Tài liệu yêu cầu kỹ thuật |

---
Vẽ lại hình: `pip install schemdraw matplotlib`, rồi `python ve_so_do.py`.
