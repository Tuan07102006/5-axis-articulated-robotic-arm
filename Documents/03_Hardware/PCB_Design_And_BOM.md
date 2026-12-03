# Đặc tả Thiết kế Mạch PCB & Danh mục Linh kiện Chuẩn hóa (CAD / BOM)
**Dự án:** 5-Axis Articulated Robotic Arm (STM32F411CEU6 + Feedback ADC + Voice AI + MicroSD)  
**Đối tượng sử dụng:** Thành viên thiết kế Schematic & PCB Layout (Altium Designer / KiCad / EasyEDA)

> [!IMPORTANT]
> **Định hướng thiết kế PCB:** Thiết kế dạng **Bo mạch mẹ (Carrier / Motherboard PCB 2 lớp, đồng `1 oz` hoặc `2 oz`)**. Bo STM32F411 BlackPill được cắm trên đế rào cái `2×20P`; mạch hạ áp công suất lớn `6V/20A` nằm rời bên ngoài nối vào PCB qua Domino công suất lớn; toàn bộ mạch lọc ADC, bảo vệ quá áp, Relay cắt khẩn cấp E-Stop `30A`, tụ bù dòng, cầu chì và các đầu giắc cắm chuẩn hóa nằm gọn trên PCB.

---

## 1. Bảng Linh kiện Chuẩn hóa cho Vẽ PCB (Standardized PCB BOM)

### 1.1. Linh kiện Hàn trực tiếp trên PCB (On-Board Components)

