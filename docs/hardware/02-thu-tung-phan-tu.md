# Phần 2. Thử từng phần tử

Cập nhật: 23/12/2026. Trạng thái: chương trình đã biên dịch và chạy trên ATmega2560 **mô phỏng**. **Chưa có số đo nào trên phần cứng thật**; các ô "Kết quả đo" còn trống.

Nhãn nguồn: như Phần 1, thêm [MP] mô phỏng bằng simavr.

| Bài | Câu hỏi cần trả lời | Chương trình | Cần có |
|---|---|---|---|
| **2C** | Mega có đếm kịp hai encoder không? | `test_isr_load` | Chỉ Mega và 2 dây cắm |
| **2A** | Nguồn và nút dừng khẩn có đúng yêu cầu không? | `test_supply` | Nguồn, S1, C1, IBT-2, 4 điện trở 2,2 kΩ |
| **2B** | Encoder có đếm đúng số xung, đúng mức điện áp không? | `test_encoder` | Nguồn, 2 encoder, 4 điện trở 2,2 kΩ |
| **2D** | Động cơ thật có thông số bao nhiêu? | `test_motor`, `test_step` | Toàn bộ mạch công suất, Hall |

**Nên làm 2C trước.** Bài này không cần linh kiện nào khác, và nếu không đạt thì phải đổi vi điều khiển trước khi làm tiếp. Mọi bài đều lắp trên breadboard, chưa hàn.

## 1. Chuẩn bị phần mềm

1. Arduino IDE → **File → Preferences → Sketchbook location** → chọn thư mục `firmware` của repo này, rồi mở lại IDE. IDE sẽ tự thấy thư viện `libraries/ConLacHW`.
2. **Tools → Board → Arduino Mega or Mega 2560**, chọn đúng cổng COM.
3. Mở `firmware/tests/<tên>/<tên>.ino`, nạp.
4. Serial Monitor: **500000 baud**, chế độ **Newline**.

Các bài dùng chung thư viện `ConLacHW`; firmware điều khiển ở Phần 4 cũng dùng thư viện này.

| File | Nhiệm vụ |
|---|---|
| `config.h` | Mọi hằng số và số chân. **Chỉ sửa số ở đây** |
| `encoder.*` | Ngắt đếm xung: góc ×4, vị trí ×2, Hall ×4 |
| `motor.*` | PWM 20 kHz, bật tắt EN, phanh |
| `tick.*` | Nhịp 5 ms bằng Timer4 |
| `supply.*` | Đo 12 V qua cầu chia, chỉ dùng khi thử trên bàn |

## 2. Bài 2C: khả năng đếm của Mega

### Nguyên lý

Quay tay không thể tạo 42 600 cạnh/s. Vì vậy Mega **tự phát** hai tín hiệu encoder giả bằng Timer3 và Timer5, không tốn CPU. Do tự phát nên biết chính xác phải đếm được bao nhiêu, sai một xung cũng thấy. Cùng lúc đó Mega chạy một tải giống vòng điều khiển 5 ms: đọc encoder, lọc, tính LQR, đặt PWM, gửi 37 byte.

### Đấu nối

> **Tháo cả hai encoder, shield và driver.** Ở bài này D2, D3 là ngõ RA. Encoder còn nối sẽ bị ngắn mạch ngõ ra.

| Từ | Đến |
|---|---|
| D46 | D18 |
| D45 | D19 |

### Cách làm

Gửi `g`, chờ khoảng 15 giây. Mỗi mức tốc độ chạy hai lần: lệch pha 90° (encoder lý tưởng) và 45° (xấu nhất Omron cho phép, 90° ± 45° [DS, đọc qua kết quả tìm kiếm]).

### Đạt khi

Mức **1.00** ghi `DAT` ở **cả hai** lệch pha: lệch ≤ 3 đếm (sai số do lúc bật, tắt), bộ lỗi bằng 0, CPU rảnh > 50 %, nhịp lệch ≤ 50 µs, không lỡ nhịp.

| Mức | Tổng cạnh/s | Pha | Dự đoán [MP] | CPU rảnh [MP] | Kết quả đo |
|---|---|---|---|---|---|
| 1.00 | 42 607 | 90° | Đạt | 73 % | |
| 1.00 | 42 607 | 45° | Đạt | 73 % | |
| 1.25 | 53 315 | 45° | Đạt | 68 % | |
| 1.50 | 63 981 | 45° | Mất xung (−1,8 %) | 64 % | |
| 2.00 | 85 230 | 90° | Đạt | 54 % | |

