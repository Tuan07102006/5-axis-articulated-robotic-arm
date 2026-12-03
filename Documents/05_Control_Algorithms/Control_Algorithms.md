# Mô hình Toán học & Thuật toán Điều khiển Cánh tay Robot 5-DOF

## 1. Cấu trúc Khớp nối & Bảng tham số Denavit–Hartenberg (D–H)

Cánh tay gồm 5 khớp quay (Revolute): **Đế (Base)**, **Vai (Shoulder)**, **Khuỷu (Elbow)**, **Gập cổ tay (Tool Pitch)** và **Xoay cổ tay (Tool Roll)**, kèm cơ cấu chấp hành thứ 6 là **Đầu kẹp (Gripper)**.

| Khớp ($i$) | Tên khớp | Biến khớp ($\theta_i$) | Độ lệch ($d_i$) | Chiều dài ($a_i$) | Góc xoắn ($\alpha_i$) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| **1** | Base (Đế) | $\theta_1$ | $d_1$ | $0$ | $-\pi/2$ |
| **2** | Shoulder (Vai) | $\theta_2$ | $0$ | $a_2$ | $0$ |
| **3** | Elbow (Khuỷu) | $\theta_3$ | $0$ | $a_3$ | $0$ |
| **4** | Tool Pitch (Gập cổ tay) | $\theta_4$ | $0$ | $a_4$ | $-\pi/2$ |
| **5** | Tool Roll (Xoay cổ tay) | $\theta_5$ | $d_5$ | $0$ | $0$ |

> **Ánh xạ Góc D–H ($\theta_i$, rad) ↔ Góc Động cơ Servo ($\phi_i$, `0°..180°`):**
> $$\phi_{i,\text{servo (deg)}} = \phi_{i,\text{zero}} + s_i \cdot g_i \cdot \left(\theta_{i,\text{DH (rad)}} \cdot \frac{180^\circ}{\pi}\right), \quad s_i \in \{+1, -1\}$$
> Mọi kiểm tra giới hạn cơ khí đều thực hiện sau khi quy đổi về $\phi_{i,\text{servo}} \in [\phi_{i,\min}, \phi_{i,\max}]$.

---

## 2. Động học Thuận (Forward Kinematics)

Với $C_i = \cos\theta_i, S_i = \sin\theta_i, \theta_{23} = \theta_2 + \theta_3, \theta_{234} = \theta_2 + \theta_3 + \theta_4$:

$$R = \begin{bmatrix} C_1 C_{234} C_5 + S_1 S_5 & -C_1 C_{234} S_5 + S_1 C_5 & -C_1 S_{234} \\ S_1 C_{234} C_5 - C_1 S_5 & -S_1 C_{234} S_5 - C_1 C_5 & -S_1 S_{234} \\ -S_{234} C_5 & S_{234} S_5 & -C_{234} \end{bmatrix}$$

$$\begin{cases}
p_x = C_1(a_2 C_2 + a_3 C_{23} + a_4 C_{234} - d_5 S_{234}) \\
p_y = S_1(a_2 C_2 + a_3 C_{23} + a_4 C_{234} - d_5 S_{234}) \\
p_z = d_1 - a_2 S_2 - a_3 S_{23} - a_4 S_{234} - d_5 C_{234}
\end{cases}$$

Góc định hướng Euler Z–Y–X $(\alpha, \beta, \gamma)$:
$$\alpha = \text{atan2}(R_{32}, R_{33}), \quad \beta = \text{atan2}\left(-R_{31}, \sqrt{R_{32}^2 + R_{33}^2}\right), \quad \gamma = \text{atan2}(R_{21}, R_{11})$$

---

## 3. Động học Nghịch Giải tích (Inverse Kinematics — An toàn số học trên STM32)

1. **Góc đế ($\theta_1$)**:
   - Nếu $\sqrt{p_x^2 + p_y^2} < 10^{-4}\,\text{m}$ (kỳ dị thẳng đứng trên trục $Z_0$): giữ $\theta_1 = \theta_{1,\text{curr}}$.
   - Ngược lại: $\theta_1 = \text{atan2}(p_y, p_x)$ *(có thể xét thêm nhánh ngả lưng $\theta_1 \pm \pi$)*.
