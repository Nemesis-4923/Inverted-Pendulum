[⬅ Mô phỏng MATLAB](../README.md)

# Bộ điều khiển LQR

**Trạng thái: chưa thiết kế.**

> **Ý chính**
> - LQR phản hồi **cả bốn trạng thái** (vị trí, góc và hai vận tốc) bằng một bộ hệ số K. Việc chọn Q, R quyết định đánh đổi giữa độ nhanh, hành trình xe và điện áp.
> - K phải tính với **khối lượng xe cân thật**, không dùng 0,5 kg thiết kế.

## 1. Mục đích

Thiết kế LQR giữ được con lắc thẳng đứng và xe gần giữa ray, làm một trong hai bộ điều khiển để so sánh.

## 2. Mô hình và thông số

Luật điều khiển u = −K·[x, ẋ, θ, θ̇]ᵀ, với K tìm từ bài toán cực tiểu

$$J = \sum_{k=0}^{\infty} \left( \mathbf{x}_k^T Q \mathbf{x}_k + u_k^T R u_k \right)$$

Rời rạc hóa mô hình bằng `c2d` (ZOH, 5 ms) rồi giải bằng `dlqr`. Chọn Q, R ban đầu theo quy tắc Bryson.

| | Giá trị |
|---|---|
| Q | |
| R | |
| K = [k_x, k_ẋ, k_θ, k_θ̇] | |

## 3. Cách chạy

## 4. Kết quả

| Bài thử | Thời gian ổn định (s) | Góc lớn nhất (°) | Xe đi xa nhất (mm) | Điện áp lớn nhất (V) |
|---|---|---|---|---|
| Thả từ 3° | | | | |
| Thả từ 5° | | | | |
| Đẩy nhẹ 5 mN·s | | | | |
| Đẩy nhẹ 10 mN·s | | | | |

## 5. Nhận xét
