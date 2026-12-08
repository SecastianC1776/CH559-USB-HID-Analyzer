---
title: "Pocket USB Protocol Analyzer"
github: "https://github.com/SecastianC1776/CH559-USB-HID-Analyzer"
description: "An ultra-compact (17.5mm × 23mm), double-sided embedded hardware bridge built around the WCH CH559L microcontroller. It sits inline between a USB peripheral and a host computer to inspect, filter, and log raw 8-byte USB HID packets in real time with near-zero latency."
created_at: "2026-12-6"
total_time: "10h"
---

# December 8, 2026: Start of Project
<!-- fabricate:entry 5504 -->

(I started this project a few weeks before i found Fabricate, days worth of hours were not documented, so i will be begining my documenting journey from 12/6 on out.)

This project started out as a little board to solve a problem, and then i began to think about the aplications that this could bring to the real world.
At first, all i wanted to do was play games on my xbox with a keyboard, and over the internet(using tailscale), so i started small. I searched google for the best microcontroller for my situation, and at the time, the RPi RP2040 chip seemed to be the best option. But as i  started to see what capabilities a device like this could bring to not just for my console, but all types of USB HID(human interface devices) and aplications, i wanted to bring something more powerful and usefull. I opted for the CH559, as it can take higher voltages, it is more native to usb based applications, and its dual-hardware usb controller. So i took time to make a minimalistic, small footprint, powerful board that takes less than 1.5 inches of space in total! I made this board double sided, to minimize the footprint, and i chose the thought-hole mount usb connectors for strenth against bends, bringing a longer lifetime to the boards. the result: a tiny portable, super-stacked, usb device cabable of connecting almost all usb peripherals, If theres a port and a plug, it will work. And even without the plug(being an external peripheral like keyboard, mouse, usb drive, controller, macro pad, almost anything usb), this tool can bring plenty of offline use. Small storage, keyboard automation, and host port testing, theres little to no limit to what is capable with this cheap yet powerful multitool.

Check the Github [Here](https://github.com/SecastianC1776/CH559-USB-HID-Analyzer)
![](https://fabricate.hackclub-assets.com/27d6dcfa80cd0bb2517054afde7c26d477fcc3178d2861a845e7fd95f11ce674/image-png/image.png)

![](https://fabricate.hackclub-assets.com/2ddd35092e3c20c2e3ec1458d2d5e255d5333a18039b8ac18bdacf093a6c4012/image-png/image.png)


![](https://fabricate.hackclub-assets.com/1d9ee4f66f33406aa0efa367039bb19095c7b6ba32669bc44ead9dde918d6383/image-png/image.png)

**Total time spent: 10h**
