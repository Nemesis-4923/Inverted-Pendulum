// BÀI 1 - Mega có đếm kịp hai encoder không?
// Sơ đồ nối dây và từng bước làm: xem README.md, so_do.png trong cùng thư mục.
//
// *** THÁO CẢ HAI ENCODER, DRIVER VÀ SHIELD. Chỉ dùng Mega trần và 2 dây cắm: D46 -> D18, D45 -> D19. ***
//
// Mega tự phát hai tín hiệu encoder giả bằng phần cứng timer, không tốn CPU:
//   Timer3 -> D2, D3   (chính là chân encoder góc; ngắt ngoài vẫn hoạt động khi chân là ngõ ra)
//   Timer5 -> D46, D45 (nối sang chân encoder vị trí)
// Vì tự phát nên biết chính xác phải đếm được bao nhiêu. Cùng lúc đó chạy một tải giả giống
// vòng điều khiển 5 ms: đọc encoder, lọc vận tốc, tính LQR, đặt PWM, gửi 37 byte (qua Serial2).
#include <ConLacHW.h>

// Mức 1,00 = trường hợp xấu nhất của hệ [T]: thanh đổ 12 rad/s và xe chạy 0,91 m/s
const float ANGLE_EDGES = 15300, POS_EDGES = 27300;
const float LEVELS[] = { 0.5, 1.0, 1.25, 1.5, 1.75, 2.0, 2.25, 2.5 };
const uint16_t N_TICK = 200;        // mỗi mức chạy 200 nhịp = 1 giây

struct Run { uint32_t idle; uint16_t latMin, latMax; };

float expAngle, expPos;             // số cạnh mỗi giây thực tế sau khi làm tròn thanh ghi

// phase = 90 là encoder lý tưởng, 45 là lệch pha xấu nhất Omron cho phép (90 +/- 45 độ)
void genStart(float k, uint8_t phase) {
  pinMode(46, OUTPUT); pinMode(45, OUTPUT);
  // CTC, đảo chân khi so sánh: kênh thứ hai so ở vị trí phase/180 của chu kỳ
  uint16_t t3 = 2 * (F_CPU / (ANGLE_EDGES * k)) - 1;   // x4: 4 cạnh mỗi 2 lần đếm đầy
  uint16_t t5 = (F_CPU / (POS_EDGES * k)) - 1;         // x2: 1 cạnh mỗi lần đếm đầy
  expAngle = 2.0f * F_CPU / (t3 + 1.0f);
  expPos   = 1.0f * F_CPU / (t5 + 1.0f);
  TCCR3B = 0; TCCR5B = 0; TCNT3 = 0; TCNT5 = 0;
  OCR3A = t3; OCR3B = t3; OCR3C = (uint32_t)t3 * phase / 180;
  OCR5A = t5; OCR5B = (uint32_t)t5 * phase / 180;
  TCCR3A = _BV(COM3B0) | _BV(COM3C0);
  TCCR5A = _BV(COM5A0) | _BV(COM5B0);
}
inline void genRun()  { TCCR3B = _BV(WGM32) | _BV(CS30); TCCR5B = _BV(WGM52) | _BV(CS50); }
inline void genStop() { TCCR3B = 0; TCCR5B = 0; }

// Gửi 37 byte bằng cách HỎI VÒNG trong loop(), không dùng Serial2.write().
// Lý do: Serial của Arduino gửi bằng ngắt, mỗi byte một ngắt dài, làm ISR vị trí vào trễ và
// đếm sai chiều khi encoder lệch pha xấu nhất. Firmware điều khiển cũng phải gửi theo cách này.
uint8_t pkt[37], txPos = sizeof pkt;
inline void txPump() {
  if (txPos < sizeof pkt && (UCSR2A & _BV(UDRE2))) UDR2 = pkt[txPos++];
}

