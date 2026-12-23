#pragma once
#include <Arduino.h>

void motorBegin();                 // EN = LOW, Timer1 chạy 20 kHz, chưa có xung ra
void motorEnable(bool on);         // LOW = cả hai nửa cầu hở mạch, động cơ TRÔI
void motorSetDuty(int16_t duty);   // -800..800; 0 = hai khóa dưới đóng, động cơ bị PHANH (khi EN = HIGH)
void motorSetVoltage(float volts); // bão hòa theo V_SUPPLY, KHÔNG bù vùng chết
void motorStop();                  // phanh 150 ms rồi tắt EN
