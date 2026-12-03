# Lộ trình Triển khai Firmware & Hướng dẫn Tự Code

## 1. Tổng quan 6 Giai đoạn Phát triển (`Firmware/Modules/`)

| Giai đoạn | Module mục tiêu | Nội dung triển khai |
| :---: | :--- | :--- |
| **GĐ 0** | `Modules/Servo/` | Mở dải xung hiệu chuẩn `500–2500 µs`, bổ sung `BSP_ServoPWM_StopAll()`, trả về `Servo_Status` cho `Servo_Configure()`, cập nhật Unit Test. |
| **GĐ 1** | `Modules/Feedback/` | Đọc 6 kênh biến trở qua `TIM2 (1 kHz) + ADC1 + DMA2` (`bsp_servo_adc`), lọc trung bình 16 mẫu, quy đổi góc (hỗ trợ cả biến trở thuận/ngược), phát hiện đứt dây & kẹt trục, khởi động **Soft-Start** chống giật. |
| **GĐ 2** | `Modules/Safety/`<br>`Modules/Joint/`<br>`Modules/Trajectory/`<br>`Modules/Motion/` | Máy trạng thái `INIT/IDLE/MOVING/STOPPING/FAULT` với **E-Stop (`PA8`)** & **Reset (`PB10`)**; quy đổi góc D–H ↔ góc Servo; nội suy **đa thức bậc 7** + tối ưu $T_{\text{opt}}$ đồng bộ 6 trục trong ngắt `TIM5 (20 ms)`. |
| **GĐ 3** | `Modules/Communication/` | Giao tiếp cổng COM ảo qua **USB Type-C (`USB_DEVICE CDC`)** phục vụ gửi lệnh điều khiển & xuất luồng dữ liệu hiệu chuẩn sang PC/MATLAB. |
| **GĐ 4** | `FATFS/Target/user_diskio.c`<br>`Modules/Storage/` | Driver thẻ nhớ MicroSD qua `SPI2` (`PB12–PB15`), lưu thông số hiệu chuẩn `config.ini` và chế độ **Teach & Playback** đọc/ghi quỹ đạo `.csv`. |
| **GĐ 5** | `Modules/VoiceAI/` | Thu âm `16 kHz` từ Micro `INMP441` (`I2S3` + nút giữ nói `PB4`) ghi file `.wav` lên thẻ SD để train trên MATLAB; nhúng MFCC + mạng CNN `int8` nhận khẩu lệnh. |
| **GĐ 6** | `Modules/Kinematics/` | Giải Động học Thuận & Nghịch giải tích 5-DOF theo bảng D–H chuẩn *(có thể code và chạy Unit Test trên PC song song với các giai đoạn phần cứng)*. |

---

## 2. Đặc tả Chi tiết Giai đoạn 0 & Giai đoạn 1

### 2.1. Chỉnh sửa `Modules/Servo/` (Giai đoạn 0)
- **`bsp_servo_pwm.h / .c`**:
  - Mở giới hạn phần cứng: `#define SERVO_PWM_ABS_MIN_US 500U`, `#define SERVO_PWM_ABS_MAX_US 2500U`.
  - Thêm hàm `void BSP_ServoPWM_StopAll(void);` dừng cả 6 kênh PWM.
- **`servo.h / .c`**:
  - Thêm `SERVO_INVALID_CONFIG` vào `Servo_Status`; đổi nguyên mẫu thành `Servo_Status Servo_Configure(uint8_t servo_id, Servo_Config config);`.
  - Trong `Servo_Init()`: khởi tạo `servo_angles[i] = 90.0f`, giữ mặc định an toàn `1000–2000 µs`, cho phép `Servo_Configure()` nhận dải `500–2500 µs`.

### 2.2. Xây dựng `Modules/Feedback/` (Giai đoạn 1)
- **`bsp_servo_adc.h / .c`**:
  - Khai báo `static volatile uint16_t adc_dma_buf[16][6];`.
  - `BSP_ServoADC_Start()`: gọi `HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_dma_buf, 16 * 6)` trước, sau đó gọi `HAL_TIM_Base_Start(&htim2)`.
  - `BSP_ServoADC_ReadRawAvg(servo_id, &out_adc)`: cộng dồn 16 hàng của cột `servo_id`, chia 16 có làm tròn `(sum + 8U) >> 4U`.
- **`servo_feedback.h / .c`**:
  - Cấu hình từng trục gồm: `enabled`, `min_angle`, `max_angle`, `adc_at_min_angle`, `adc_at_max_angle`, `stall_error_deg`, `stall_timeout_ms`.
  - Kiểm tra đứt/chập dây khi `raw_adc < 30 || raw_adc > 4065` (`SERVO_FB_WIRE_FAULT`).
  - Quy đổi có dấu tự động đúng cho cả biến trở thuận và ngược:
    $$\text{ratio} = \text{clamp}_{[0,1]}\left(\frac{\text{raw\_adc} - \text{adc\_at\_min}}{\text{adc\_at\_max} - \text{adc\_at\_min}}\right), \quad \text{angle} = \text{min\_angle} + \text{ratio} \cdot (\text{max\_angle} - \text{min\_angle})$$
- **Quy trình Soft-Start trong `main.c`**:
  1. Gọi `BSP_ServoADC_Start();`
  2. Chờ **`HAL_Delay(25U);`** để điền đầy 16 lượt mẫu thực tế vào `adc_dma_buf`.
  3. Đọc góc thực `ServoFeedback_ReadAngle(i, &angle)` → gọi `Servo_SetAngle(i, angle)` **trước**, gọi `BSP_ServoPWM_Start(i)` **sau** để triệt tiêu hoàn toàn hiện tượng giật cánh tay lúc bật điện.
