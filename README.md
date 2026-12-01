# CH559L Dual-Role USB HID Firewall & Protocol Analyzer

An ultra-compact (**17.5mm × 23mm**), double-sided embedded hardware bridge built around the **WCH CH559L** microcontroller. It sits inline between a USB peripheral and a host computer to inspect, filter, and log raw 8-byte USB HID packets in real time with near-zero latency.

<p align="center">
  <img src="Front.png" alt="Front Image" width="500">
</p>

*Hardware manufacturing and PCBA assembly hopefully sponsored by **PCBWay**.*

---

## 🛠️ Hardware Overview

* **Microcontroller:** WCH CH559L (LQFP-48) with dual hardware USB 2.0 Host/Device controllers
* **Non-Volatile Storage:** Winbond W25Q128JVSIQ (128Mbit / 16MB SPI Flash)
* **Voltage Regulation:** XC6206P332MR (3.3V Low-Dropout Regulator)
* **Clock Source:** External 12MHz SMD Crystal Oscillator (`3225` footprint)
* **Form Factor:** 2-layer double-sided SMD PCB (`17.5mm × 23mm`) with inline USB-A Male and Female ports

---

## 🚀 Applications & Capabilities

Depending on the firmware flashed onto the microcontroller, this hardware supports multiple defensive and productivity modes:

* **BadUSB Hardware Firewall:** Measures keystroke intervals in milliseconds to detect superhuman typing speeds and sever unauthorized payloads before they reach the host OS.
* **USB Interface Blocker:** Inspects USB device descriptors during enumeration to prevent composite devices (like fake mice or flash drives) from registering hidden keyboard interfaces.
* **HID Packet Debugger:** Captures raw 8-byte HID reports over SPI to onboard flash memory for real-time peripheral debugging.
* **Universal Key Remapper:** Translates scancodes and executes hardware-level macros on any standard keyboard without requiring host software.
* **Mass Storage Extraction Mode:** Triggering a hardcoded key combination dynamically re-enumerates the CH559L as a standard USB Mass Storage drive (`log.bin`) for offline inspection.

---

## 📂 Repository Contents

* **`/hardware`** — Production Gerber files, Bill of Materials (BOM), Pick-and-Place (CPL) coordinates, and EasyEDA layout renders.
* **`/firmware`** — Embedded C source code for the CH559L dual-USB pass-through loop and SPI flash driver (compiled via `SDCC`).
* **`/software`** — Offline Python utility (`decoder.py`) to convert raw hexadecimal USB HID scan-code logs into human-readable text.

---

## ⚡ Flashing Firmware (Bootloader Mode)

To program the CH559L over USB without an external hardware programmer:
1. Compile `firmware/main.c` using **SDCC** to generate the `.hex` binary.
2. Briefly bridge **Pin 42 (`VDD33`)** to **Pin 31 (`P5.1 / UDP`)** while plugging the male USB-A connector into your computer to enter WCH Bootloader Mode.
3. Flash the binary using **WCHISPTool** or the open-source **`ch55xtool`** CLI utility.
