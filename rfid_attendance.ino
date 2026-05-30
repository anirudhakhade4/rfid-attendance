/*
 * ============================================================
 *  RFID-Based Automated Attendance System
 *  Author  : Anirudha Khade
 *  Hardware: Arduino UNO, MFRC522 RFID Module, 16x2 LCD (I2C)
 *  Library : MFRC522 by GithubCommunity, LiquidCrystal_I2C
 * ============================================================
 *
 *  HOW IT WORKS:
 *  - Each student has an RFID card with a unique UID.
 *  - When a card is tapped, the system checks if the UID is
 *    registered in the student database.
 *  - If found, attendance is marked and displayed on LCD.
 *  - If already marked today, a duplicate warning is shown.
 *  - If unknown card, access is denied.
 *  - All records are printed to Serial Monitor (can be logged
 *    to SD card or sent via Bluetooth/WiFi for further use).
 */

#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>

// ── Pin Definitions ──────────────────────────────────────────
#define RST_PIN   9
#define SS_PIN    10
#define BUZZ_PIN  7   // Buzzer for audio feedback

// ── Objects ──────────────────────────────────────────────────
MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Change 0x27 to 0x3F if LCD not detected

// ── Student Database ─────────────────────────────────────────
// Add your students' RFID card UIDs here (hex bytes)
// To find a card's UID: tap the card and read from Serial Monitor
struct Student {
  byte uid[4];
  String name;
  String rollNo;
};

const int NUM_STUDENTS = 5;
Student students[NUM_STUDENTS] = {
  { {0xA1, 0xB2, 0xC3, 0xD4}, "Anirudha Khade",  "ECT001" },
  { {0x11, 0x22, 0x33, 0x44}, "Rahul Patil",     "ECT002" },
  { {0x55, 0x66, 0x77, 0x88}, "Priya Sharma",    "ECT003" },
  { {0xAA, 0xBB, 0xCC, 0xDD}, "Siddesh Jadhav",  "ECT004" },
  { {0x12, 0x34, 0x56, 0x78}, "Neha Kulkarni",   "ECT005" },
};

// ── Attendance State ─────────────────────────────────────────
bool attended[NUM_STUDENTS] = { false };
int totalPresent = 0;
int sessionCount = 0;

// ── Setup ─────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  pinMode(BUZZ_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("  Attendance");
  lcd.setCursor(0, 1);
  lcd.print("  System Ready");
  delay(2000);
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Tap your card...");

  Serial.println("========================================");
  Serial.println("   RFID Attendance System - Started");
  Serial.println("========================================");
  Serial.println("Roll No  | Name              | Time  | Status");
  Serial.println("---------|-------------------|-------|--------");
}

// ── Main Loop ─────────────────────────────────────────────────
void loop() {
  // Wait for a new card
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  sessionCount++;
  String uid = getUID();
  int idx = findStudent(uid);

  if (idx == -1) {
    // Unknown card
    displayMessage("Unknown Card!", "Access Denied");
    buzzPattern(3, 100); // 3 short beeps = denied
    Serial.println("UNKNOWN   | ---               | " + getTime() + " | DENIED");
  }
  else if (attended[idx]) {
    // Already marked
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Already Marked!");
    lcd.setCursor(0, 1);
    lcd.print(students[idx].name.substring(0, 16));
    buzzPattern(2, 150);
    Serial.println(students[idx].rollNo + "     | " + students[idx].name + " | " + getTime() + " | DUPLICATE");
  }
  else {
    // Mark attendance
    attended[idx] = true;
    totalPresent++;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Welcome!");
    lcd.setCursor(0, 1);
    lcd.print(students[idx].name.substring(0, 16));
    buzzPattern(1, 300); // 1 long beep = success
    Serial.println(students[idx].rollNo + "     | " + students[idx].name + " | " + getTime() + " | PRESENT");

    delay(1500);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Present: " + String(totalPresent) + "/" + String(NUM_STUDENTS));
    lcd.setCursor(0, 1);
    lcd.print("Tap your card...");
  }

  delay(1000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Tap your card...");

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

// ── Helper: Get UID as String ─────────────────────────────────
String getUID() {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  return uid;
}

// ── Helper: Find Student by UID ───────────────────────────────
int findStudent(String uid) {
  for (int i = 0; i < NUM_STUDENTS; i++) {
    String storedUID = "";
    for (int j = 0; j < 4; j++) {
      storedUID += String(students[i].uid[j], HEX);
    }
    storedUID.toUpperCase();
    if (uid == storedUID) return i;
  }
  return -1;
}

// ── Helper: Buzzer Pattern ────────────────────────────────────
void buzzPattern(int times, int duration) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZ_PIN, HIGH);
    delay(duration);
    digitalWrite(BUZZ_PIN, LOW);
    delay(100);
  }
}

// ── Helper: Display Message ───────────────────────────────────
void displayMessage(String line1, String line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1.substring(0, 16));
  lcd.setCursor(0, 1);
  lcd.print(line2.substring(0, 16));
  delay(2000);
}

// ── Helper: Simulated Time (replace with RTC module if available) ──
String getTime() {
  unsigned long ms = millis();
  int sec  = (ms / 1000) % 60;
  int mins = (ms / 60000) % 60;
  int hrs  = (ms / 3600000) % 24;
  char buf[9];
  sprintf(buf, "%02d:%02d:%02d", hrs, mins, sec);
  return String(buf);
}
