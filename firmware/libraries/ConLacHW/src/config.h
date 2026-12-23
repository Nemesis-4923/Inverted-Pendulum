// MỌI thông số nằm ở đây. Không đặt số rải rác trong chương trình.
// Nhãn: [DO] đo thật, [DS] datasheet, [T] tính, [GD] giả định, [DX] đề xuất.
#pragma once
#include <Arduino.h>

// ---- Truyền thông ----
const uint32_t SERIAL_BAUD = 500000;   // [DX]

// ---- Chân (đổi chân phải sửa cả thanh ghi trong encoder.cpp, motor.cpp) ----
// Encoder góc  : A = D2 (PE4, INT4), B = D3 (PE5, INT5)
// Encoder vị trí: A = D18 (PD3, INT3), B = D19 (PD2, INT2)
// Hall động cơ : A = D20 (PD1, INT1), B = D21 (PD0, INT0), chỉ khi thử trên bàn
// PWM          : RPWM = D11 (PB5, OC1A), LPWM = D12 (PB6, OC1B)
// Cho phép     : EN = D8 (PH5)
const uint8_t PIN_ANGLE_A = 2,  PIN_ANGLE_B = 3;
const uint8_t PIN_POS_A   = 18, PIN_POS_B   = 19;
const uint8_t PIN_HALL_A  = 20, PIN_HALL_B  = 21;
const uint8_t PIN_RPWM = 11, PIN_LPWM = 12, PIN_EN = 8;
const uint8_t PIN_VTEST = A0;          // cầu chia đo 12 V, chỉ khi thử trên bàn

// ---- Encoder ----
const int32_t ANGLE_CPR = 8000;        // 2000 P/R, đếm x4 [T]
const int32_t POS_CPR   = 1200;        // 600 P/R, đếm x2 [T]
const float   POS_MM_PER_REV = 40.0f;  // puli GT2 20 răng
const int8_t  ANGLE_SIGN = +1;         // đổi thành -1 nếu ngược quy ước dấu
const int8_t  POS_SIGN   = +1;

// ---- Hall động cơ, đếm x4, tính trên một vòng TRỤC RA ----
const float HALL_CPR_OUT = 0;          // 0 = CHƯA ĐO. Đo bằng lệnh 'h' của test_motor

// ---- Động cơ, driver ----
const float V_SUPPLY = 12.0f;          // sửa theo số đo của nguồn
const int16_t PWM_TOP = 800;           // 16 MHz / 800 = 20 kHz

// ---- Nhịp điều khiển ----
const uint16_t TS_US = 5000;           // 5 ms

// ---- Giới hạn khi thử trên bàn ----
const uint16_t TEST_MAX_MS = 2000;     // mỗi lần chạy động cơ không quá thời gian này

// ---- Cầu chia đo nguồn: 3 x 2,2k ở trên, 1 x 2,2k ở dưới ----
const float VTEST_RATIO = 4.0f;
const float VREF = 5.0f;               // điện áp chân 5V, hiệu chỉnh bằng lệnh 'c'
