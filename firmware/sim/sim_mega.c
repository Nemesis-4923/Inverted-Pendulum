// Chạy file ELF của chương trình thử trên ATmega2560 mô phỏng (simavr), có gắn mô hình phần cứng.
// Biên dịch: gcc -O2 sim_mega.c -o build/sim_mega -lsimavr -lsimavrparts -lelf -lm
// Dùng:      build/sim_mega <elf> <che_do> <giay> [t1 "lenh1" t2 "lenh2" ...]
//   che_do: loop    nối D46->D18, D45->D19 (test_isr_load)
//           enc     encoder giả: quay thuận 1 vòng rồi quay ngược về
//           sag     như motor, thêm một cú sụt nguồn 5,5 V trong 2 ms ở giây thứ 3
//           motor   động cơ DC trên bàn, Hall vào D20, D21, nguồn 12 V vào A0 qua cầu chia 4:1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <simavr/sim_avr.h>
#include <simavr/sim_elf.h>
#include <simavr/avr_ioport.h>
#include <simavr/avr_uart.h>
#include <simavr/avr_adc.h>

static avr_t *avr;
static void uart_out(struct avr_irq_t *i, uint32_t v, void *p) { if (v != '\r') putchar(v); fflush(stdout); }
static avr_irq_t *pin(char port, int b) { return avr_io_getirq(avr, AVR_IOCTL_IOPORT_GETIRQ(port), b); }
static int lvl[256][8];
static void set(char port, int b, int v) { if (lvl[(int)port][b] != v + 1) { lvl[(int)port][b] = v + 1; avr_raise_irq(pin(port, b), v); } }
// Mức thật của RPWM (PB5), LPWM (PB6): theo timer khi bit COM bật, theo PORT khi COM tắt.
static int pwm(int b) {
  uint8_t *d = avr->data; int A = b == 5;
  if (!(d[0x80] & (A ? 0x80 : 0x20))) return (d[0x25] >> b) & 1;
  int ocr = A ? d[0x88] | d[0x89] << 8 : d[0x8A] | d[0x8B] << 8, top = d[0x86] | d[0x87] << 8;
  return ocr >= top ? 1 : pin('B', b)->value & 1;
}
static void quad(char pa, int ba, char pb, int bb, long c) {   // thuận: 00 01 11 10 (B A)
  int k = ((c % 4) + 4) % 4; set(pa, ba, k == 1 || k == 2); set(pb, bb, k == 2 || k == 3);
}

// Động cơ giả định, KHÔNG phải số đo thật; dùng để xem chương trình có tìm lại đúng các số này không
static const double R = 9.23, KE = 0.080, KT = 0.032, TAU = 0.040, VDZ = 1.2, CPR = 193.6;
static const double RS = 0.3;   // nội trở nguồn giả định, ohm
// simavr 1.6 đọc PINx của chân NGÕ RA từ thanh ghi PORT, bỏ qua timer. Chip thật đọc mức điện áp
// trên chân. Hàm này chép mức do timer tạo ra vào PORTE để PINE đọc đúng như chip thật.
static void porte_sync(struct avr_irq_t *i, uint32_t v, void *p) {
  uint8_t m = 1 << (long)p;
  if (avr->data[0x2D] & m) avr->data[0x2E] = (avr->data[0x2E] & ~m) | ((v & 1) ? m : 0);
}
static double w, q, vbus = 12;
static void motor_step(double dt) {
  int en = (avr->data[0x102] >> 5) & 1, r = pwm(5), l = pwm(6);
  double J = TAU * KT * KE / R, i = 0;
  if (en) i = ((r - l) * vbus - KE * w) / R;                 // bỏ qua điện cảm
  static double iav; iav += ((r != l) * (r - l) * i - iav) * dt / 1e-3;
  vbus = 12 - RS * iav;
  double T = KT * i, Tf = KT * VDZ / R;
  static double Tav; Tav += (T - Tav) * dt / 2e-4;           // lọc gợn PWM để xét ma sát tĩnh
  if (w == 0 && fabs(Tav) <= Tf) return;
  double s = w != 0 ? (w > 0 ? 1 : -1) : (Tav > 0 ? 1 : -1);
  double wn = w + dt / J * (T - s * Tf);
  if (w * wn < 0) wn = 0;
  w = wn; q += w * dt;
}

int main(int c, char **v) {
  elf_firmware_t f = {{0}};
  if (c < 4 || elf_read_firmware(v[1], &f)) return 1;
  avr = avr_make_mcu_by_name("atmega2560"); avr_init(avr);
  avr->log = LOG_ERROR; f.frequency = 16000000; avr_load_firmware(avr, &f); avr->frequency = 16000000;
  avr->vcc = avr->avcc = avr->aref = 5000;
  uint32_t fl = 0; avr_ioctl(avr, AVR_IOCTL_UART_GET_FLAGS('0'), &fl); fl &= ~AVR_UART_FLAG_STDIO; avr_ioctl(avr, AVR_IOCTL_UART_SET_FLAGS('0'), &fl);
  fl = 0; avr_ioctl(avr, AVR_IOCTL_UART_GET_FLAGS('2'), &fl); fl &= ~AVR_UART_FLAG_STDIO; avr_ioctl(avr, AVR_IOCTL_UART_SET_FLAGS('2'), &fl);
  avr_irq_register_notify(avr_io_getirq(avr, AVR_IOCTL_UART_GETIRQ('0'), UART_IRQ_OUTPUT), uart_out, 0);
  avr_irq_t *in = avr_io_getirq(avr, AVR_IOCTL_UART_GETIRQ('0'), UART_IRQ_INPUT);
  int mode = v[2][0];
  if (mode == 'l') {
    avr_irq_register_notify(pin('E', 4), porte_sync, (void *)4); avr_irq_register_notify(pin('E', 5), porte_sync, (void *)5);
    avr_connect_irq(pin('L', 3), pin('D', 3)); avr_connect_irq(pin('L', 4), pin('D', 2)); }
  double T = atof(v[3]); int a = 4; const char *cmd = 0; uint64_t nextc = 0, nexts = 0; double last = 0;
  while (1) {
    double t = avr->cycle / 16e6; if (t > T) break;
    if (!cmd && a + 1 < c && t >= atof(v[a])) { cmd = v[a + 1]; a += 2; }
    if (cmd && avr->cycle >= nextc) { if (*cmd) avr_raise_irq(in, *cmd++); else { avr_raise_irq(in, '\n'); cmd = 0; } nextc = avr->cycle + 1600; }
    if (mode != 'l' && avr->cycle >= nexts) {
      nexts = avr->cycle + 16;                              // 1 us
      if (mode == 'e') {
        double u = t < .2 ? 0 : t < 1.2 ? t - .2 : t < 2.2 ? 1 : t < 3.2 ? 3.2 - t : 0;
        quad('E', 4, 'E', 5, lround(8000 * u)); quad('D', 3, 'D', 2, lround(2400 * u));
      } else {
        motor_step(t - last); quad('D', 1, 'D', 0, (long)floor(q / (2 * M_PI) * CPR));
        if (mode == 's' && t > 3 && t < 3.002) vbus = 5.5;     // sụt giả: 5,5 V trong 2 ms
        avr_raise_irq(avr_io_getirq(avr, AVR_IOCTL_ADC_GETIRQ, 0), (uint32_t)(vbus * 250));
      }
      last = t;
    }
    int s = avr_run(avr); if (s == cpu_Done || s == cpu_Crashed) { puts("CPU dung"); break; }
  }
  return 0;
}
