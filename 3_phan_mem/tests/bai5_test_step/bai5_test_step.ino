// BÀI 5 - Đáp ứng bước: tốc độ xác lập và hằng số thời gian cơ tau_m.
// Sơ đồ nối dây và từng bước làm: xem README.md, so_do.png trong cùng thư mục.
// Lệnh:  s 12   bước 0 -> 12 V từ trạng thái đứng yên, tự tính kết quả
//        p      in lại dữ liệu lần cuối dạng CSV (t_ms;dem) để vẽ đồ thị
//
// Cách tính: với w(t) = w0 (1 - e^(-t/tau)), góc quay là  q(t) = w0 (t - tau) + w0 tau e^(-t/tau).
// Khi t lớn hơn nhiều tau, q(t) thành đường thẳng cắt trục thời gian đúng tại t = tau.
// Vì vậy chỉ cần khớp đường thẳng ở đoạn cuối, không phải lấy sai phân số đếm vốn rất thô.
#include <ConLacHW.h>

const uint16_t N = 600, FIT_FROM = 300;   // 600 mẫu x 1 ms, khớp từ 300 ms
int16_t q[N];

void cmdStep(float v) {
  if (v == 0) return;
  delay(300);
  encoderZero();
  tickBegin(1000);
  while (!tickReady()) {}
  motorSetVoltage(v); motorEnable(true);
  bool stopped = false;
  for (uint16_t i = 0; i < N; i++) {
    while (!tickReady()) {}
    q[i] = hallRead().count;              // mẫu i ở thời điểm (i + 1) ms
    if (Serial.available()) { stopped = true; break; }
  }
  uint16_t missed = tickMissed();
  motorStop(); tickEnd();
  if (stopped) { Serial.println(F("da dung")); return; }

  float n = 0, st = 0, sq = 0, stt = 0, stq = 0;
  for (uint16_t i = FIT_FROM; i < N; i++) {
    float t = (i + 1) - 450.0f;           // dời gốc để giảm sai số làm tròn
    n++; st += t; sq += q[i]; stt += t * t; stq += t * q[i];
  }
  float w  = (n * stq - st * sq) / (n * stt - st * st);     // đếm/ms
  float q0 = (sq - w * st) / n;
  float tau = 450.0f - q0 / w;
  Serial.print(F("V = ")); Serial.print(v, 2);
  Serial.print(F(" | toc do ")); Serial.print(w * 1000, 1); Serial.print(F(" dem/s"));
  if (HALL_CPR_OUT > 0) { Serial.print(F(" = ")); Serial.print(w * 60000 / HALL_CPR_OUT, 1); Serial.print(F(" rpm")); }
  Serial.print(F(" | tau = ")); Serial.print(tau, 1); Serial.print(F(" ms | loi Hall "));
  Serial.print(hallRead().err); Serial.print(F(" | lo nhip ")); Serial.println(missed);
}

void setup() {
  motorBegin();
  Serial.begin(SERIAL_BAUD);
  Serial.setTimeout(50);
  hallBegin();
  Serial.println(F("test_step | s <V> | p: in CSV"));
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  float v = (c == 's') ? Serial.parseFloat() : 0;
  delay(5); while (Serial.available()) Serial.read();
  if (c == 's') cmdStep(v);
  if (c == 'p') for (uint16_t i = 0; i < N; i++) { Serial.print(i + 1); Serial.print(';'); Serial.println(q[i]); }
}
