#include "config.h"
#include "motor.h"

void motorBegin() {
  digitalWrite(PIN_EN, LOW);   pinMode(PIN_EN, OUTPUT);
  digitalWrite(PIN_RPWM, LOW); pinMode(PIN_RPWM, OUTPUT);
  digitalWrite(PIN_LPWM, LOW); pinMode(PIN_LPWM, OUTPUT);
  // Timer1, Fast PWM mode 14 (đỉnh = ICR1), prescaler 1
  TCCR1A = _BV(WGM11);
  TCCR1B = _BV(WGM13) | _BV(WGM12) | _BV(CS10);
  ICR1 = PWM_TOP - 1;
  OCR1A = OCR1B = 0;
}

void motorEnable(bool on) { digitalWrite(PIN_EN, on ? HIGH : LOW); }

// Kênh không dùng được NGẮT khỏi timer (xóa bit COM) và giữ LOW, vì Fast PWM
// với OCR = 0 vẫn phát một xung hẹp mỗi chu kỳ. Tắt kênh cũ trước, bật kênh mới sau.
void motorSetDuty(int16_t d) {
  d = constrain(d, -PWM_TOP, PWM_TOP);
  if (d > 0) {
    TCCR1A &= ~_BV(COM1B1);
    OCR1A = d - 1;
    TCCR1A |= _BV(COM1A1);
  } else if (d < 0) {
    TCCR1A &= ~_BV(COM1A1);
    OCR1B = -d - 1;
    TCCR1A |= _BV(COM1B1);
  } else {
    TCCR1A &= ~(_BV(COM1A1) | _BV(COM1B1));
  }
}

void motorSetVoltage(float v) {
  v = constrain(v, -V_SUPPLY, V_SUPPLY);
  motorSetDuty((int16_t)lroundf(v / V_SUPPLY * PWM_TOP));
}

void motorStop() {
  motorSetDuty(0);
  delay(150);
  motorEnable(false);
}