2. **Góc xoay cổ tay ($\theta_5$) & Tổng góc gập ($\theta_{234}$)** *(khử hoàn toàn kỳ dị chia cho $C_5 = 0$)*:
   $$\theta_5 = \text{atan2}\big(-(R_{21} C_1 - R_{11} S_1), \; -(R_{22} C_1 - R_{12} S_1)\big)$$
   $$\theta_{234} = \text{atan2}\big(-R_{13} C_1 - R_{23} S_1, \; -R_{33}\big)$$
   *(Nếu điều khiển trực tiếp 5 thông số $(p_x, p_y, p_z, \theta_{234}, \theta_5)$, truyền thẳng $\theta_{234}$ và $\theta_5$ xuống bước 3).*
3. **Góc khuỷu ($\theta_3$) và Góc vai ($\theta_2$)**:
   $$k_1 = p_x C_1 + p_y S_1 - a_4 C_{234} + d_5 S_{234}, \quad k_2 = d_1 - p_z - a_4 S_{234} - d_5 C_{234}$$
   $$D = \frac{k_1^2 + k_2^2 - a_2^2 - a_3^2}{2 a_2 a_3}$$
   - Nếu $|D| > 1.0001$: điểm nằm ngoài vùng làm việc (`KIN_ERR_OUT_OF_REACH`). Kẹp $D \in [-1, 1]$ trước khi tính:
   $$\theta_3 = \text{atan2}\left(\pm\sqrt{1 - D^2}, \; D\right)$$
   $$\theta_2 = \text{atan2}\big(k_2(a_2 + a_3 C_3) - k_1 a_3 S_3, \; k_1(a_2 + a_3 C_3) + k_2 a_3 S_3\big)$$
4. **Góc gập cổ tay ($\theta_4$)**: $\theta_4 = \theta_{234} - \theta_2 - \theta_3$.
5. **Chọn nghiệm tối ưu**: Lọc các bộ nghiệm thỏa mãn giới hạn cơ khí của `Joint`, chọn bộ nghiệm cực tiểu hóa $\sum_{i=1}^5 |\theta_i^{(k)} - \theta_{i,\text{curr}}|$.

---

## 4. Lập Kế hoạch Quỹ đạo Đa thức Bậc 7 & Tối ưu Thời gian

### 4.1. Nội suy Đa thức Bậc 7 Chuẩn hóa (Sơ đồ Horner tránh tràn số `float32`)
Với thời gian chuẩn hóa $\tau = \frac{t}{T} \in [0, 1]$ và $\Delta\theta = \theta_f - \theta_0$:
$$s(\tau) = \tau^4 \Big( 35 + \tau \big( -84 + \tau (70 - 20\tau) \big) \Big)$$
$$\theta(t) = \theta_0 + \Delta\theta \cdot s(\tau)$$
$$\dot{\theta}(t) = \frac{\Delta\theta}{T} \cdot 140\,\tau^3 (1 - \tau)^3, \quad \ddot{\theta}(t) = \frac{\Delta\theta}{T^2} \cdot 420\,\tau^2 (1 - \tau)^2 (1 - 2\tau)$$

### 4.2. Tối ưu Thời gian Chạy $T_{\text{opt}}$ (Conditional P-Control)
Sử dụng giá trị đỉnh giải tích:
$$\max|\dot{\theta}_i| = \frac{35}{16}\frac{|\Delta\theta_i|}{T} = 2.1875\frac{|\Delta\theta_i|}{T}, \quad \max|\ddot{\theta}_i| = \frac{84}{5\sqrt{5}}\frac{|\Delta\theta_i|}{T^2} \approx 7.5132\frac{|\Delta\theta_i|}{T^2}$$

Cập nhật lặp dưới 10 vòng cho từng khớp:
$$T_{\text{new}} = T + k_{\dot{\theta}}\left(\max|\dot{\theta}| - \dot{\theta}_{\max}\right) + k_{\ddot{\theta}}\left(\max|\ddot{\theta}| - \ddot{\theta}_{\max}\right)$$
Sau đó đồng bộ thời gian di chuyển chung cho cả 5 khớp: $T_{\text{sync}} = \max_{i=1..5} T_{i,\text{opt}}$.

*(Các bài báo gốc tham khảo được lưu trong thư mục con `Papers/`).*
