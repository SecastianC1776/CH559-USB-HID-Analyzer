#include <stdint.h>
#include "CH559.h"
#define MOD_LEFT_CTRL   0x01
#define MOD_LEFT_SHIFT  0x02
#define MOD_LEFT_ALT    0x04
#define KEY_A           0x04
#define KEY_M           0x10
#define KEY_ENTER       0x28
#define KEY_ESCAPE      0x29
#define KEY_CAPS_LOCK   0x39
volatile uint8_t usb_buffer[8];
uint8_t macro_report[8] = {0};
void Delay_Ms(uint16_t ms) {
    while (ms--) {
        for (volatile uint16_t i = 0; i < 1000; i++);
    }
}
void Inject_Keystroke(uint8_t modifier, uint8_t scancode) {
    macro_report[0] = modifier;
    macro_report[2] = scancode;
    Send_USB_Device_Packet(macro_report);
    Delay_Ms(10);
    macro_report[0] = 0x00;
    macro_report[2] = 0x00;
    Send_USB_Device_Packet(macro_report);
    Delay_Ms(10);
}
void Run_Hardware_Macro(void) {
    Inject_Keystroke(MOD_LEFT_SHIFT, 0x12);
    Inject_Keystroke(MOD_LEFT_SHIFT, 0x0E); 
    Inject_Keystroke(0x00, KEY_ENTER);
}
uint8_t Process_HID_Report(volatile uint8_t *buf) {
    uint8_t mods = buf[0];
    if ((mods & MOD_LEFT_CTRL) && (mods & MOD_LEFT_ALT)) {
        for (uint8_t i = 2; i < 8; i++) {
            if (buf[i] == KEY_M) {
                Run_Hardware_Macro();
                return 1;
            }
        }
    }
    for (uint8_t i = 2; i < 8; i++) {
        if (buf[i] == KEY_CAPS_LOCK) {
            buf[i] = KEY_ESCAPE;
        }
    }
    return 0;
}
void main(void) {
    CLK_CFG = bCLK_FORCE_OSC | bCLK_OSC_EN;
    USB_Host_Init();
    USB_Device_Init();
    while (1) {
        if (Get_USB_Host_Packet(usb_buffer) == PACKET_READY) {
            if (!Process_HID_Report(usb_buffer)) {
                Send_USB_Device_Packet(usb_buffer);
            }
        }
    }
}
