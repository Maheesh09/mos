#include <stdint.h>
#include "arch/x86_64/io.h"
#include "drivers/serial.h"

#define COM1 0x3F8

void serial_init(void) {
    outb(COM1 + 1, 0x00);  // turn off the chip's interrupts
    outb(COM1 + 3, 0x80);  // DLAB on: +0 and +1 now set the speed
    outb(COM1 + 0, 0x03);  // divisor low byte = 3, so 38400 baud
    outb(COM1 + 1, 0x00);  // divisor high byte = 0
    outb(COM1 + 3, 0x03);  // 8 bits, no parity, 1 stop bit, DLAB off
    outb(COM1 + 2, 0xC7);  // turn on and clear the FIFOs
    outb(COM1 + 4, 0x0B);  // turn on the output lines
}

static int tx_ready(void) {
    return inb(COM1 + 5) & 0x20;  // bit 5: send buffer has room
}

void serial_putc(char c) {
    while (!tx_ready())
        ;  // wait until the chip can take a byte
    outb(COM1, (uint8_t)c);
}

void serial_puts(const char *s) {
    while (*s) {
        if (*s == '\n')
            serial_putc('\r');  // terminals need \r\n to start a new line
        serial_putc(*s++);
    }
}
