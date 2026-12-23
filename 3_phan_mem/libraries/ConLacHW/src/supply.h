#pragma once
#include <Arduino.h>
// Đo điện áp 12 V qua cầu chia ở A0. CHỈ dùng khi thử trên bàn, không có trong mạch cuối.

struct SupplyStat { float vmin, vmax, vavg; uint32_t usBelow10, usBelow6; };

void  supplyBegin();                          // ADC chạy liên tục, khoảng 13 us mỗi mẫu
void  supplyCalibrate(float vMultimeter);     // chỉnh hệ số theo đồng hồ
SupplyStat supplyWatch(uint16_t ms, bool (*abortFn)() = 0);   // theo dõi trong ms mili giây
