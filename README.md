# Load-Cell-Based-Food-Dispensing-System

A weight-based food dispensing system built around a strain-gauge load cell, an HX711
ADC, and an ATmega328P microcontroller, with a bit-banged register-level interface to
the HX711 and a custom PCB designed in KiCad.

Overview

The system measures the weight of food being dispensed into a container in real time,
using a load cell for sensing and the HX711 for signal conditioning and 24-bit
analog-to-digital conversion. The goal was accurate, noise-resistant weight measurement
despite mechanical disturbances such as vibration.

Hardware


Load cell — Strain-gauge based, selected for a few-kilogram range suitable for
food dispensing quantities. Key selection criteria: load capacity, sensitivity
(~1–2 mV/V), and accuracy. Connected via shielded twisted-pair cabling to minimize EMI
pickup on the low-level differential signal.
HX711 ADC — 24-bit ADC with an internal programmable gain amplifier, purpose-built
for load cell interfacing. Uses a simple two-wire interface (DOUT/SCK).
ATmega328P — Handles HX711 communication and data processing.


Firmware

The HX711 is interfaced directly at the register/pin level rather than through a
library:


PD2 → DOUT (data in from HX711)
PD3 → SCK (clock out to HX711)


Key implementation details:


Bit-banged protocol — Clock pulses are generated manually to shift out 24 bits of
conversion data from the HX711.
Precise timing — Microsecond-level delays ensure clock timing stays within the
HX711's spec; interrupts are disabled during acquisition to prevent timing jitter from
ISR preemption.
Timeout handling — A timeout guards against the HX711 failing to respond, so the
system doesn't hang indefinitely.
Averaging — Multiple raw ADC reads are averaged per measurement to reduce noise
from vibration and environmental disturbance.
Tare — Captures and stores an offset corresponding to an empty container so only
net dispensed weight is reported.
Calibration factor — Converts raw ADC counts to real-world weight units, determined
experimentally against known reference weights.
Error handling — Basic checks reject invalid/out-of-range readings before they
reach the output.


Hardware Design (KiCad)

Schematic and PCB layout were designed in KiCad:


JST XH 5-pin connector for a secure, reliable load cell interface.
Decoupling capacitors (0.1 µF) placed near the power pins of both the ATmega328P
and HX711.
16 MHz crystal with 22 pF load capacitors for the ATmega328P clock, plus a 10 kΩ
pull-up on the reset pin for reliable startup.
Analog signal integrity — HX711 placed close to the load cell connector to
minimize noise pickup; differential input traces (INA+/INA−) routed together as a
matched pair.
Common ground plane to reduce noise and improve overall signal integrity.


Possible Extensions


Motor control integration for fully automated dispensing.
Real-time monitoring / user interface (e.g. display or serial dashboard).
Multi-point calibration for improved accuracy across the full weight range.
