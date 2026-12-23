#include "tick.h"
#include <util/atomic.h>

static volatile uint8_t  flag;
static volatile uint16_t missed;

// ISR chỉ đặt cờ. Tính toán chạy trong loop() để ngắt encoder không bị chặn.
ISR(TIMER4_COMPA_vect) {
  if (flag) missed++;              // vòng lặp chưa kịp xử lý nhịp trước
  flag = 1;
}

void tickBegin(uint16_t us) {
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    TCCR4A = 0;
    TCCR4B = _BV(WGM42) | _BV(CS41) | _BV(CS40);   // CTC, prescaler 64 -> 4 us
    OCR4A = us / 4 - 1;
    TCNT4 = 0;
    TIFR4 = _BV(OCF4A);
    TIMSK4 = _BV(OCIE4A);
    flag = 0; missed = 0;
  }
}
void tickEnd() { TIMSK4 = 0; TCCR4B = 0; }

bool tickReady() {
  if (!flag) return false;
  flag = 0;
  return true;
}
uint16_t tickLatencyUs() {
  uint16_t t;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { t = TCNT4; }
  return t * 4;
}
uint16_t tickMissed() {
  uint16_t m;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { m = missed; }
  return m;
}
