#include "config.h"
#include "supply.h"

static float voltPerLsb = VREF * VTEST_RATIO / 1024.0f;

void supplyBegin() {
  ADMUX  = _BV(REFS0);                                    // tham chiếu AVCC, kênh A0
  ADCSRB = 0;                                             // chạy liên tục
  ADCSRA = _BV(ADEN) | _BV(ADATE) | _BV(ADSC) | _BV(ADPS2);  // 16 MHz / 16 = 1 MHz
}

static uint16_t nextRaw() {
  ADCSRA |= _BV(ADIF);                                    // ghi 1 để xóa cờ
  while (!(ADCSRA & _BV(ADIF))) {}
  return ADC;
}

SupplyStat supplyWatch(uint16_t ms, bool (*abortFn)()) {
  uint16_t lo = 1023, hi = 0;
  uint32_t sum = 0, n = 0, below10 = 0, below6 = 0;
  const uint16_t t10 = 10.0f / voltPerLsb, t6 = 6.0f / voltPerLsb;
  uint32_t t0 = micros(), last = t0, now = t0;
  while (now - t0 < ms * 1000UL) {
    uint16_t r = nextRaw();
    now = micros();
    uint16_t dt = now - last;
    last = now;
    if (r < lo) lo = r;
    if (r > hi) hi = r;
    if (r < t10) below10 += dt;
    if (r < t6)  below6  += dt;
    sum += r; n++;
    if (abortFn && abortFn()) break;
  }
  SupplyStat s = { lo * voltPerLsb, hi * voltPerLsb, (float)sum / n * voltPerLsb, below10, below6 };
  return s;
}

void supplyCalibrate(float v) {
  SupplyStat s = supplyWatch(200);
  if (s.vavg > 1.0f) voltPerLsb *= v / s.vavg;
}