// Tải giả của một chu kỳ điều khiển
volatile float uOut;
void fakeControl() {
  static float xOld, thOld, dx, dth;
  float x  = posRead().count   * (POS_MM_PER_REV * 1e-3f / POS_CPR);
  float th = angleRead().count * (2 * PI / ANGLE_CPR);
  dx  = 0.5335f * dx  + 0.4665f * (x  - xOld)  * 200.0f;  xOld  = x;
  dth = 0.5335f * dth + 0.4665f * (th - thOld) * 200.0f;  thOld = th;
  uOut = 57.31f * x + 57.63f * dx + 151.75f * th + 22.52f * dth;
  motorSetVoltage(uOut * 1e-3f);    // driver không nối, EN vẫn LOW
  memset(pkt, 0x55, sizeof pkt);
  txPos = 0;                         // bắt đầu gửi gói mới
}

// Chạy N_TICK nhịp, đếm số vòng lặp rảnh. So với lúc không có tải để ra % CPU rảnh.
Run runTicks(bool work) {
  Run r = { 0, 65535, 0 };
  uint16_t n = 0;
  while (n < N_TICK) {
    if (tickReady()) {
      uint16_t l = tickLatencyUs();
      if (l < r.latMin) r.latMin = l;
      if (l > r.latMax) r.latMax = l;
      n++;
      if (work) fakeControl();
    }
    txPump();
    r.idle++;
  }
  return r;
}

void setup() {
  motorBegin();
  Serial.begin(SERIAL_BAUD);
  Serial2.begin(SERIAL_BAUD);
  Serial.println(F("test_isr_load | THAO ENCODER. Noi D46->D18, D45->D19. Gui 'g' de chay."));
}

void loop() {
  if (!Serial.available() || Serial.read() != 'g') return;
  EIMSK = 0;
  tickBegin(TS_US);
  uint32_t idle0 = runTicks(false).idle;       // mốc 100 % rảnh
  Serial.println(F("muc;pha;canh/s;goc_dem;goc_lech;vitri_dem;vitri_lech;loi_goc;loi_vitri;CPU_ranh_%;do_lech_nhip_us;lo_nhip;ket_qua"));
  const uint8_t nLevel = sizeof(LEVELS) / sizeof(LEVELS[0]);
  for (uint8_t i = 0; i < 2 * nLevel; i++) {
    float k = LEVELS[i / 2];
    uint8_t phase = (i & 1) ? 45 : 90;
    genStart(k, phase);
    delay(20);
    encoderBegin();                          // hàm này đặt D2, D3 thành ngõ vào...
    pinMode(2, OUTPUT); pinMode(3, OUTPUT);  // ...nên phải trả lại ngõ ra cho Timer3 phát
    delay(1);
    encoderZero();
    Serial.flush();
    tickBegin(TS_US);
    uint32_t t0 = micros(); genRun();
    Run r = runTicks(true);
    genStop(); uint32_t t1 = micros();
    delay(2);
    uint16_t missed = tickMissed();
    EIMSK = 0;
    EncData a = angleRead(), p = posRead();
    float T = (t1 - t0) * 1e-6f;
    int32_t da = labs(a.count) - lroundf(expAngle * T);
    int32_t dp = labs(p.count) - lroundf(expPos * T);
    float freePct = 100.0f * r.idle / idle0;
    uint16_t jit = r.latMax - r.latMin;
    bool countOk = labs(da) <= 3 && labs(dp) <= 3 && a.err == 0 && p.err == 0;
    bool ok = countOk && freePct > 50 && jit <= 50 && missed == 0;
    Serial.print(k, 2); Serial.print(';'); Serial.print(phase); Serial.print(';');
    Serial.print(expAngle + expPos, 0);      Serial.print(';');
    Serial.print(a.count); Serial.print(';'); Serial.print(da); Serial.print(';');
    Serial.print(p.count); Serial.print(';'); Serial.print(dp); Serial.print(';');
    Serial.print(a.err);   Serial.print(';'); Serial.print(p.err); Serial.print(';');
    Serial.print(freePct, 1); Serial.print(';'); Serial.print(jit); Serial.print(';');
    Serial.print(missed);  Serial.print(';');
    Serial.println(ok ? F("DAT") : (countOk ? F("dem du, thieu CPU") : F("MAT XUNG")));
    if (!countOk && phase == 90) break;      // tăng nữa thì CPU không thoát được khỏi ngắt
  }
  tickEnd();
  Serial.println(F("Xong. Can DAT o muc 1.00 voi ca hai pha 90 va 45."));
}
