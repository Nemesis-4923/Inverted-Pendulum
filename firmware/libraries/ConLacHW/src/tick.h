#pragma once
#include <Arduino.h>

void     tickBegin(uint16_t us);   // Timer4 tạo nhịp, bội số của 4 us
void     tickEnd();
bool     tickReady();              // true đúng một lần cho mỗi nhịp
uint16_t tickLatencyUs();          // thời gian đã trôi qua kể từ nhịp gần nhất
uint16_t tickMissed();             // số nhịp bị lỡ
