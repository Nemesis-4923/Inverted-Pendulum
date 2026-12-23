// BÀI 4 - Driver và động cơ trên bàn, chưa gắn đai.
// Sơ đồ nối dây và từng bước làm: xem README.md, so_do.png trong cùng thư mục.
// Lệnh (gửi kèm Newline):
//   v 3 1000  đặt +3 V trong 1000 ms (v -3 1000: chiều ngược), rồi phanh và tắt
//   h         in số đếm Hall để quay tay, gửi phím bất kỳ để thoát
//   d         tìm vùng chết, ba lần mỗi chiều
//   r 12      chạy +12 V, đảo sang -12 V, đo nguồn sụt và tăng tới đâu (cần cầu chia ở A0)
// Gửi bất kỳ ký tự nào khi động cơ đang chạy để dừng ngay.
#include <ConLacHW.h>

bool userStop() { return Serial.available() > 0; }

bool runFor(uint16_t ms) {                       // false nếu bị dừng giữa chừng
  uint32_t t0 = millis();
  while (millis() - t0 < ms) if (userStop()) return false;
  return true;
}
void flushInput() { delay(5); while (Serial.available()) Serial.read(); }

void cmdRun(float v, uint16_t ms) {
  ms = min(ms, TEST_MAX_MS);
  encoderZero();
  motorSetVoltage(v); motorEnable(true);
  bool ok = runFor(ms / 2);
  int32_t c1 = hallRead().count; uint32_t t1 = micros();
  ok = ok && runFor(ms - ms / 2);
  int32_t c2 = hallRead().count; uint32_t t2 = micros();
  motorStop();
  if (!ok) { Serial.println(F("da dung")); return; }
  float cps = (c2 - c1) * 1e6f / (t2 - t1);
  Serial.print(F("dem Hall ")); Serial.print(c2);
  Serial.print(F(" | toc do nua sau ")); Serial.print(cps, 0); Serial.print(F(" dem/s"));
  if (HALL_CPR_OUT > 0) { Serial.print(F(" = ")); Serial.print(cps / HALL_CPR_OUT * 60, 0); Serial.print(F(" rpm truc ra")); }
  Serial.print(F(" | loi ")); Serial.println(hallRead().err);
}

// Tăng 0,05 V mỗi 100 ms tới khi trục quay thật (ít nhất 8 đếm trong 100 ms)
float findDeadzone(int8_t dir) {
  for (float v = 0; v < 4.0f; v += 0.05f) {
    motorSetVoltage(dir * v); motorEnable(true);
    int32_t c0 = hallRead().count;
    if (!runFor(100)) break;
    if (labs(hallRead().count - c0) >= 8) { motorStop(); return dir * v; }
  }
  motorStop();
  return NAN;
}
void cmdDeadzone() {
  for (uint8_t i = 0; i < 3; i++) {
    float vp = findDeadzone(+1); delay(500);
    float vn = findDeadzone(-1); delay(500);
    Serial.print(F("lan ")); Serial.print(i + 1);
    Serial.print(F(": +")); Serial.print(vp, 2); Serial.print(F(" V, ")); Serial.print(vn, 2); Serial.println(F(" V"));
    if (userStop()) return;
  }
}

void cmdReverse(float v) {
  v = fabs(v);
  motorSetVoltage(v); motorEnable(true);
  bool ok = runFor(600);
  if (ok) {
    motorSetVoltage(-v);                          // đảo chiều đột ngột: dòng lớn nhất
    SupplyStat a = supplyWatch(200, userStop);
    motorSetVoltage(-v / 2);                      // giảm điện áp đột ngột: động cơ trả năng lượng về
    SupplyStat b = supplyWatch(200, userStop);
    motorStop();
    Serial.print(F("dao chieu: min ")); Serial.print(a.vmin, 2);
    Serial.print(F(" V | tra nang luong: max ")); Serial.print(max(a.vmax, b.vmax), 2); Serial.println(F(" V"));
  } else motorStop();
}

void setup() {
  motorBegin();
  Serial.begin(SERIAL_BAUD);
  Serial.setTimeout(50);
  hallBegin();
  supplyBegin();
  Serial.println(F("test_motor | v <V> <ms> | h | d | r <V> | phim bat ky: dung"));
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  float a = 0, b = 0;
  if (c == 'v' || c == 'r') a = Serial.parseFloat();
  if (c == 'v') b = Serial.parseFloat();
  flushInput();
  if (c == 'v') cmdRun(a, b > 0 ? b : 500);
  if (c == 'd') cmdDeadzone();
  if (c == 'r') cmdReverse(a);
  if (c == 'h') {
    encoderZero();
    while (!userStop()) { Serial.print(F("Hall ")); Serial.println(hallRead().count); delay(200); }
  }
  flushInput();
}
