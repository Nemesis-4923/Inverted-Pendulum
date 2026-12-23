#pragma once
#include <Arduino.h>

struct EncData {
  int32_t  count;   // số đếm có dấu
  uint16_t err;     // số lần phát hiện mất cạnh hoặc nhiễu
};

void encoderBegin();        // encoder góc (x4) và vị trí (x2)
void hallBegin();           // Hall động cơ (x4), chỉ dùng khi thử trên bàn
void encoderZero();         // đặt mọi bộ đếm và bộ lỗi về 0
// Gọi các hàm đọc từ loop(), không gọi trong ISR.
EncData angleRead();
EncData posRead();
EncData hallRead();