Mức 1.00 là thanh đổ 12 rad/s cùng lúc xe chạy 0,91 m/s, tức là tốc độ không tải.

### Điều rút ra cho firmware cuối

Giới hạn thật không phải tổng số cạnh mỗi giây mà là **thời gian chờ của ngắt vị trí**. Cách đếm ×2 chỉ ngắt ở cạnh A rồi đọc mức B. Nếu ngắt vào trễ tới khi B đã đổi mức, bộ đếm trừ thay vì cộng và **không có cờ lỗi nào báo**. Ở 0,91 m/s, lệch pha 45°, khoảng thời gian này chỉ 9,1 µs.

| Cách gửi dữ liệu | Mức 1.00, pha 45° [MP] |
|---|---|
| `Serial.write()` của Arduino, gửi bằng ngắt | Sai 195 trong 27 313 đếm (0,7 %) |
| Hỏi vòng trong `loop()`, không dùng ngắt | Đủ |

Vì vậy firmware điều khiển **không dùng `Serial.write()` khi đang chạy**, mà gửi từng byte bằng `txPump()` như trong `test_isr_load`. Con số "≈ 127 000 cạnh/s" trong tài liệu cũ không nên dùng nữa.

Nếu không đạt mức 1.00: ghi lại bảng và dừng ở đây để xét ESP32.

## 3. Bài 2A: nguồn và nút dừng khẩn

### Đấu nối

Nối W1, W2, W3, C1 như Hình 2. **Chưa nối** encoder, động cơ và W16–W20. Thêm cầu chia tạm:

```
PS1 (+), cùng chỗ với W6 ──[2,2k]──[2,2k]──[2,2k]──┬── A0
                                                   └──[2,2k]── GND Mega ── PS1 (−)
```

Tỉ số 4:1, 12 V thành 3 V. Đo được tới 20 V. **Cắm USB trước, bật 12 V sau.**

### Các bước

| # | Làm | Đạt khi | Kết quả đo |
|---|---|---|---|
| 1 | Đọc nhãn nguồn | 12 V DC, ≥ 3 A | |
| 2 | Đo nguồn bằng đồng hồ | 11,4–12,6 V [ĐX] | |
| 3 | Gửi `c 12.05` (thay bằng số đọc trên đồng hồ), rồi `m` | Khớp đồng hồ trong 0,1 V | |
| 4 | Nhấn S1, đo B+ và chỗ lấy W6 | B+ giảm về 0; W6 vẫn 12 V | |
| 5 | Gửi `t`, trong 10 giây nhấn rồi nhả S1 khoảng 5 lần, mỗi lần nhấn giữ tới khi B+ về 0 | `min` ≥ 6 V [ĐX]; encoder cần ≥ 4,75 V [DS] | |
| 6 | Gửi `t`, trong 10 giây tắt rồi bật lại nguồn | Nguồn lên lại, không tự ngắt (`min` về 0 là bình thường) | |

- **Bước 5 trả lời câu hỏi ở mục 5.2 của Phần 1.** Nếu dưới 6 V thì mạch vẫn dùng được, nhưng quy tắc "đặt lại gốc sau khi nhấn S1" trở thành bắt buộc về mặt đo đạc, không chỉ là phòng xa.
- Bước 4: nếu B+ về 0 quá chậm thì do C1 chỉ xả qua IBT-2 ở trạng thái tắt. Chờ dưới 1 V rồi mới nhả.

## 4. Bài 2B: hai encoder

### Đấu nối

Nối W6–W15 trên breadboard, R1–R4 lên chân 5V của Mega. Chưa cần driver và động cơ. Tháo cầu chia của bài 2A, vì bài này dùng lại bốn điện trở 2,2 kΩ.

> Dây **đen** là tín hiệu A, dây **xanh** là 0 V.

### Các bước

