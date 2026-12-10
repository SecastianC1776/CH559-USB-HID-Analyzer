---
title: "Pocket USB Protocol Analyzer"
github: "https://github.com/SecastianC1776/CH559-USB-HID-Analyzer"
description: "An ultra-compact (17.5mm × 23mm), double-sided embedded hardware bridge built around the WCH CH559L microcontroller. It sits inline between a USB peripheral and a host computer to inspect, filter, and log raw 8-byte USB HID packets in real time with near-zero latency."
created_at: "2026-12-6"
total_time: "16h"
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

# December 10, 2026: Completed Materials and Project submission requirements.
<!-- fabricate:entry 5785 -->

Over the past 3 days i have been refining what is nessesary for this project to enter its build stage. Ive finalized my BOM to include all costs.
![](https://fabricate.hackclub-assets.com/57e5e25e566eefe65dc950afe0efe8cc39bb199596cd1a74cc96f16c0f373943/image-png/image.png)
While designing this project in the schematic portion of the project a while back, I photographed all of my progress, troubles, etc:
![](https://fabricate.hackclub-assets.com/3256e727919303879655b453c8f2bded61db0476ebcaf6067515b73542ff64e3/image-png/Screenshot%20From%202026-11-09%2012-54-27.png)
![](https://fabricate.hackclub-assets.com/fb74ad53709310dd1b78bb2388e6267a72ac77b078266db766a9b3601891909d/image-png/Screenshot%20From%202026-11-09%2010-17-47.png)
![](https://fabricate.hackclub-assets.com/f0e5d86c3645f15ec1586d8eb658c4e6a3805182f1ad232ad6d759aabe6c2e33/image-png/Screenshot%20From%202026-11-09%2009-30-21.png)
I have prepared myself to take on this task, as instead of buying the completed boards, i decided to buy the things myself(which also happened to be cheaper!) and exercise engineering hands on with tasks like pcb designing, PCB Assembly, and diagnosing real world physical problems in electrical engineering(because be honest, not to many of us will be able to solder build a chip w its components from the ground up.) Hopefully i get approved that way i can showcase more time with timelapses of the assembly!!

**Total time spent: 6h**
