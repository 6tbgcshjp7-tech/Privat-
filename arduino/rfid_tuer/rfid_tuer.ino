/*
  RFID Tür-/Schloss-Steuerung
  ---------------------------
  Hardware:
    - Arduino Uno/Nano
    - RFID-RC522 Modul
    - Relais-Modul (steuert Schloss/Türöffner) ODER Servo (siehe USE_SERVO unten)
    - optional: LED (Status) + Buzzer (akustische Rückmeldung)

  Funktionsweise:
    - Beim Scannen einer bekannten RFID-Karte/eines Tags wird der Zustand
      umgeschaltet (Toggle): geschlossen -> offen -> geschlossen -> ...
    - Unbekannte Tags werden abgelehnt (rote LED / kurzer Fehlerton).

  Verkabelung RC522 (SPI) am Arduino Uno:
    SDA(SS)  -> Pin 10
    SCK      -> Pin 13
    MOSI     -> Pin 11
    MISO     -> Pin 12
    RST      -> Pin 9
    3.3V     -> 3.3V   (WICHTIG: RC522 läuft mit 3.3V, NICHT 5V!)
    GND      -> GND

  Benötigte Bibliothek (über Arduino IDE Bibliotheksverwalter installieren):
    - "MFRC522" von GithubCommunity
*/

#include <SPI.h>
#include <MFRC522.h>

// ---------- Pin-Konfiguration ----------
#define RST_PIN   9
#define SS_PIN    10

#define RELAY_PIN 7     // steuert Schloss/Türöffner
#define LED_OK    5     // grüne LED: Zugang gewährt
#define LED_FAIL  6     // rote LED: Zugang verweigert
#define BUZZER    8     // optionaler Piezo-Buzzer

// ---------- Servo statt Relais? ----------
// Wenn du statt einem Relais einen Servo verwenden willst (z. B. für einen
// Riegel), USE_SERVO auf true setzen und die Servo-Bibliothek einbinden.
#define USE_SERVO false

#if USE_SERVO
  #include <Servo.h>
  Servo tuerServo;
  const int SERVO_PIN = 7;
  const int WINKEL_OFFEN = 90;
  const int WINKEL_ZU    = 0;
#endif

MFRC522 mfrc522(SS_PIN, RST_PIN);

// ---------- Erlaubte RFID-UIDs ----------
// UIDs deiner Karten/Tags hier eintragen (Großbuchstaben, mit führenden Nullen).
// Die tatsächliche UID bekommst du, indem du eine Karte scannst und die
// Ausgabe im Seriellen Monitor abliest (siehe printUID()).
const int ANZAHL_KARTEN = 2;
byte erlaubteUIDs[ANZAHL_KARTEN][4] = {
  {0xDE, 0xAD, 0xBE, 0xEF},   // Beispiel-Karte 1 -> ersetzen!
  {0x12, 0x34, 0x56, 0x78}    // Beispiel-Karte 2 -> ersetzen!
};

bool tuerOffen = false;       // aktueller Zustand
unsigned long letzterScan = 0;
const unsigned long SCAN_SPERRZEIT = 1500; // ms, verhindert Mehrfach-Trigger

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_OK, OUTPUT);
  pinMode(LED_FAIL, OUTPUT);
  pinMode(BUZZER, OUTPUT);

#if USE_SERVO
  tuerServo.attach(SERVO_PIN);
  tuerServo.write(WINKEL_ZU);
#else
  digitalWrite(RELAY_PIN, LOW); // Relais aus = Tür zu (ggf. Logik invertieren)
#endif

  Serial.println(F("RFID Tuersteuerung bereit. Bitte Karte/Tag scannen..."));
}

void loop() {
  // Kein neues Tag vorhanden -> nichts tun
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Entprellung / Sperrzeit
  if (millis() - letzterScan < SCAN_SPERRZEIT) {
    mfrc522.PICC_HaltA();
    return;
  }
  letzterScan = millis();

  printUID();

  if (istErlaubteKarte()) {
    tuerOffen = !tuerOffen; // Zustand umschalten
    if (tuerOffen) {
      tuerOeffnen();
    } else {
      tuerSchliessen();
    }
    zugangGewaehrtSignal();
  } else {
    Serial.println(F("Zugang verweigert: unbekannte Karte."));
    zugangVerweigertSignal();
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

// ---------- Hilfsfunktionen ----------

bool istErlaubteKarte() {
  if (mfrc522.uid.size != 4) return false;

  for (int i = 0; i < ANZAHL_KARTEN; i++) {
    bool treffer = true;
    for (byte j = 0; j < 4; j++) {
      if (mfrc522.uid.uidByte[j] != erlaubteUIDs[i][j]) {
        treffer = false;
        break;
      }
    }
    if (treffer) return true;
  }
  return false;
}

void printUID() {
  Serial.print(F("Karte erkannt, UID: "));
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();
}

void tuerOeffnen() {
  Serial.println(F("-> Tuer wird geoeffnet."));
#if USE_SERVO
  tuerServo.write(WINKEL_OFFEN);
#else
  digitalWrite(RELAY_PIN, HIGH);
#endif
}

void tuerSchliessen() {
  Serial.println(F("-> Tuer wird geschlossen."));
#if USE_SERVO
  tuerServo.write(WINKEL_ZU);
#else
  digitalWrite(RELAY_PIN, LOW);
#endif
}

void zugangGewaehrtSignal() {
  digitalWrite(LED_OK, HIGH);
  tone(BUZZER, 1500, 150);
  delay(200);
  digitalWrite(LED_OK, LOW);
}

void zugangVerweigertSignal() {
  digitalWrite(LED_FAIL, HIGH);
  tone(BUZZER, 300, 400);
  delay(400);
  digitalWrite(LED_FAIL, LOW);
}
