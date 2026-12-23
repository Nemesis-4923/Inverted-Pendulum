#include "config.h"
#include "encoder.h"
#include <util/atomic.h>

// Hai kênh A, B lệch pha 90 độ. Ghép thành trạng thái s = (B << 1) | A.
// Quay thuận (A sớm pha hơn B): 0 -> 1 -> 3 -> 2 -> 0, mỗi bước là một đếm.
// Tra bảng theo (trạng thái cũ << 2) | trạng thái mới:
//   +1, -1 : một bước thuận, ngược;  0 : không đổi;
//   LOI    : cả A và B cùng đổi, tức là đã lỡ ít nhất một cạnh.
#define LOI 2
static const int8_t QTAB[16] = {
   0,  +1,  -1, LOI,
  -1,   0, LOI,  +1,
  +1, LOI,   0,  -1,
 LOI,  -1,  +1,   0
};

// Bộ đếm trong ISR chỉ 16 bit để ISR ngắn. Phần 32 bit được cộng dồn ở readAtomic().
// Điều kiện: phải đọc trước khi có thêm 32767 đếm (hơn 1 giây ở tốc độ cao nhất).
// Vòng điều khiển đọc mỗi 5 ms nên luôn thỏa.
static volatile uint16_t angleCount, posCount, hallCount;
static volatile uint16_t angleErr, posErr, hallErr;

struct Total { int32_t sum; uint16_t last; };
static Total angleTotal, posTotal, hallTotal;
static uint8_t anglePrev, posPrevA, hallPrev;

// ---- Encoder góc, x4: ngắt ở mọi cạnh của A (INT4) và B (INT5) ----
// Hai ngắt dùng chung một đoạn mã (ISR_ALIASOF). ISR này càng ngắn thì ISR vị trí càng ít phải chờ,
// nên dùng lệnh swap (1 chu kỳ) thay cho phép dịch >> 4 (nhiều chu kỳ trên AVR).
ISR(INT4_vect) {
  uint8_t s = __builtin_avr_swap(PINE) & 3;    // PE4 = A, PE5 = B
  int8_t  d = QTAB[(uint8_t)(anglePrev << 2) | s];
  anglePrev = s;
  if (d == LOI) angleErr++; else angleCount += d;
}
ISR(INT5_vect, ISR_ALIASOF(INT4_vect));

// ---- Encoder vị trí, x2: chỉ ngắt ở cạnh của A (INT3), đọc mức của B ----
// Ngay sau một cạnh của A: A khác B là quay thuận, A bằng B là quay ngược.
// GIỚI HẠN: phải đọc xong trước khi B đổi mức. Vào ISR trễ hơn thì đếm sai chiều
// mà không phát hiện được (posErr không tăng). test_isr_load kiểm tra đúng điều này.
ISR(INT3_vect) {
  uint8_t p = PIND;
  uint8_t a = p & _BV(PD3);
  if (a == posPrevA) posErr++;                 // A không đổi: xung quá hẹp hoặc lỡ cạnh
  posPrevA = a;
  if ((a != 0) != ((p & _BV(PD2)) != 0)) posCount++; else posCount--;
}

// ---- Hall động cơ, x4: INT1 (A = PD1) và INT0 (B = PD0) ----
ISR(INT1_vect) {
  uint8_t p = PIND;
  uint8_t s = ((p >> 1) & 1) | ((p & 1) << 1);
  int8_t  d = QTAB[(uint8_t)(hallPrev << 2) | s];
  hallPrev = s;
  if (d == LOI) hallErr++; else hallCount += d;
}
ISR(INT0_vect, ISR_ALIASOF(INT1_vect));

void encoderBegin() {
  pinMode(PIN_ANGLE_A, INPUT); pinMode(PIN_ANGLE_B, INPUT);   // đã có 2,2k kéo lên ở ngoài
  pinMode(PIN_POS_A, INPUT);   pinMode(PIN_POS_B, INPUT);
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    EICRB = (EICRB & ~(_BV(ISC41) | _BV(ISC51))) | _BV(ISC40) | _BV(ISC50);  // cả hai cạnh
    EICRA = (EICRA & ~_BV(ISC31)) | _BV(ISC30);
    anglePrev = (PINE >> 4) & 3;
    posPrevA  = PIND & _BV(PD3);
    EIFR  = _BV(INTF3) | _BV(INTF4) | _BV(INTF5);              // xóa cờ cũ
    EIMSK |= _BV(INT3) | _BV(INT4) | _BV(INT5);
  }
}

void hallBegin() {
  pinMode(PIN_HALL_A, INPUT_PULLUP); pinMode(PIN_HALL_B, INPUT_PULLUP);
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    EICRA = (EICRA & ~(_BV(ISC01) | _BV(ISC11))) | _BV(ISC00) | _BV(ISC10);
    uint8_t p = PIND;
    hallPrev = ((p >> 1) & 1) | ((p & 1) << 1);
    EIFR  = _BV(INTF0) | _BV(INTF1);
    EIMSK |= _BV(INT0) | _BV(INT1);
  }
}

void encoderZero() {
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    angleCount = posCount = hallCount = 0;
    angleErr = posErr = hallErr = 0;
    angleTotal = posTotal = hallTotal = Total{0, 0};
  }
}

// Mega là vi điều khiển 8 bit, đọc số 16 bit mất hai lệnh. Phải tắt ngắt khi đọc,
// nếu không ISR có thể đổi giá trị giữa chừng và cho số sai.
// Hiệu (mới - cũ) tính trên 16 bit vẫn đúng khi bộ đếm tràn qua 65535.
static EncData readAtomic(volatile uint16_t &c, volatile uint16_t &e, Total &t, int8_t sign) {
  uint16_t now;
  EncData r;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) { now = c; r.err = e; }
  t.sum += (int16_t)(now - t.last);
  t.last = now;
  r.count = sign < 0 ? -t.sum : t.sum;
  return r;
}
EncData angleRead() { return readAtomic(angleCount, angleErr, angleTotal, ANGLE_SIGN); }
EncData posRead()   { return readAtomic(posCount, posErr, posTotal, POS_SIGN); }
EncData hallRead()  { return readAtomic(hallCount, hallErr, hallTotal, +1); }
