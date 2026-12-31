#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "io.h"
#include "pic.h"
#include "terminal.h"

#define MAX_KEY_BUFFER_SIZE 255

void keyboard_processScancode(uint8_t code);

char keyboardBuffer[MAX_KEY_BUFFER_SIZE];
uint8_t bufferPosition = 0;
char ScancodeToChar[256] = {'\0', '\0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', 'B', '0', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 
    'o', 'p', '[', ']', '\n', 'c', 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', '\0', '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', 
    '/', '\0', '\0', ' ', '\0'};

bool ShiftPressed = false;
bool SpecialChar = false;

void keyboard_IRQ_handler()
{
    uint8_t scancode = keyboard_read();
    keyboard_processScancode(scancode);
    PIC_sendEOI(1);
}

void keyboard_processScancode(uint8_t code)
{
    // terminal_writeString("IRQ Handler Called");
    if (code == 0xE0)
    {
        // Special character code (i.e. cursor movement)
        SpecialChar = true;
    }
    else if ((code & 0x80) == 0)
    {
        if (SpecialChar == true)
        {
            // ADD
            SpecialChar = false;
        }
        else if (ScancodeToChar[code] != '\0')
        {
            keyboardBuffer[bufferPosition] = ScancodeToChar[code];
            terminal_putChar(keyboardBuffer[bufferPosition]);
            bufferPosition = (bufferPosition + 1) % MAX_KEY_BUFFER_SIZE;
        }
    }
}
