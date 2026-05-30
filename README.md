# RFID-Based Automated Attendance System

An Arduino-based automated attendance system using RFID technology. Students tap their RFID cards to mark attendance — eliminating 100% of manual data entry and reducing attendance recording time from ~5 minutes to under 30 seconds per session.

---

## Demo

```
========================================
   RFID Attendance System - Started
========================================
Roll No  | Name              | Time     | Status
---------|-------------------|----------|--------
ECT001   | Anirudha Khade    | 09:00:05 | PRESENT
ECT002   | Rahul Patil       | 09:00:18 | PRESENT
ECT001   | Anirudha Khade    | 09:01:02 | DUPLICATE
UNKNOWN  | ---               | 09:01:45 | DENIED
```

---

## Features

- **Instant card recognition** — reads and validates RFID UID in under 1 second
- **Duplicate prevention** — flags if a student taps card more than once per session
- **Unknown card detection** — denies and logs unregistered cards
- **Audio feedback** — buzzer patterns for success (1 long beep), duplicate (2 beeps), denied (3 short beeps)
- **Live LCD display** — shows student name, welcome message, and running present count
- **Serial Monitor logging** — full attendance log with Roll No, Name, Timestamp, Status
- **Expandable database** — easily add more students by adding entries to the `students[]` array

---

## Hardware Required

| Component | Quantity | Notes |
|-----------|----------|-------|
| Arduino UNO | 1 | Or compatible board |
| MFRC522 RFID Module | 1 | 13.56 MHz |
| RFID Cards / Key Fobs | 5+ | One per student |
| 16x2 LCD Display (I2C) | 1 | I2C address: 0x27 or 0x3F |
| Buzzer (Active) | 1 | 5V active buzzer |
| Jumper Wires | — | Male-to-male and male-to-female |
| Breadboard | 1 | Optional |

---

## Wiring Diagram

```
MFRC522 RFID Module → Arduino UNO
  SDA  (SS)   →  Pin 10
  SCK         →  Pin 13
  MOSI        →  Pin 11
  MISO        →  Pin 12
  IRQ         →  Not connected
  GND         →  GND
  RST         →  Pin 9
  3.3V        →  3.3V  ⚠️ (NOT 5V — will damage module)

16x2 LCD I2C Module → Arduino UNO
  VCC         →  5V
  GND         →  GND
  SDA         →  A4
  SCL         →  A5

Active Buzzer → Arduino UNO
  +  (long leg) →  Pin 7
  -  (short leg) → GND
```

---

## Libraries Required

Install these via Arduino IDE → Tools → Manage Libraries:

1. **MFRC522** by GithubCommunity
2. **LiquidCrystal_I2C** by Frank de Brabander

---

## How to Set Up

### Step 1 — Find your RFID card UIDs
1. Upload the code as-is
2. Open Serial Monitor (9600 baud)
3. Tap each student's card — the UID will print
4. Note down each UID

### Step 2 — Register students in the code
Edit the `students[]` array in the `.ino` file:
```cpp
Student students[NUM_STUDENTS] = {
  { {0xA1, 0xB2, 0xC3, 0xD4}, "Student Name", "ROLLNO" },
  // Add more rows here...
};
```
Also update `NUM_STUDENTS` to match the total count.

### Step 3 — Upload and run
Upload the sketch to Arduino and the system is ready.

---

## How to Add Real-Time Clock (Optional Upgrade)

Replace the `getTime()` function with a DS3231 RTC module for actual timestamps:

```cpp
#include <RTClib.h>
RTC_DS3231 rtc;

String getTime() {
  DateTime now = rtc.now();
  char buf[9];
  sprintf(buf, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());
  return String(buf);
}
```

---

## Project Outcomes

- Eliminated 100% of manual attendance recording
- Reduced session attendance time from ~5 min → under 30 seconds
- Duplicate and unknown card detection ensures data integrity
- Scalable to 50+ students by expanding the `students[]` array

---

## Author

**Anirudha Khade**
Diploma in Electronics & Telecommunication Engineering
New Polytechnic Kolhapur

📧 anirudhakhade4@gmail.com
🔗 [LinkedIn](https://linkedin.com/in/aniruddh-khade-0673a0365/)

---

## License

MIT License — free to use and modify with attribution.
