// BÀI 2 - Nguồn 12 V và nút dừng khẩn.
// Sơ đồ nối dây và từng bước làm: xem README.md, so_do.png trong cùng thư mục.
// Câu hỏi cần trả lời: nhả nút dừng khẩn thì 12 V cấp cho encoder sụt tới đâu, trong bao lâu?
// Mạch: 12 V của encoder -> [2,2k + 2,2k + 2,2k] -> A0 -> [2,2k] -> GND. Cắm USB TRƯỚC khi bật 12 V.
#include <ConLacHW.h>

void printStat(const SupplyStat &s) {
  Serial.print(F("min ")); Serial.print(s.vmin, 2);
  Serial.print(F(" V | max ")); Serial.print(s.vmax, 2);
  Serial.print(F(" V | tb ")); Serial.print(s.vavg, 2);
  Serial.print(F(" V | duoi 10 V: ")); Serial.print(s.usBelow10);
  Serial.print(F(" us | duoi 6 V: ")); Serial.print(s.usBelow6);
  Serial.println(F(" us"));
}

void setup() {
  motorBegin();                      // giữ driver tắt trong suốt bài thử
  Serial.begin(SERIAL_BAUD);
  Serial.setTimeout(50);
  supplyBegin();
  Serial.println(F("test_supply | m: do 1 giay | c 12.05: hieu chinh theo dong ho | t: theo doi 10 giay, nha nut dung khan"));
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == 'm') printStat(supplyWatch(1000));
  if (c == 'c') {
    float v = Serial.parseFloat();
    if (v > 1) { supplyCalibrate(v); printStat(supplyWatch(200)); }
  }
  if (c == 't') {
    Serial.println(F("Dang theo doi 10 giay..."));
    Serial.flush();
    printStat(supplyWatch(10000));
  }
}
