//OLD KEYBOARDS RECOMENDED:
// this script is used on old keyboards where they might trigger nearby keys or have "floating" keys(meaning they repeat or get stuck in some way, example: PLeasesssss)
#include <stdint.h>
#include "CH559.h"
#define DEBOUNCE_WINDOW_MS  15

volatile uint8_t usb_buffer[8];
uint8_t last_buffer[8] = {0};
volatile uint32_t sys_millis = 0;
uint32_t last_key_time[256] = {0}; 

void Timer0_ISR(void) __interrupt(INT_NO_TMR0) {
    TH0 = 0xFC;
    TL0 = 0x18;
    sys_millis++;
}

void Timer0_Init(void) {
    TMOD = (TMOD & 0xF0) | 0x01;
    TH0 = 0xFC;
    TL0 = 0x18;
    ET0 = 1;
    EA = 1;
    TR0 = 1;
}

void Filter_Chatter(volatile uint8_t *curr, uint8_t *prev) {
    for (uint8_t i = 2; i < 8; i++) {
        uint8_t code = curr[i];
        if (code == 0x00) continue;
        uint8_t was_held = 0
        for (uint8_t j = 2; j < 8; j++) {
            if (prev[j] == code) {
                was_held = 1;
                break;
            }
        }

        if (!was_held) {
            if ((sys_millis - last_key_time[code]) < DEBOUNCE_WINDOW_MS) {
                curr[i] = 0x00;             } else {
                last_key_time[code] = sys_millis;
            }
        }
    }
}

void main(void) {
    CLK_CFG = bCLK_FORCE_OSC | bCLK_OSC_EN;
    Timer0_Init();
    USB_Host_Init();
    USB_Device_Init();
    while (1) {
        if (Get_USB_Host_Packet(usb_buffer) == PACKET_READY) {
            Filter_Chatter(usb_buffer, last_buffer);
            Send_USB_Device_Packet(usb_buffer);
            for (uint8_t i = 0; i < 8; i++) {
                last_buffer[i] = usb_buffer[i];
            }
        }
    }
}
