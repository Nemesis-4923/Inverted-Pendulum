[⬅ Trang chính](README.md)

# Cách tải kết quả lên GitHub

Làm hoàn toàn trên trình duyệt, không cần cài gì.

## Tải file lên

1. Mở đúng thư mục cần để file (bảng bên dưới).
2. Góc trên bên phải: **Add file → Upload files**.
3. Kéo thả file vào trang. Kéo cả thư mục cũng được.
4. Ô **Commit changes**: ghi một câu nói file này là gì, ví dụ `Thêm kết quả mô phỏng LQR, thả từ 5 độ`.
5. Giữ lựa chọn **Commit directly to the main branch**, bấm **Commit changes**.

| Bạn có | Để vào |
|---|---|
| File `.m`, `.slx` và hình mô phỏng | Thư mục con phù hợp trong [1_mo_phong_matlab](1_mo_phong_matlab/README.md) |
| Bản vẽ mạch, datasheet, danh sách linh kiện | [2_phan_cung](2_phan_cung/README.md) |
| Chương trình Arduino | [3_phan_mem](3_phan_mem/README.md) |
| File CSV đo được | [4_ket_qua_thuc_nghiem/du_lieu](4_ket_qua_thuc_nghiem/du_lieu/README.md) |
| Ảnh, đồ thị, video chạy thật | [4_ket_qua_thuc_nghiem/hinh](4_ket_qua_thuc_nghiem/hinh/README.md) |

## Sửa chữ hoặc điền bảng

1. Mở file `README.md` của thư mục.
2. Bấm biểu tượng **bút chì** ở góc phải.
3. Điền số vào giữa các dấu `|`. Tab **Preview** để xem trước.
4. Bấm **Commit changes**.

Chèn hình: tải hình lên trước, rồi viết `![Tên hình](ten_file.png)`.

## Lưu ý

- Đây là repo **công khai**, ai cũng xem được. Không tải lên thông tin cá nhân, mật khẩu, tài liệu chưa được phép chia sẻ.
- Tên file viết không dấu, không khoảng trắng: `lqr_tha_5do.png`.
- Tải qua trình duyệt, mỗi file tối đa 25 MB. Video lớn thì để trên YouTube hoặc Drive rồi dán liên kết.
- Không tải thư mục `slprj` và file `.slxc`, `.asv` của MATLAB: đó là file tạm.
- Lỡ sửa sai cũng không mất: bấm **History** ở góc phải của file để xem mọi phiên bản cũ.

## Vài từ hay gặp

| Từ | Nghĩa |
|---|---|
| Repository (repo) | Thư mục dự án trên GitHub |
| Commit | Một lần lưu, kèm ghi chú đã đổi gì |
| Branch (nhánh) | Một bản song song của dự án. Repo này chỉ dùng nhánh `main` |
| Pull request | Đề nghị gộp một nhánh vào `main`. Làm một mình thì không cần |
