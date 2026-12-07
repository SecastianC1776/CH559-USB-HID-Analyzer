import sys

# If theres any text, decode:
HID_SCANCODES = {
    0x04: 'a', 0x05: 'b', 0x06: 'c', 0x07: 'd', 0x08: 'e', 0x09: 'f', 0x0A: 'g',
    0x0B: 'h', 0x0C: 'i', 0x0D: 'j', 0x0E: 'k', 0x0F: 'l', 0x10: 'm', 0x11: 'n',
    0x12: 'o', 0x13: 'p', 0x14: 'q', 0x15: 'r', 0x16: 's', 0x17: 't', 0x18: 'u',
    0x19: 'v', 0x1A: 'w', 0x1B: 'x', 0x1C: 'y', 0x1D: 'z',
    0x1E: '1', 0x1F: '2', 0x20: '3', 0x21: '4', 0x22: '5', 0x23: '6', 0x24: '7',
    0x25: '8', 0x26: '9', 0x27: '0', 0x28: '\n', 0x2A: '[BACKSPACE]',
    0x2B: '\t', 0x2C: ' ', 0x2D: '-', 0x2E: '=', 0x2F: '[', 0x30: ']',
    0x31: '\\', 0x33: ';', 0x34: "'", 0x35: '`', 0x36: ',', 0x37: '.', 0x38: '/'
}

SHIFT_MAP = {
    '1': '!', '2': '@', '3': '#', '4': '$', '5': '%', '6': '^', '7': '&', '8': '*',
    '9': '(', '0': ')', '-': '_', '=': '+', '[': '{', ']': '}', '\\': '|',
    ';': ':', "'": '"', '`': '~', ',': '<', '.': '>', '/': '?'
}
#export text if found:
def decode_raw_log(file_path):
    print(f"--- Parsing Raw HID Binary Log: {file_path} ---\n")
    
    try:
        with open(file_path, "rb") as f:
            while True:
                packet = f.read(8)
                if not packet or len(packet) < 8:
                    break
                    
                modifiers = packet[0]
                scancodes = packet[2:8]
                shift_active = bool((modifiers & 0x02) or (modifiers & 0x20))
                
                for code in scancodes:
                    if code == 0x00:
                        continue
                    if code in HID_SCANCODES:
                        char = HID_SCANCODES[code]
                        if shift_active:
                            if char.isalpha():
                                char = char.upper()
                            elif char in SHIFT_MAP:
                                char = SHIFT_MAP[char]
                        sys.stdout.write(char)
            #if nothing found
    except FileNotFoundError:
        print(f"Error: Could not find '{file_path}'.")
        return

    print("\n\n--- Translation Complete ---")

if __name__ == "__main__":
    target_file = sys.argv[1] if len(sys.argv) > 1 else "log.bin"
    decode_raw_log(target_file)