| # | Làm | Đạt khi | Kết quả đo góc | Kết quả đo vị trí |
|---|---|---|---|---|
| 1 | **Chưa nối** A, B vào D2, D3, D18, D19. Quay trục thật chậm, đo A và B với GND | Chỉ thấy 0–0,4 V hoặc 4,5–5,2 V | | |
| 2 | Ngắt điện, nối A, B vào Mega, nạp `test_encoder` | Số đếm đứng yên khi không chạm trục | | |
| 3 | Đánh dấu trục, gửi `z`, quay đúng 10 vòng | Góc 80 000 ± 50; vị trí 12 000 ± 10 | | |
| 4 | Quay ngược 10 vòng về dấu | Về 0 trong cùng sai số | | |
| 5 | Quay nhanh bằng tay khoảng 10 giây | `loi` = 0, `lo nhip` = 0 | | |
| 6 | Ghi chiều quay cho số dương (nhìn từ đầu trục) | Chỉ ghi lại | | |

- Sai số cho phép ở bước 3 là do canh dấu bằng mắt khoảng ±2–3°, không phải do encoder. Quay 10 vòng để sai số canh chia cho 10.
- Dấu `ANGLE_SIGN`, `POS_SIGN` chỉ chỉnh sau khi lắp lên xe, khi đã biết chiều +x thật.

| Hiện tượng | Nguyên nhân thường gặp | Cách kiểm tra |
|---|---|---|
| Mức cao là 12 V | Điện trở kéo nhầm lên 12 V | Rút ngay, đo lại W10, W11, W14, W15 |
| Luôn 0 V hoặc luôn 5 V | Encoder chưa có nguồn, hoặc nhầm dây đen với mass | Đo nâu–xanh phải có 12 V |
| Số đếm chỉ dao động 0, 1 | Mất kênh B | Đo riêng dây trắng |
| 10 vòng được khoảng một nửa | Mất một kênh hoặc sai loại P/R | Đọc nhãn encoder |
| `loi` tăng khi quay chậm | Dây lỏng hoặc nhiễu | Lắc nhẹ đầu nối, xem có tăng không |

## 5. Bài 2D: driver và động cơ

### Đấu nối

Nối W1–W5, C1, W16–W20, R5, W21–W24. Lắp lại cầu chia của bài 2A vào A0. **Không nối encoder.** Kẹp chặt động cơ xuống bàn, tháo puli và đai, để tay gần S1.

Màu dây JGA25-370 theo các trang bán hàng [TK], phải kiểm lại:

| Dây | Chức năng | Nối tới |
|---|---|---|
| đỏ, trắng | Hai cực động cơ (đo với nhau ≈ 9 Ω [T]) | M+, M− |
| **xanh dương** | **Dương** của Hall | 5 V (ở encoder Omron, dây xanh lại là 0 V) |
| đen | Âm của Hall | GND |
| vàng, xanh lá | Hall A, B | D20, D21 |

### Các bước

| # | Làm | Đạt khi / ghi lại | Kết quả đo |
|---|---|---|---|
| 1 | Chỉ bật 12 V, chưa cắm USB; đo EN–GND và M+–M− | EN < 0,5 V, M+–M− ≈ 0 V, trục không quay | |
| 2 | Cắm USB, nạp `test_motor`. Trong lúc nạp quan sát trục | Trục không nhúc nhích | |
| 3 | Gửi `h`, quay tay trục ra đúng 10 vòng | Số đếm / 10 → ghi vào `HALL_CPR_OUT` | |
| 4 | `v 3 1000`, rồi `v -3 1000` | Quay hai chiều; số đếm trái dấu; `loi` = 0 | |
| 5 | `v 3 2000`, giữa chừng gửi `x` | Dừng ngay | |
| 6 | `v 3 2000`, giữa chừng nhấn S1 | Dừng, không tự chạy lại khi nhả | |
| 7 | `d` | Vùng chết hai chiều, ba lần | |
| 8 | `r 12` | `min` ≥ 11 V; `max` < 20 V | |
| 9 | Nạp `test_step`; `s 3`, `s 6`, `s 9`, `s 12`, rồi các giá trị âm, mỗi mức 3 lần | Bảng tốc độ và τ | |
| 10 | Đo R (cách làm bên dưới) | Dự đoán 9,23 Ω [T] | |

Hall loại này thường được ghi 11 xung mỗi vòng trục động cơ [TK]. Với hộp số 4,4:1 và đếm ×4 thì dự đoán khoảng 194 đếm/vòng trục ra. Dùng để đối chiếu với bước 3, không điền thay số đo.