| Designator | Tên linh kiện | Giá trị / Mã chuẩn | Footprint / Package chuẩn CAD | SL | Ghi chú thiết kế Schematic |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **`U1`** | Đế cắm **STM32F411 BlackPill V3.0** | `2 × Female Header 20P` | 2 hàng `1×20P`, pitch **`2.54 mm`**, khoảng cách 2 hàng **`15.24 mm` (`600 mil`)** | 1 bộ | Xem đúng thứ tự chân Trái/Phải ở **Mục 2**; chừa trống 2 đầu bo cho cáp USB-C và ST-Link |
| **`U2`** | Đế gắn **Mini Buck 5.0V / 3A** | Module `MP1584EN` (hoặc `LM2596`) | Module `MP1584EN` (`22 × 17 mm`, 4 pad góc `IN+, IN-, OUT+, OUT-`) | 1 | Cấp nguồn `+5V_LOGIC` nuôi `U1` và cuộn hút Relay `K1` |
| **`J_MOD_SD`** | Đế cắm **Module MicroSD SPI** | Header cái `1×6P` | `HDR_F_1x6_P2.54mm` (`GND, VCC, MISO, MOSI, SCK, CS`) | 1 | Cấp `+5V_LOGIC` vào `VCC` nếu dùng module 6 chân có IC `AMS1117-3.3` + `74LVC125A` |
| **`J_MIC`** | Giắc nối **Micro I2S `INMP441`** | `JST-XH 6P` (hoặc Header `1×6P`) | `JST-XH-6A` (`P2.50mm` hoặc `P2.54mm`) | 1 | Dây ngắn `< 15 cm` đưa mic lên vỏ hộp; nối sẵn `L/R` xuống `AGND` |
| **`J_SRV1..6`** | Cụm 6 giắc cắm **Servo + Feedback** | Rào đực `1×4P` (×6 cụm) | `HDR_M_1x4_P2.54mm` | 6 | Thứ tự: **`[1: FB] [2: PWM] [3: +6V_SRV] [4: PGND]`** |
| **`J_PWR_IN`** | Domino nguồn vào `12V` (từ Pin 3S) | Terminal Block `20A` | `KF301-2P` (`P5.08mm`) hoặc `XT60PW-M` | 1 | Nhận `+12V_BATT` nuôi `U2` (Buck 5V) và ra Buck 6V |
| **`J_6V_IN`** | Domino nhận nguồn `6.0V` từ Buck 300W | Terminal Block `25A–30A` | `DG128-5.08-2P` hoặc `KF7.62-2P` | 1 | Nhận `+6V_BUCK_OUT` và `PGND` từ module `XL4016 300W` |
| **`F1`** | Đế cầu chì nhánh Servo (`15A`) | Blade Fuse Holder (Mini/ATO) | `Fuseholder_Blade_Mini` (cầu chì **`15A`**) | 1 | Mắc nối tiếp ngay sau ngõ vào `+6V_BUCK_OUT` |
| **`F2`** | Cầu chì nhánh Logic (`2A`) | `PPTC` hoặc ống `5×20mm` | `Fuse_1812_SMD` (`PPTC 2A/16V`) | 1 | Bảo vệ ngõ vào `+12V` cấp cho `U2` |
| **`K1`** | **Relay công suất `30A`** cắt nguồn Servo | **`SLA-05VDC-SL-C`** | Footprint chuẩn **`T90 / SLA`** | 1 | Tiếp điểm `NO - COM` đóng/cắt đường `+6V_SRV` |
| **`D1`** | Diode dập xung ngược cuộn Relay | **`1N4007`** hoặc **`SS14`** | `DO-41` hoặc `SMA` | 1 | Mắc ngược song song 2 chân cuộn hút `K1` |
| **`J_ESTOP`** | Giắc nối **Nút nấm E-Stop** vỏ tủ | `KF301-2P × 2` (`P5.08mm`) | `KF301-2P × 2` | 1 | Cặp 1 (`NC`): ngắt `+5V` cuộn `K1`; Cặp 2: nối `PA8` – `DGND` |
| **`J_BTN`** | Giắc nối 2 nút mặt tủ (`RESET` & `PTT`) | `JST-XH 2P × 2` | `JST-XH-2A × 2` | 2 | `PB10` – `DGND` (`RESET`) & `PB4` – `DGND` (`PTT`) |
| **`J_I2C`** | Header dự phòng mở rộng `I2C1` | Header cái `1×4P` | `HDR_F_1x4_P2.54mm` (`3V3, GND, PB8, PB9`) | 1 | Dự phòng OLED / cảm biến dòng `INA219` |
| **`J_UART`** | Header dự phòng Debug `USART1` | Header đực `1×3P` | `HDR_M_1x3_P2.54mm` (`PA9, PA10, DGND`) | 1 | Dự phòng bên cạnh cổng USB Type-C |
| **`C_SRV1..3`** | Tụ hóa bù áp nhánh `6V` Servo | **`1000 µF / 16V`** (`105°C`) | `CP_Radial_D10.0mm_P5.00mm` | 3 | Đặt sát cụm giắc `J_SRV1..6` |
| **`R_TOP1..6`** | Điện trở nối tiếp ADC | **`100 kΩ 1%`** *(hoặc `10 kΩ 1%`)* | `R_0805_2012Metric` | 6 | Từ chân `FB` của `J_SRV1..6` vào `PA0..PA5` |
| **`R_BOT1..6`** | Điện trở chia áp xuống Mass ADC | **`100 kΩ 1%`** *(hoặc `DNP` nếu áp `≤ 3.2V`)* | `R_0805_2012Metric` | 6 | Vẽ đủ footprint cả 6 kênh; kênh `≤ 3.2V` bỏ trống không hàn |
| **`C_ADC1..6`** | Tụ lọc nhiễu & giữ áp mẫu ADC | **`100 nF` (`104`, `50V`, `X7R`)** | `C_0805_2012Metric` | 6 | Đặt sát `< 5 mm` cạnh `PA0..PA5`, nối về `AGND` |
| **`D_ADC1..6`** | Diode kẹp bảo vệ quá áp ADC | **`BAT54S`** | `SOT-23-3` | 6 | Chân 1 → `AGND`, Chân 2 → `3V3`, Chân 3 → `PA0..PA5` |
| **`C_BTN1..3`** | Tụ chống dội phần cứng 3 nút bấm | **`100 nF` (`104`)** | `C_0805_2012Metric` | 3 | Mắc từ `PA8`, `PB10`, `PB4` xuống `DGND` |
| **`R_PU1..3`** | Trở kéo lên ngoài cho nút bấm | **`10 kΩ 1%`** | `R_0805_2012Metric` | 3 | Kéo `PA8`, `PB10`, `PB4` lên `3V3` |
| **`C_DEC1..4`** | Tụ lọc nguồn cục bộ `3V3` & `5V` | `2 × 10 µF` + `2 × 100 nF` | `C_0805_2012Metric` | 4 | Sát nguồn `J_MIC`, `J_MOD_SD` và `U1` |

