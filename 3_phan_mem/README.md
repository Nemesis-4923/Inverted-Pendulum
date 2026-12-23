[⬅ Trang chính](../README.md)

# 3. Phần mềm và các bài thử

| Thư mục | Có gì |
|---|---|
| [tests](tests) | Năm bài thử phần tử, làm lần lượt từ bài 1 |
| [libraries/ConLacHW](libraries/ConLacHW/src) | Code dùng chung: encoder, driver, nhịp 5 ms. Mọi hằng số ở [`config.h`](libraries/ConLacHW/src/config.h) |
| [sim](sim) | Chạy chương trình trên Mega mô phỏng (không bắt buộc) |

Chương trình điều khiển PID và LQR sẽ thêm vào đây sau khi thử xong phần tử.

Mỗi bài thử có một thư mục riêng, trình bày theo cùng một khung như trong đồ án:

**Mục đích → Nội dung thử → Thiết bị → Cách kết nối → Sơ đồ → Kết quả → Nhận xét**

Phần Kết quả tách rõ **mô phỏng** (đã có) và **phần cứng thật** (bảng trống, điền khi đo).

## Mỗi bài thử có một sơ đồ riêng

Các bài thử chỉ nối phần mạch cần kiểm tra, trên breadboard. Nhờ vậy khi có lỗi thì biết ngay lỗi nằm ở đâu. Thử xong hết mới ghép thành **mạch hoàn chỉnh**.

| | Mega | Nguồn 12 V | Nút dừng khẩn | 2 encoder | Driver | Động cơ |
|---|---|---|---|---|---|---|
| Bài 1 | ● | | | | | |
| Bài 2 | ● | ● | ● | | | |
| Bài 3 | ● | ● | | ● | | |
| Bài 4, 5 | ● | ● | ● | | ● | ● |
| **Mạch hoàn chỉnh** | ● | ● | ● | ● | ● | ● |

## Lộ trình

### Bước 1. Thử từng phần tử (đang ở đây)

| Xong | Bài | Trả lời câu hỏi |
|---|---|---|
| ☐ | [Bài 1. Khả năng đếm của Mega](tests/bai1_test_isr_load/README.md) | Có giữ Mega được không? |
| ☐ | [Bài 2. Nguồn và nút dừng khẩn](tests/bai2_test_supply/README.md) | Nguồn có đủ khỏe không? |
| ☐ | [Bài 3. Hai encoder](tests/bai3_test_encoder/README.md) | Có đếm đúng số xung không? |
| ☐ | [Bài 4. Driver và động cơ](tests/bai4_test_motor/README.md) | Có chạy đúng và dừng được không? |
| ☐ | [Bài 5. Đo thông số động cơ](tests/bai5_test_step/README.md) | R, K_e, vùng chết, τ_m bằng bao nhiêu? |

### Bước 2. Ghép mạch hoàn chỉnh (chưa viết)

Thử nhiễu, hàn lên proto shield theo [mạch hoàn chỉnh](../2_phan_cung/README.md), thử an toàn khi chưa gắn con lắc.

### Bước 3. Chạy hệ thống (chưa viết)

Lắp lên xe, đo thông số xe, chỉnh PID và LQR trên mô phỏng, chạy thật.

## Cài đặt phần mềm (làm một lần)

1. Tải repo về máy: nút **Code → Download ZIP**, rồi giải nén.
2. Arduino IDE → **File → Preferences → Sketchbook location** → chọn thư mục `3_phan_mem` vừa giải nén. Đóng và mở lại IDE.
3. **Tools → Board** → Arduino Mega or Mega 2560. **Tools → Port** → chọn cổng COM của Mega.
4. **File → Sketchbook → tests** → chọn bài cần nạp.
5. Serial Monitor: **500000 baud**, **Newline**.

Báo lỗi `ConLacHW.h: No such file` nghĩa là bước 2 chưa đúng thư mục.

## Quy tắc an toàn

1. Đổi dây khi **đã tắt 12 V và rút USB**.
2. Cấp điện: cắm USB trước, bật 12 V sau. Khi tắt thì ngược lại.
3. Không đưa 12 V vào bất kỳ chân nào của Mega, kể cả VIN.
4. Dây **đen của encoder là tín hiệu**, không phải mass.
5. Tụ 1000 µF phải đúng cực.
6. Khi có động cơ: kẹp chặt, để tay gần nút dừng khẩn.

## Khi gặp vướng

Ghi lại ba thứ: đang ở bài nào, bước nào; nội dung Serial Monitor; ảnh chụp mạch.
