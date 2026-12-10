# Li-Fi Text Communication System (ATmega32A)

One-way optical wireless link that sends ASCII text from a PC to a 16x2 LCD using a 650 nm laser, On-Off Keying (OOK) and UART at 2400 baud.

<p>
  <img src="media/prototype.png" alt="Assembled prototype" width="320">
  <img src="media/lcd-output.jpeg" alt="Received text on the LCD" width="320">
</p>

## Working system

Built and tested on real hardware.

https://github.com/user-attachments/assets/3280756e-3334-48f6-bc4e-3bc07ee5292e


## Signal path

```
PC (Serial Monitor) -> ESP32 (USB-UART) -> NPN driver -> Laser
    ~~ light ~~>
BPW34 -> LM393N comparator -> ATmega32A (RXD) -> I2C LCD 16x2
```

## Components

| Part | Qty |
|---|---|
| ESP32 DevKit (USB-UART pass-through) | 1 |
| NPN transistor + 1 kΩ base resistor | 1 |
| KY-008 laser module (650 nm) | 1 |
| BPW34 photodiode | 1 |
| LM393N comparator + potentiometer | 1 |
| 10 kΩ resistors | 3 |
| ATmega32A + 8 MHz crystal | 1 |
| 16x2 LCD with PCF8574 I2C backpack | 1 |
| LED + 330 Ω (optional, diagnostics) | 1 |

## Wiring

| From | To |
|---|---|
| ESP32 EN | GND |
| ESP32 TX0 | 1 kΩ → NPN base |
| NPN emitter / collector | GND / laser ground pin (laser supply to +5 V) |
| BPW34 cathode | +5 V |
| BPW34 anode | LM393N pin 3, and 10 kΩ to GND |
| LM393N pin 2 | Potentiometer wiper |
| LM393N pin 1 | PD0/RXD, and 10 kΩ pull-up to +5 V |
| LM393N pin 4 / 8 | GND / +5 V |
| ATmega32A RESET | 10 kΩ to +5 V |
| PC0 (SCL) / PC1 (SDA) | LCD SCL / SDA |
| PB0 | Diagnostic LED via 330 Ω |

## Build and flash

Set the fuses for the external 8 MHz crystal. Example with a USBasp programmer:

```bash
cd firmware
avr-gcc -mmcu=atmega32a -Os -Wall main_final.c -o main_final.elf
avr-objcopy -O ihex -R .eeprom main_final.elf main_final.hex
avrdude -c usbasp -p m32a -U flash:w:main_final.hex:i
```

## Usage

1. Open the Arduino Serial Monitor: 2400 baud, **No line ending**.
2. Aim the laser at the photodiode and adjust the potentiometer until reception is clean.
3. Type text and send. Send `*` to clear the screen.

PB0 LED: steady = LCD found, blinking = LCD not found.

## Report

[Technical report (PDF)](docs/LiFi_Technical_Report.pdf)

## Team

- Motasem Moamen El-Sayed
- Ahmed Mohamed Ahmed
- Mahmoud Abdelfattah Mohamed
- Ahmed Saeed Ahmed

Microprocessor course, Dr. Mohamed Tarrad
