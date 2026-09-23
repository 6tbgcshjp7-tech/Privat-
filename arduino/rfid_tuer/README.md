# RFID Tür-/Schloss-Steuerung

Arduino-Sketch, der bei einem gültigen RFID-Tag ein Relais (oder wahlweise
einen Servo) umschaltet: einmal Scannen öffnet, nochmal Scannen schließt.

## Benötigte Hardware

- Arduino Uno/Nano (o. ä.)
- RFID-RC522 Modul
- Relais-Modul (für Türöffner/Schloss) **oder** Servo (Riegel)
- Optional: LED grün (Zugang OK), LED rot (Zugang verweigert), Piezo-Buzzer

## Verkabelung RC522 (SPI)

| RC522 Pin | Arduino Pin |
|-----------|-------------|
| SDA (SS)  | 10          |
| SCK       | 13          |
| MOSI      | 11          |
| MISO      | 12          |
| RST       | 9           |
| 3.3V      | 3.3V        |
| GND       | GND         |

**Wichtig:** Das RC522-Modul läuft mit 3,3V, nicht mit 5V!

Relais an Pin 7, LEDs an Pin 5 (grün)/6 (rot), Buzzer an Pin 8. Alle Pins
können im Sketch oben angepasst werden.

## Bibliothek installieren

In der Arduino IDE: Werkzeuge → Bibliotheken verwalten → nach `MFRC522`
(von GithubCommunity) suchen und installieren.

## Eigene Karten-UIDs eintragen

1. Sketch hochladen und Seriellen Monitor öffnen (9600 Baud).
2. Karte/Tag an den Leser halten → die UID wird ausgegeben, z. B.
   `Karte erkannt, UID: DE AD BE EF`.
3. Diese UID in das Array `erlaubteUIDs[][]` im Sketch eintragen.
4. Für mehrere Karten `ANZAHL_KARTEN` erhöhen und weitere Zeilen ergänzen.

## Funktionsweise

- Gültige Karte → Zustand wird umgeschaltet: zu → auf → zu → ...
- Ungültige Karte → rote LED + Fehlerton, keine Aktion am Schloss.
- `USE_SERVO` im Sketch auf `true` setzen, um statt eines Relais einen
  Servo anzusteuern (z. B. für einen mechanischen Riegel).
