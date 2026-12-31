#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H

#include <stdint.h>

void outb(unsigned short port, unsigned char data);
void io_wait(void);
unsigned char inb(unsigned short port);

extern char keyboardBuffer[];
extern uint8_t keyboard_read();
extern uint8_t keyboard_readStatus();

void keyboard_IRQ_handler(void);
extern char ScancodeToChar[256];

#endif
