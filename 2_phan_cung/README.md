[⬅ Trang chính](../README.md)

# 2. Thiết kế phần cứng

> **Ý chính**
> - Arduino Mega đọc hai encoder, điều khiển động cơ qua driver BTS7960; nguồn 12 V nuôi encoder và động cơ, USB nuôi Mega.
> - Encoder chạy 12 V nhưng tín hiệu **kéo lên 5 V của Mega**. Đây là điểm quyết định để không hỏng vi điều khiển.
> - Tắt driver chỉ làm xe **trôi, không phanh**: từ 0,5 m/s xe trôi khoảng 106 mm, trong khi phanh bằng động cơ chỉ mất 35 mm.
> - Nguồn cần **≥ 3 A**, vì dòng đỉnh khi đảo chiều khoảng 2,76 A.

Trạng thái: sơ đồ đã duyệt 23/12/2026; chưa lắp, chưa đo. Khi thử từng phần tử, nối theo [sơ đồ riêng của từng bài](../3_phan_mem/README.md), không nối theo mạch hoàn chỉnh này. Danh sách thiết bị: [List_Equipments.xlsx](List_Equipments.xlsx).

## 1. Sơ đồ nguyên lý

![Hình 1](hinh1_so_do_nguyen_ly.svg)

*Hình 1. Sơ đồ nguyên lý. Các ký hiệu +12 V, +5 V, mass cùng tên là cùng một nút.*

## 2. Những lựa chọn then chốt

**Kéo tín hiệu encoder lên 5 V, không phải 12 V.** Ngõ ra encoder là NPN cực thu hở: chỉ kéo được xuống 0 V, còn mức cao do điện trở kéo lên quyết định. Nối điện trở lên 5 V của Mega thì tín hiệu luôn là 0–5 V, dù encoder được cấp 12 V. Chọn 2,2 kΩ vì đủ nhỏ để sườn xung nhanh (khoảng 0,7 µs so với 9 µs cho phép), mà dòng chỉ 2,3 mA, xa giới hạn 35 mA.

**Điện trở 10 kΩ giữ driver tắt.** Khi Mega chưa có điện, đang reset hoặc đang nạp chương trình, chân D8 thả nổi. Điện trở 10 kΩ kéo EN xuống 0 V nên động cơ không thể tự chạy. Điện trở phải nằm **phía driver**, sau JP1 và JP2.

**Encoder lấy điện trước nút dừng khẩn.** Nhấn dừng khẩn chỉ cắt điện động cơ, encoder vẫn sống. Tuy vậy, khi nhả nút, tụ 1000 µF nạp lại có thể làm sụt nguồn encoder, nên **sau mỗi lần nhấn phải đặt lại gốc**. Mức sụt được đo ở [bài 2](../3_phan_mem/tests/bai2_test_supply/README.md).

**Hai kênh PWM ở D11, D12.** Hai chân này cùng thuộc Timer1 nên cùng tần số 20 kHz: ngoài ngưỡng nghe được và dưới giới hạn 25 kHz của driver.

**Hai đường mass riêng về cọc âm nguồn.** Dòng động cơ đi theo dây của driver, không chạy qua dây mass của encoder.

## 3. Tắt driver không phải là phanh

Khi EN = LOW, cả hai khóa của BTS7960 đều hở (datasheet, mục 4.4.5), động cơ quay tự do và xe trôi theo quán tính. Muốn phanh phải giữ EN = HIGH và cho RPWM = LPWM = LOW, để hai khóa dưới nối tắt động cơ.

| Quãng dừng [T] | Từ 0,3 m/s | Từ 0,5 m/s | Từ 0,907 m/s |
|---|---|---|---|
| Trôi, M = 0,5 kg | 44 mm | 106 mm | 276 mm |
| Phanh, M = 0,5 kg | 18 mm | 35 mm | 72 mm |
| Trôi, M = 0,25 kg | 30 mm | 72 mm | 189 mm |
| Phanh, M = 0,25 kg | 12 mm | 24 mm | 49 mm |

**Ảnh hưởng tới thiết kế:**

- Khoảng 60 mm chừa sau giới hạn mềm chỉ đủ nếu xe chạy dưới 0,36 m/s (M = 0,5 kg). Firmware phải **phanh khoảng 150 ms rồi mới tắt EN** [ĐX].
- Nút dừng khẩn cũng chỉ làm xe trôi, nên **đệm cao su cuối ray là bắt buộc**.

