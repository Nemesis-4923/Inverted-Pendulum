[⬅ Phần mềm và các bài thử](../../README.md)

# Bài 3. Thử hai encoder

Chương trình: `bai3_test_encoder.ino`

> **Ý chính**
> - Encoder góc phải cho **8000 đếm/vòng**, encoder vị trí **1200 đếm/vòng**, không mất xung.
> - Mô phỏng: đếm đúng, đúng chiều, không trôi khi đảo chiều.
> - Yếu tố then chốt là **đo mức điện áp trước khi nối vào Mega**: chỉ được thấy 0 V hoặc 5 V.

## 1. Mục đích

- Xác nhận ngõ ra encoder ở mức 0/5 V, an toàn cho Mega, dù encoder được cấp 12 V.
- Xác nhận số đếm mỗi vòng đúng thiết kế: góc 8000 (đếm ×4), vị trí 1200 (đếm ×2).
- Xác nhận không mất xung khi quay nhanh và quay đảo chiều.

## 2. Nội dung thử

Encoder E6B2-CWZ6C có ngõ ra NPN cực thu hở: chỉ kéo được xuống 0 V, còn mức cao do điện trở kéo lên quyết định. Điện trở nối lên 5 V của Mega nên tín hiệu là 0–5 V. Bước 1 kiểm tra điều này **trước khi** nối vào Mega; các bước sau so số đếm với số vòng quay thật.

**Các bước và tiêu chí đạt:**

| # | Thực hiện | Đạt khi |
|---|---|---|
| 1 | **Chưa cắm** phần nét đứt trên sơ đồ. Cắm USB, bật 12 V, quay trục thật chậm, đo dây đen và dây trắng so với GND | Chỉ thấy 0–0,4 V hoặc 4,5–5,2 V |
| 2 | Tắt 12 V, rút USB, cắm phần nét đứt. Cấp điện lại, nạp chương trình | Số đếm đứng yên khi không chạm trục |
| 3 | Đánh dấu trục, gửi `z`, quay đúng 10 vòng | Góc 80 000 ± 50; vị trí 12 000 ± 10 |
| 4 | Quay ngược 10 vòng về dấu | Về 0, cùng sai số |
| 5 | Quay nhanh bằng tay 10 giây | `loi` = 0, `lo nhip` = 0 |
| 6 | Ghi chiều quay cho số dương, nhìn từ đầu trục | Chỉ ghi lại |

Sai số ở bước 3 là do canh dấu bằng mắt (khoảng ±2–3°). Quay 10 vòng để sai số này chia cho 10.

## 3. Thiết bị

| Thiết bị | SL | Vai trò trong bài |
|---|---|---|
| Encoder E6B2-CWZ6C 2000 P/R | 1 | Đối tượng thử, đo góc θ |
| Encoder E6B2-CWZ6C 600 P/R | 1 | Đối tượng thử, đo vị trí x |
| Điện trở 2,2 kΩ | 4 | Kéo A, B lên 5 V |
| Nguồn 12 VDC | 1 | Cấp encoder |
| Arduino Mega 2560, laptop | 1 | Đếm và hiển thị |
| Đồng hồ vạn năng | 1 | Đo mức điện áp ngõ ra |

Tháo mạch của bài 2 trước, vì dùng lại bốn điện trở 2,2 kΩ. Chưa cần driver, động cơ.

## 4. Cách kết nối

> ⚠️ Dây **đen là tín hiệu A, không phải mass**. Bốn điện trở kéo lên **5V của Mega**; kéo nhầm lên 12 V sẽ hỏng Mega.

| Dây | Từ | Đến |
|---|---|---|
| 1, 2 | Nguồn (+), (−) | Hàng 12 V và hàng GND trên breadboard |
| 3, 7 | **Nâu** của mỗi encoder | Hàng 12 V |
| 4, 8 | **Xanh** của mỗi encoder | Hàng GND |
| 5 | **Đen**, encoder góc (kênh A) | D2, kèm 2,2 kΩ lên 5V |
| 6 | **Trắng**, encoder góc (kênh B) | D3, kèm 2,2 kΩ lên 5V |
| 9 | **Đen**, encoder vị trí (kênh A) | D18, kèm 2,2 kΩ lên 5V |
| 10 | **Trắng**, encoder vị trí (kênh B) | D19, kèm 2,2 kΩ lên 5V |
| 11 | Chân 5V của Mega | Đầu trên của bốn điện trở |
| 12 | GND của Mega | Hàng GND |

Dây cam (kênh Z) không dùng, bọc lại.

## 5. Sơ đồ

![Hình 3. Sơ đồ nối dây bài 3](so_do.png)

*Hình 3. Sơ đồ nối dây bài 3. Phần nét đứt chỉ nối sau khi bước 1 đạt.*

## 6. Kết quả

### 6.1 Mô phỏng

Encoder giả quay thuận 1 vòng trong 1 giây, dừng, rồi quay ngược về:

| Trạng thái | Góc | Vị trí | Số lỗi |
|---|---|---|---|
| Sau 1 vòng thuận | 8000 đếm = 360,00° | 1200 đếm = 40,00 mm | 0 |
| Sau khi quay về | 0 | 0 | 0 |

### 6.2 Phần cứng thật

Ngày đo: ……

| Đại lượng | Encoder góc | Encoder vị trí |
|---|---|---|
| Mức thấp kênh A / B (V) | | |
| Mức cao kênh A / B (V) | | |
| Số đếm sau 10 vòng | | |
| Số đếm sau khi quay về | | |
| `loi` sau 10 giây quay nhanh | | |
| Chiều quay cho số dương | | |

## 7. Nhận xét

**Từ mô phỏng:** thuật toán đếm cho đúng 8000 và 1200 đếm mỗi vòng, đúng chiều, không trôi khi đảo chiều. Mô phỏng không có nhiễu, không có dây dẫn, nên chưa nói gì về chất lượng tín hiệu thật.

**Phần cứng thật:** *chưa có số đo; bổ sung sau khi điền bảng 6.2.* Cần trả lời:

- Mức điện áp có nằm trong 0–0,4 V và 4,5–5,2 V không?
- Số đếm sau 10 vòng lệch bao nhiêu, có nằm trong sai số canh dấu không?
- Có giữ được giá trị 2,2 kΩ cho điện trở kéo lên không?

<details><summary><b>Khi không đạt</b></summary>

| Hiện tượng | Nguyên nhân thường gặp | Cách kiểm tra |
|---|---|---|
| Mức cao là 12 V | Điện trở kéo nhầm lên 12 V | Tắt nguồn ngay, dò lại dây 11 |
| Luôn 0 V hoặc luôn 5 V | Encoder chưa có nguồn, hoặc nhầm dây đen với mass | Đo nâu–xanh phải có 12 V |
| Số chỉ nhảy 0, 1 | Mất kênh B | Đo riêng dây trắng |
| 10 vòng chỉ được khoảng một nửa | Mất một kênh hoặc sai loại P/R | Đọc nhãn encoder |
| `loi` tăng khi quay chậm | Dây lỏng hoặc nhiễu | Lắc nhẹ đầu nối |
</details>
