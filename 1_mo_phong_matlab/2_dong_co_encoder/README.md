[⬅ Mô phỏng MATLAB](../README.md)

# Kiểm tra động cơ và encoder đã chọn

> **Ý chính**
> - Động cơ, encoder và chu kỳ 5 ms **đủ để giữ cân bằng**: cả 8 trường hợp thử đều đạt.
> - Trường hợp xấu nhất xe đi **67 mm** trên giới hạn 160 mm, ổn định sau **0,68 s**.
> - Kết quả dựa trên thông số datasheet, chưa có ma sát khô và độ rơ, nên phải chạy lại khi có số đo.

## 1. Mục đích

Kiểm tra động cơ JGA25-370, encoder và chu kỳ 5 ms có đủ để giữ cân bằng theo yêu cầu hay không, **trước khi** thiết kế bộ điều khiển chính thức.

## 2. Mô hình và thông số

Hệ kín phi tuyến gồm: động cơ có bão hòa ±12 V, lượng tử của encoder (góc ×4, vị trí ×2), lọc vận tốc 20 Hz, trễ một chu kỳ. Bộ điều khiển ở đây là một LQR **tham chiếu chỉ để thử thiết bị**, không phải bộ điều khiển của đồ án.

| Bài thử | Nội dung |
|---|---|
| T1 | Thả tay từ góc lệch 3° và 5° |
| T2 | Đẩy nhẹ thanh: xung 5 và 10 mN·s, ở độ cao 0,35 m |
| T3 | Lặp T1, T2 trong điều kiện xấu: M = 0,25 kg, gốc góc lệch 0,5°, trễ 20 ms |

## 3. Cách chạy

*File chờ tải lên: `param_TB.m` (thông số), `build_ThietBi.m` (dựng mô hình), `run_ThietBi.m` (chạy và lưu hình).*

```matlab
build_ThietBi
run_ThietBi      % hình lưu vào thư mục results
```

## 4. Kết quả

| Thiết bị | Yêu cầu | Đã chọn |
|---|---|---|
| Động cơ, lực kẹt | ≥ 4 N | 6,16 N |
| Động cơ, tốc độ không tải | ≥ 0,8 m/s | 0,91 m/s |
| Encoder góc | ≥ 1250 P/R | 2000 P/R |
| Encoder vị trí | bước ≤ 0,5 mm | 0,033 mm |
| Chu kỳ điều khiển | ≤ 7 ms | 5 ms |

Cả 8 trường hợp T1–T3 đều giữ được cân bằng. Trường hợp xấu nhất: xe đi 67 mm, ổn định sau 0,68 s (theo kết quả đã ghi ngày 23/12/2026).

*Hình: chờ tải lên.*

## 5. Nhận xét

- Thiết bị đã chọn vượt yêu cầu ở mọi mục. Xe đi tối đa 67 mm so với giới hạn thử 160 mm, còn dư hơn một nửa hành trình.
- Mô phỏng **chưa có** ma sát khô, độ rơ hộp số và độ đàn hồi của đai, nên thực tế sẽ kém hơn. Riêng vùng chết 1,2 V đã thử thêm với bài thả 3° và vẫn đạt.
- Thông số động cơ lấy từ datasheet. Cần chạy lại khi có số đo ở [bài thử 5](../../3_phan_mem/tests/bai5_test_step/README.md).
