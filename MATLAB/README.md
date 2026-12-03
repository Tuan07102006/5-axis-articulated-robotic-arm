# Không gian làm việc MATLAB

Thư mục này **nằm ngoài `Firmware/`** để CMake không quét nhầm các file sinh code. Chỉ chép mã C đã sinh và kiểm chứng xong vào `Firmware/Modules/<Tên_module>/`.

| Thư mục | Nội dung |
| :--- | :--- |
| `kinematics/` | Mô hình D–H (`rigidBodyTree`), kiểm chứng FK/IK, xuất bộ dữ liệu đối chiếu cho `Firmware/Tests/test_kinematics.c`. |
| `trajectory/` | Thử nghiệm nội suy đa thức bậc 7 và tối ưu thời gian $T_{\text{opt}}$. |
| `calibration/` | Fit đường đặc tính ADC ↔ góc cho từng servo từ số liệu đo. |
| `voice_ai/` | Dataset `.wav` (thu từ thẻ SD), trích MFCC, huấn luyện & lượng tử hóa mô hình KWS `int8`. |
| `analysis/` | Đọc log từ thẻ SD / USB, vẽ góc đặt so với góc đo, sai số và độ lặp lại. |

> [!WARNING]
> Tham số MFCC trong `voice_ai/` (tần số lấy mẫu, cửa sổ, FFT, số băng Mel...) phải **giống hệt** bản cài đặt trên STM32, nếu không độ chính xác trên mạch sẽ giảm mạnh.
