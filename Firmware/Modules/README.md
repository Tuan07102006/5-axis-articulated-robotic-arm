# Danh mục các Module Chức năng (`Firmware/Modules/`)

Mọi tệp `.c / .cpp` và `.h / .hpp` đặt trong các thư mục con của `Modules/` đều được `Firmware/CMakeLists.txt` tự động phát hiện khi biên dịch.

| Thư mục Module | Trạng thái | Nhiệm vụ chính |
| :--- | :---: | :--- |
| `Servo/` | Đã có nền tảng | Quản lý thông số servo, kiểm tra góc hợp lệ và điều khiển xung PWM (`TIM3`, `TIM4`). |
| `Motion/` | Đã có nền tảng | Điều phối chuyển động các trục theo nhịp thời gian thực (`TIM5` 20 ms). |
| `Feedback/` | Khung chờ code (GĐ 1) | Đọc `ADC1` DMA 6 kênh biến trở (`TIM2` 1 kHz), lọc nhiễu, quy đổi góc thực, Soft-Start & phát hiện kẹt trục. |
| `Safety/` | Khung chờ code (GĐ 2) | Xử lý ngắt khẩn cấp E-Stop (`PA8`), nút Reset (`PB10`) và máy trạng thái `INIT/IDLE/MOVING/STOPPING/FAULT`. |
| `Joint/` | Khung chờ code (GĐ 2) | Chuyển đổi 2 chiều giữa góc động học D–H $\theta_i$ (rad) và góc động cơ servo $\phi_i$ (`0°..180°`). |
| `Trajectory/` | Khung chờ code (GĐ 2) | Nội suy đa thức bậc 7 chuẩn hóa (Horner) và tối ưu thời gian chạy $T_{\text{opt}}$ (Conditional P-Control). |
| `Communication/` | Khung chờ code (GĐ 3) | Giao thức nhận lệnh và truyền luồng dữ liệu hiệu chuẩn qua cổng USB Type-C (`USB_DEVICE CDC`). |
| `Storage/` | Khung chờ code (GĐ 4) | Quản lý thẻ nhớ MicroSD (`SPI2 + FatFs`), đọc/ghi cấu hình hiệu chuẩn và kịch bản quỹ đạo `.csv`. |
| `VoiceAI/` | Khung chờ code (GĐ 5) | Thu âm `INMP441` (`I2S3` + nút `PB4`) ra file `.wav` và chạy suy luận mạng CNN lượng tử hóa `int8` (KWS). |
| `Kinematics/` | Khung chờ code (GĐ 6) | Giải Động học Thuận (FK) và Động học Nghịch (IK) giải tích cho cánh tay 5 bậc tự do. |
