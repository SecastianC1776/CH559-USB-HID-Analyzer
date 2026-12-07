#include <stdint.h>
#include "CH559.h"

#define HID_SUBCLASS_BOOT       0x01
#define HID_PROTOCOL_KEYBOARD   0x01
#define HID_PROTOCOL_MOUSE      0x02
#define DESC_TYPE_INTERFACE     0x04

volatile uint8_t usb_buffer[8];
uint8_t device_authorized = 0;
uint8_t Verify_Interface_Descriptors(uint8_t *desc_buf, uint16_t total_len, uint8_t allow_keyboard) {
    uint16_t idx = 0;
    uint8_t has_keyboard = 0;
    uint8_t has_storage_or_mouse = 0;
    while (idx < total_len) {
        uint8_t bLength = desc_buf[idx];
        uint8_t bDescriptorTpe = desc_buf[idx + 1];
        if (bLength == 0) break;

        if (bDescriptorType == DESC_TYPE_INTERFACE) {
            uint8_t bInterfaceClass = desc_buf[idx + 5];
            uint8_t bInterfaceSubClass = desc_buf[idx + 6];
            uint8_t bInterfaceProtocol = desc_buf[idx + 7];

            if (bInterfaceClass == USB_CLASS_MASS_STORAGE) {
                has_storage_or_mouse = 1;
            }
            if (bInterfaceClass == USB_CLASS_HID && bInterfaceProtocol == HID_PROTOCOL_MOUSE) {
                has_storage_or_mouse = 1;
            }
            if (bInterfaceClass == USB_CLASS_HID && 
                bInterfaceSubClass == HID_SUBCLASS_BOOT && 
                bInterfaceProtocol == HID_PROTOCOL_KEYBOARD) {
                has_keyboard = 1;
            }
        }
        idx += bLength;
    }
    if (has_storage_or_mouse && has_keyboard) {
        return 0; 
    }
    if (has_keyboard && !allow_keyboard) {
        return 0; 
    }
    return 1; 
}

void main(void) {
    uint8_t config_descriptor[256];
    uint16_t desc_len = 0;
    CLK_CFG = bCLK_FORCE_OSC | bCLK_OSC_EN;
    USB_Host_Init();
    USB_Device_Init();
    while (1) {
        if (USB_Host_New_Device_Attached()) {
            desc_len = USB_Host_Read_Config_Descriptor(config_descriptor, sizeof(config_descriptor));
            device_authorized = Verify_Interface_Descriptors(config_descriptor, desc_len, 1);
        }

        if (Get_USB_Host_Packet(usb_buffer) == PACKET_READY) {
            if (device_authorized) {
                Send_USB_Device_Packet(usb_buffer);
            }
        }
    }
}
