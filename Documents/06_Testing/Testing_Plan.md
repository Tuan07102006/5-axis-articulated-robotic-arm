# Kế hoạch & Nhật ký Kiểm thử Hệ thống (Testing Plan)

## 1. Kiểm thử Phần cứng & Nguồn điện (`Hardware Bring-up`)
- [ ] Đo điện áp không tải đầu ra Mini Buck đạt `5.00V ± 0.1V` trước khi cắm BlackPill.
- [ ] Đo điện áp không tải đầu ra Buck 300W đạt `6.00V ± 0.1V` trước khi cắm Servo.
- [ ] Kiểm tra nút nấm E-Stop: nhấn nút ngắt hoàn toàn nguồn `6.0V` sau Relay `K1`, nhánh `5.0V` vẫn duy trì nuôi STM32.
- [ ] Đo điện áp trên 6 chân `PA0..PA5` khi xoay hết hành trình từng khớp: tất cả nằm trong dải an toàn `0V – 3.30V`.
- [ ] Đo dòng tiêu thụ nhánh `6V` khi đứng yên, khi chuyển động không tải và khi mang tải định mức.

## 2. Kiểm thử Đơn vị Phần mềm trên Máy tính (`Firmware/Tests/`)
- [ ] `test_servo.c`: Kiểm tra giới hạn góc, quy đổi xung `500–2500 µs`, từ chối cấu hình không hợp lệ.
- [ ] `test_servo_motion.c`: Kiểm tra nội suy chuyển động và xử lý trạng thái bận.
- [ ] `test_servo_feedback.c`: Kiểm tra quy đổi ADC thuận/ngược, bắt lỗi đứt dây (`WIRE_FAULT`), phát hiện kẹt trục (`STALLED`).
- [ ] `test_kinematics.c`: Kiểm chứng chéo `FK(q) -> T05 -> IK(T05)` với kết quả từ MATLAB.
- [ ] `test_trajectory.c`: Kiểm tra điều kiện biên vị trí/vận tốc/gia tốc đa thức bậc 7 và hội tụ thời gian tối ưu $T_{\text{opt}}$.

## 3. Kiểm thử Tích hợp trên Mạch thực tế
- [ ] **Soft-Start (`SAF-005`)**: Đặt tay robot ở tư thế bất kỳ, cấp nguồn → cánh tay đứng yên tại chỗ, không giật.
- [ ] **Dừng khẩn cấp & Khôi phục**: Bấm E-Stop khi đang chạy → dừng ngay và vào `SYSTEM_FAULT`; nhả E-Stop chưa tự chạy lại cho tới khi bấm nút `RESET` (`PB10`).
- [ ] **Độ lặp lại vị trí (`NFR-005`)**: Chạy lặp lại 20 chu kỳ giữa 2 điểm trong không gian, ghi nhận sai số vị trí đầu kẹp (mm) và góc ADC (độ).
- [ ] **Nhận diện giọng nói (`VoiceAI`)**: Thử nghiệm tỷ lệ nhận diện đúng các khẩu lệnh trong điều kiện phòng yên tĩnh và có tiếng ồn nền.
