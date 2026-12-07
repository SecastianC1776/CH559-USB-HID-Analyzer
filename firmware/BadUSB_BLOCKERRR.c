#include <stdint.h>
#include "CH559.h
#define MIN_KEY_INTERVAL_MS   30
#define VIOLATION_THRESHOLD   5
volatile uint8_t usb_buffer[8];
uint8_t last_buffer[8] = {0};
volatile uint32_t system_millis = 0;


uint32_t last_keypress_time = 0;
uint8_t speed_violations = 0;
uint8_t port_locked = 0;

void Timer0_ISR(void) __interrupt(INT_NO_TMR0) {
    TH0 = 0xFC; 
    TL0 = 0x18;
    system_millis++;
}

void Timer0_Init(void) {
    TMOD = (TMOD & 0xF0) | 0x01
    TH0 = 0xFC;
    TL0 = 0x18;
    ET0 = 1; 
    EA = 1;  
    TR0 = 1; /
}


uint8_t Is_New_Keypress(volatile uint8_t *curr, uint8_t *prev) {
    for (uint8_t i = 2; i < 8; i++) {
        if (curr[i] != 0x00 && curr[i] != prev[i]) {
            return 1;
        }
    }
    return 0;
}

void Update_State(volatile uint8_t *curr, uint8_t *prev) {
    for (uint8_t i = 0; i < 8; i++) {
        prev[i] = curr[i];
    }
}

void main(void) {
    CLK_CFG = bCLK_FORCE_OSC | bCLK_OSC_EN;
    Timer0_Init();
    
    USB_Host_Init();
    USB_Device_Init();

    while (1) {
        if (Get_USB_Host_Packet(usb_buffer) == PACKET_READY) {
            
            
            if (portlocked) {
                continue;
            }

            if (Is_New_Keypress(usb_buffer, last_buffer)) {
                uint32_t now = system_millis;
                uint32_t delta = now - last_keypress_time;

                if (delta < MIN_KEY_INTERVAL_MS) {
                    speed_violations++;
                    if (speed_violations >= VIOLATION_THRESHOLD) {
                        port_locked = 1; 
                        continue;
                    }
                } else if (speed_violations > 0) {
                    speed_violations--; 
                }
                last_keypress_time = now;
            }
        }
       
            Send_USB_Device_Packet(usb_buffer);
            Update_State(usb_buffer, last_buffer);
        }
    }
}