**Đo R khi trục bị giữ:** mắc ampe kế (thang 10 A) nối tiếp W4. Giữ chặt trục ra, gửi `v 3 2000`, đọc dòng I. R = 3 V / I, dự đoán khoảng 0,33 A. Lặp lại ở 5 vị trí trục rồi lấy trung bình. Cách này tốt hơn ohm kế vì điện trở tiếp xúc chổi than thay đổi theo dòng. Nếu nguồn không đúng 12,0 V thì sửa `V_SUPPLY` trong `config.h` trước.

### Tính thông số từ số đo

Vẽ tốc độ góc trục ra ω (rad/s) theo V, khớp đường thẳng qua các điểm:

```
ω = (V − V_dz) / K_e,out      (bỏ qua ma sát nhớt)

độ dốc        → K_e,out = 1 / độ dốc
giao trục V   → V_dz
β + ma sát    → tách ở Phần 4 khi đã lắp lên xe
m_qđ = τ_m · F_s / v_nl       (τ_m đo khi động cơ chạy không)
```

Vì sao `test_step` không lấy sai phân: mỗi mili giây Hall chỉ có khoảng 4 đếm, tính vận tốc sẽ rất thô. Góc quay sau bước điện áp là q = ω₀(t − τ) + ω₀τe^(−t/τ). Khi t lớn, đường này thành đường thẳng cắt trục thời gian đúng tại t = τ, nên chỉ cần khớp đoạn 300–600 ms.

**Kiểm chứng phương pháp [MP].** Đặt một động cơ giả có thông số biết trước, chạy đúng các chương trình này:

| Thông số | Đặt trong mô hình | Chương trình tìm lại |
|---|---|---|
| τ | 40 ms | 40,2–41,9 ms |
| K_e,out (từ độ dốc 3–12 V) | 0,080 V·s/rad | 0,080 V·s/rad |
| V_dz (từ giao trục V) | 1,20 V | 1,22 V |
| V_dz (từ lệnh `d`) | 1,20 V | 1,45 V |

Lệnh `d` cho số lớn hơn vì phải đợi trục quay đủ nhanh mới nhận ra. Vì vậy **dùng V_dz từ đường thẳng để bù vùng chết**; số của `d` chỉ để kiểm tra nhanh và so hai chiều.

Đây chỉ là kiểm chứng cách tính. Động cơ giả dùng số giả định, không nói gì về động cơ thật.

### Bảng ghi `test_step`

| V | Tốc độ (đếm/s) | ω (rad/s) | τ lần 1 | lần 2 | lần 3 |
|---|---|---|---|---|---|
| 3 | | | | | |
| 6 | | | | | |
| 9 | | | | | |
| 12 | | | | | |
| −3 | | | | | |
| −6 | | | | | |
| −9 | | | | | |
| −12 | | | | | |

## 6. Kết thúc Phần 2

| Kết quả | Quyết định |
|---|---|
| 2C đạt mức 1.00 ở cả hai pha | Giữ Mega, được phép hàn ở Phần 3 |
| 2A đạt | Giữ nguồn và nút dừng khẩn |
| 2B đạt | Chốt R1–R4 = 2,2 kΩ |
| 2D có số | Cập nhật R, K_e, V_dz, τ_m trong bảng thông số thành [ĐO] |

Lưu cho đồ án: ảnh từng cách lắp, nội dung Serial Monitor của mỗi bài, và CSV của `test_step` (lệnh `p`).

---
**Chạy lại mô phỏng** (không bắt buộc): `firmware/sim/build.sh <tên>` rồi `firmware/sim/build/sim_mega`, cách dùng ghi ở đầu `sim_mega.c`. simavr không mô phỏng nhiễu, dây dẫn hay dung sai linh kiện, nên không thay được phép đo thật.

**Nguồn tham khảo [TK]:** màu dây và 11 xung của JGA25-370: [Abra Electronics](https://abra-electronics.com/electromechanical/motors/gear-motors/metal-gearmotors/jga25-370-series/jga25-370-e.html), [manuals.plus](https://manuals.plus/asin/B0CG4DGQF6). Mất xung khi đọc encoder bằng `digitalRead()` trong ngắt, lý do ở đây đọc thẳng thanh ghi: [hessmer.org](http://www.hessmer.org/blog/2011/01/30/quadrature-encoder-too-fast-for-arduino-with-solution/).