---

## 2. Sơ đồ Chân Thực tế Đế cắm `U1` (STM32F411 BlackPill `2×20P`)

*Nhìn từ **Mặt Trên (Top View)**, cổng **USB Type-C hướng lên TRÊN**, tâm 2 hàng cách **`15.24 mm` (`600 mil`)**, bước chân **`2.54 mm`**.*

| Pin # | Hàng TRÁI (Left Row) | Net trên Schematic | Hàng PHẢI (Right Row) | Net trên Schematic |
| :---: | :---: | :--- | :---: | :--- |
| **1** | `PB12` | `SD_CS` | `5V` | `+5V_LOGIC` |
| **2** | `PB13` | `SD_SCK` (`SPI2_SCK`) | `GND` | `DGND` |
| **3** | `PB14` | `SD_MISO` (`SPI2_MISO`) | `3V3` | `+3V3` |
| **4** | `PB15` | `SD_MOSI` (`SPI2_MOSI`) | `PB10` | `BTN_RESET` (`EXTI10`) |
| **5** | `PA8` | `ESTOP_SIG` (`EXTI8`) | `PB2` | `NC` *(BOOT1 — Bỏ trống)* |
| **6** | `PA9` | `DBG_TX` (`USART1_TX`) | `PB1` | `PWM_SRV3` (`TIM3_CH4`) |
| **7** | `PA10` | `DBG_RX` (`USART1_RX`) | `PB0` | `PWM_SRV2` (`TIM3_CH3`) |
| **8** | `PA11` | `NC` *(USB-C `DM` trên bo)* | `PA7` | `PWM_SRV1` (`TIM3_CH2`) |
| **9** | `PA12` | `NC` *(USB-C `DP` trên bo)* | `PA6` | `PWM_SRV0` (`TIM3_CH1`) |
| **10** | `PA15` | `MIC_WS` (`I2S3_WS`) | `PA5` | `ADC_SRV5` (`ADC1_IN5`) |
| **11** | `PB3` | `MIC_SCK` (`I2S3_CK`) | `PA4` | `ADC_SRV4` (`ADC1_IN4`) |
| **12** | `PB4` | `BTN_PTT` (`EXTI4`) | `PA3` | `ADC_SRV3` (`ADC1_IN3`) |
| **13** | `PB5` | `MIC_SD` (`I2S3_SD`) | `PA2` | `ADC_SRV2` (`ADC1_IN2`) |
| **14** | `PB6` | `PWM_SRV4` (`TIM4_CH1`) | `PA1` | `ADC_SRV1` (`ADC1_IN1`) |
| **15** | `PB7` | `PWM_SRV5` (`TIM4_CH2`) | `PA0` | `ADC_SRV0` (`ADC1_IN0`) |
| **16** | `PB8` | `I2C1_SCL` | `NRST` | `NC` |
| **17** | `PB9` | `I2C1_SDA` | `PC15` | `NC` *(Thạch anh 32kHz — Cấm nối)* |
| **18** | `5V` | `+5V_LOGIC` | `PC14` | `NC` *(Thạch anh 32kHz — Cấm nối)* |
| **19** | `GND` | `DGND` | `PC13` | `NC` *(LED xanh trên bo)* |
| **20** | `3V3` | `+3V3` | `VBAT` | `NC` |

---

## 3. Quy tắc Đi dây Mạch in (PCB DRC)
1. **Đường công suất `+6V_SRV` & `PGND` (`15A`)**: Phủ đồng mảng lớn (`Polygon Pour`) rộng tối thiểu `8–12 mm`, mở lớp phủ xanh (`Solder Mask`) dọc đường nguồn để có thể đắp thêm thiếc.
2. **Tách Mass Hình sao (`Star Ground`)**: Phủ riêng vùng `PGND` (cụm Servo, Relay `K1`, tụ `1000 µF`) và vùng `DGND/AGND` (BlackPill, lọc ADC, Micro `INMP441`, thẻ SD), nối nhau tại **1 điểm duy nhất (Net-Tie)** ngay đầu vào nguồn.
3. **Cách ly Cụm Thu âm `I2S3`**: Đặt `J_MIC` và `J_MOD_SD` phía bên trái `U1`, cách xa Relay `K1` và các đường nguồn động lực `6V`.
