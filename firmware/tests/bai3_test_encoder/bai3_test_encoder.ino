// BÀI 3 - Hai encoder: số đếm mỗi vòng, chiều, lỗi mất cạnh.
// Sơ đồ nối dây và từng bước làm: xem README.md, so_do.png trong cùng thư mục.
// In 10 lần mỗi giây. Gửi 'z' để đưa số đếm và số lỗi về 0.
#include <ConLacHW.h>

void setup() {
  motorBegin();
  Serial.begin(SERIAL_BAUD);
  encoderBegin();
  tickBegin(TS_US);
  Serial.println(F("test_encoder | z: ve 0"));
}

void loop() {
  static uint8_t n = 0;
  if (Serial.available() && Serial.read() == 'z') { encoderZero(); Serial.println(F("--- ve 0 ---")); }
  if (!tickReady()) return;
  if (++n < 20) return;             // 20 nhịp x 5 ms = 100 ms
  n = 0;
  EncData a = angleRead(), p = posRead();
  Serial.print(F("goc "));      Serial.print(a.count);
  Serial.print(F(" = "));       Serial.print(a.count * 360.0f / ANGLE_CPR, 2);
  Serial.print(F(" do, loi ")); Serial.print(a.err);
  Serial.print(F(" | vi tri "));Serial.print(p.count);
  Serial.print(F(" = "));       Serial.print(p.count * POS_MM_PER_REV / POS_CPR, 2);
  Serial.print(F(" mm, loi ")); Serial.print(p.err);
  Serial.print(F(" | lo nhip ")); Serial.println(tickMissed());
}