<details><summary><b>Cách tính quãng dừng</b></summary>

Giải phương trình giảm tốc của xe; thành phần $`\beta v`$ chỉ có khi phanh:

```math
(M + m + m_{qd})\,\dot{v} = -F_{ms} - (b + \beta)\,v
```

với lực ma sát khô quy từ vùng chết của động cơ:

```math
F_{ms} = \alpha\,V_{dz} = 0{,}513 \times 1{,}2 = 0{,}62\ \text{N}
```

Ở đây $`b = 1`$ N·s/m, $`V_{dz} = 1{,}2`$ V và $`m_{qd} = 0{,}204`$ kg đều là giả định [GĐ].

</details>

## 4. Kiểm tra bằng tính toán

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

<details><summary><b>Cách tính điện áp C1</b></summary>

Động năng lớn nhất của xe (0,5 kg, 0,907 m/s, kể cả rotor quy đổi):

```math
E = \frac{1}{2}(M + m + m_{qd})\,v^2 = \frac{1}{2} \times 0{,}79 \times 0{,}907^2 \approx 0{,}33\ \text{J}
```

Sau tổn hao trên điện trở động cơ và ma sát [GĐ], tối đa khoảng 47 % (0,154 J) về được tụ. Giả thiết nguồn không nhận dòng ngược:

```math
V_{C1} = \sqrt{V_0^2 + \frac{2 E_{tu}}{C}} = \sqrt{12^2 + \frac{2 \times 0{,}154}{0{,}001}} \approx 21\ \text{V}
```

</details>

## 5. Đi dây

![Hình 2](hinh2_so_do_di_day.svg)

*Hình 2. Sơ đồ đi dây, số dây khớp với các bảng dưới.*

### Dây động lực

| Dây | Từ | Đến | Màu, tiết diện [ĐX] | Điện áp |
|---|---|---|---|---|
| W1 | PS1 (+) | S1, cực NC thứ nhất | đỏ, 0,75 mm² | 12 V |
| W2 | S1, cực NC thứ hai | U2 B+ | đỏ, 0,75 mm² | 12 V; khi nhấn S1 thì về 0 V nếu động cơ đang chạy (xem ghi chú dưới bảng) |
| W3 | U2 B− | PS1 (−), điểm mass chung | đen, 0,75 mm² | 0 V |
| W4 | U2 M+ | M1, cực động cơ 1 | cam, 0,5 mm² | PWM 0–12 V |
| W5 | U2 M− | M1, cực động cơ 2 | cam sọc, 0,5 mm² | PWM 0–12 V |
| C1 | U2 B+ (cực +) | U2 B− (cực −) | chân tụ ngắn nhất có thể | 12 V, **đúng cực** |

**C1 còn giữ điện sau khi nhấn S1.** Nếu lúc đó EN = LOW thì không có gì tiêu thụ điện: dòng rò của BTS7960 chỉ cỡ 7–15 µA mỗi con [DS, mục 4.1.3], nên C1 có thể giữ gần 12 V trong nhiều phút [T]. Đo B+ trước khi chạm vào hoặc đổi dây.

Màu dây của M1 mới chỉ có theo trang bán hàng ([bài 4](../3_phan_mem/tests/bai4_test_motor/README.md)). Xác định bằng ohm kế: cặp có điện trở khoảng 9 Ω [T] là hai cực động cơ, các dây còn lại thuộc Hall.

### Nguồn encoder và encoder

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

### Điều khiển driver, Hall, USB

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

## 6. Tra cứu

<details><summary><b>Kiểm tra nguội trước khi cấp điện</b></summary>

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

**Lần cấp điện đầu tiên:** tháo W4, W5 khỏi động cơ. Bật 12 V khi chưa cắm USB, đo giữa M+ và M− phải ≈ 0 V. Sau đó mới cắm USB. Từng bước cụ thể nằm ở [bài 4](../3_phan_mem/tests/bai4_test_motor/README.md).

</details>

<details><summary><b>Linh kiện cần chuẩn bị</b></summary>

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
| Đệm cao su cuối ray | 2 | Bắt buộc (mục 3) |

</details>

<details><summary><b>Công tắc hành trình: chừa chỗ, chưa lắp</b></summary>

