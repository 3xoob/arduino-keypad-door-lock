# Arduino Keypad Door Lock System

A password-protected door lock built on Arduino. Users enter a 4-digit PIN on a
matrix keypad to unlock a servo-driven latch, with status shown on an I2C LCD,
LED feedback, and a buzzer for tones/alerts. A push-button (wired to an
external interrupt) lets you open the door from the inside without a PIN.

## Features

- 4-digit PIN entry via a 4x3 matrix keypad
- 16x2 I2C LCD for prompts and status messages
- Servo-actuated lock mechanism
- Green/red LEDs indicating unlock/lock state
- Buzzer plays a melody on success and beeps on failure
- Inside push-button (interrupt-driven) to exit without entering a PIN

## Hardware Requirements

- Arduino (Uno/Nano or compatible, ATmega328P-based — code uses direct
  `PORTB`/`PORTD` register access and `INT0`)
- 16x2 LCD with I2C backpack (PCF8574, address `0x27`)
- 4x3 matrix keypad
- Servo motor (lock actuator)
- 2x LEDs (green = unlocked, red = incorrect PIN)
- Piezo buzzer
- Push-button (for the inside exit button)

## Pin Wiring

| Component            | Arduino Pin(s)         |
|-----------------------|------------------------|
| Servo motor           | D13                    |
| Buzzer                | D12                    |
| Push-button (exit)    | D2 (INT0)              |
| Green LED             | D11                    |
| Red LED               | D10                    |
| Keypad rows           | D9, D8, D7, D6         |
| Keypad columns        | D5, D4, D3             |
| LCD (I2C)             | SDA/SCL (A4/A5 on Uno) |

## Required Libraries

Install these via the Arduino Library Manager:

- `EEPROM` (bundled with Arduino IDE)
- `Servo` (bundled with Arduino IDE)
- `Wire` (bundled with Arduino IDE)
- `LiquidCrystal_I2C`
- `Keypad`

## Files

- `KeypadDoorLock.ino` — main sketch: setup, keypad/PIN logic, servo control,
  LCD messages, buzzer melody, and the exit-button interrupt handler
- `pitches.h` — note-frequency constants used to play the unlock melody

## Setup

1. Wire the components according to the pin table above.
2. Open `KeypadDoorLock.ino` in the Arduino IDE (with `pitches.h` in the same folder).
3. Install the required libraries listed above.
4. Set the default PIN in `KeypadDoorLock.ino` (`correctPassword`, currently `"5678"`).
5. Upload the sketch to your Arduino.

## Usage

1. On power-up, the LCD shows a welcome screen, then prompts for a PIN.
2. Enter the 4-digit PIN on the keypad; each digit is masked with `*`.
3. On a correct PIN:
   - The servo unlocks the door, the green LED lights up, and the buzzer
     plays a short melody.
   - The door automatically re-locks after a short delay.
4. On an incorrect PIN:
   - The red LED lights up, the buzzer beeps twice, and the LCD shows an
     error message before resetting for another attempt.
5. Pressing the inside push-button toggles an "exit" flow: the door unlocks,
   the LCD shows a goodbye message, then it re-locks automatically.

## Notes

- The PIN is currently hardcoded in the sketch rather than stored in EEPROM,
  so changing it requires re-uploading the sketch.
- Pin control for the LEDs and buzzer uses direct AVR register manipulation
  (`PORTB`, `DDRB`, `EICRA`, `EIMSK`), so this sketch targets ATmega328P-based
  boards (e.g., Uno, Nano) rather than other Arduino architectures.