Chừa JP1, JP2 và chưa lắp. Công tắc chỉ kéo EN xuống LOW nên cũng không phanh xe (mục 3); lợi ích chính là ngắt lực khi firmware chạy sai, việc mà S1 và đệm cao su đã đỡ một phần. **Việc còn lại:** sửa yêu cầu R4.3 và S5e trong tài liệu yêu cầu kỹ thuật cho khớp. Nếu sau này muốn giữ nguyên hai yêu cầu đó thì lắp 2 công tắc NC vào đúng vị trí JP1, JP2.

</details>

<details><summary><b>Nếu phải chuyển sang ESP32</b></summary>

IC đệm 74HC244 [TK] cấp 5 V cần mức cao khoảng 3,5 V, ngõ ra 3,3 V không bảo đảm. Khi đó cấp VCC của IBT-2 bằng 3,3 V: ngõ ra đệm vẫn trên ngưỡng 2,15 V của BTS7960 [DS].

</details>

<details><summary><b>Nối mass: vì sao hai đường</b></summary>

W3 và W7 về riêng cọc âm của nguồn, để dòng động cơ không chạy qua dây mass của encoder. Mass logic (chân 8) và B− thường đã thông nhau trên module, nên W20 tạo một đường song song với W3. Vì vậy W3 phải to và ngắn: 0,5 m dây 0,75 mm² chỉ sụt khoảng 30 mV ở 2,6 A [T], quá nhỏ để làm sai mức logic 5 V.

</details>

<details><summary><b>Đối chiếu với các mạch đã công bố, nguồn tài liệu</b></summary>

Không tìm thấy dự án nào dùng đúng cả bộ Mega + BTS7960 + hai E6B2-CWZ6C. Từng phần của sơ đồ thì đều có tiền lệ. Tất cả nguồn trong bảng là [TK].

| Nguồn | Cách nối của họ | So với mạch này |
|---|---|---|
| [Arduino Get Started, BTS7960](https://arduinogetstarted.com/tutorials/arduino-bts7960-motor-driver) | RPWM D5, LPWM D6, R_EN và L_EN chung D7 | Cùng cấu trúc. Dùng D11, D12 để có 20 kHz từ Timer1 |
| [Handson Technology, BTS7960](https://www.handsontec.com/dataspecs/module/BTS7960%20Motor%20Driver.pdf) | R_EN, L_EN nối thẳng 5 V | Không theo: mất khả năng tắt driver bằng firmware |
| [Arduino Forum, E6B2](https://forum.arduino.cc/t/rotary-encoder-e6b2-how-can-i-connect-to-arduino/277231) | Đen = A, trắng = B, bỏ Z | Giống |
| [Arduino Forum, đo tốc độ bằng encoder](https://forum.arduino.cc/t/measuring-speed-and-distance-with-incremental-rotary-encoder/1144785) | Kéo lên 10 kΩ; gặp mất xung ở tốc độ cao | Dùng 2,2 kΩ cho sườn nhanh hơn, và phải thử đếm ([bài 1](../3_phan_mem/tests/bai1_test_isr_load/README.md)) |
| [Hackster, zjor: con lắc ngược trên xe](https://www.hackster.io/zjor/inverted-pendulum-on-a-cart-199d6f) | Nâu V+, đen A, trắng B, cam Z, xanh GND | Giống |
| [GitHub, RibUnibo: con lắc ngược trên xe](https://github.com/RibUnibo/Inverted_pendulum_on_a_cart-CTRL2) | Mega, điều khiển hai vòng, chu kỳ 2 ms | Cho thấy Mega chạy được chu kỳ ngắn hơn 5 ms |
| [arXiv 2605.07712](https://arxiv.org/abs/2605.07712) | Mega, PID tầng, có thực nghiệm | Cùng bài toán; chưa đọc được phần mạch |

**Datasheet:** BTS7960 Rev. 1.1 (2004-12-07), đã đọc bản PDF ([bản của Infineon](https://www.infineon.com/assets/row/public/documents/10/57/infineon-bts7960-ds-en.pdf)). [Omron E6B2-C](https://www.fa.omron.co.jp/data_pdf/cat/e6b2-c_ds_e_6_3_csm491.pdf) chỉ đọc qua kết quả tìm kiếm.

</details>

Nhãn nguồn số liệu: [DS] datasheet · [T] tính toán · [GĐ] giả định, chưa đo · [ĐX] đề xuất · [TK] đọc qua kết quả tìm kiếm, chưa mở trang gốc.

Vẽ lại hình: `pip install schemdraw matplotlib`, rồi `python ve_so_do.py` (mạch hoàn chỉnh) hoặc `python ve_so_do_bai_thu.py` (từng bài thử).
