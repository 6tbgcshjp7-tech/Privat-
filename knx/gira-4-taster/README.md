# 4 Gira Taster – ETS 5 Projektierung

Annahme: 4 Gira Tastsensoren (z. B. Gira Tastsensor 4 / Tastsensor 3) in **Bereich 1, Linie 1**.
Jeder Taster schaltet und dimmt eine Leuchte, die LED zeigt den Status des Aktors.

## Physikalische Adressen

| Gerät    | Physikalische Adresse | Raum (Beispiel) |
|----------|-----------------------|-----------------|
| Taster 1 | 1.1.11                | Wohnzimmer      |
| Taster 2 | 1.1.12                | Küche           |
| Taster 3 | 1.1.13                | Schlafzimmer    |
| Taster 4 | 1.1.14                | Flur            |

(1.1.0 = Linienkoppler, 1.1.1–1.1.10 frei für Spannungsversorgung/Aktoren.)

## Gruppenadressen (3-stufig)

| GA    | Name                    | DPT           | Taster-Objekt                  |
|-------|-------------------------|---------------|--------------------------------|
| 1/0/0 | Zentral Licht AUS       | 1.001 Schalten | an alle Aktorkanäle (Schalten) |
| 1/0/1 | Taster 1 Licht Schalten | 1.001          | T1 Wippe 1 – Schalten          |
| 1/0/2 | Taster 2 Licht Schalten | 1.001          | T2 Wippe 1 – Schalten          |
| 1/0/3 | Taster 3 Licht Schalten | 1.001          | T3 Wippe 1 – Schalten          |
| 1/0/4 | Taster 4 Licht Schalten | 1.001          | T4 Wippe 1 – Schalten          |
| 1/1/1 | Taster 1 Licht Dimmen   | 3.007 Dimmen   | T1 Wippe 1 – Dimmen            |
| 1/1/2 | Taster 2 Licht Dimmen   | 3.007          | T2 Wippe 1 – Dimmen            |
| 1/1/3 | Taster 3 Licht Dimmen   | 3.007          | T3 Wippe 1 – Dimmen            |
| 1/1/4 | Taster 4 Licht Dimmen   | 3.007          | T4 Wippe 1 – Dimmen            |
| 1/2/1 | Taster 1 Licht Status   | 1.001          | T1 Status-LED / Schalten (hören) |
| 1/2/2 | Taster 2 Licht Status   | 1.001          | T2 Status-LED / Schalten (hören) |
| 1/2/3 | Taster 3 Licht Status   | 1.001          | T3 Status-LED / Schalten (hören) |
| 1/2/4 | Taster 4 Licht Status   | 1.001          | T4 Status-LED / Schalten (hören) |

Aktorseite: Schalt-Objekt ← 1/0/x **und** 1/0/0, Dimm-Objekt ← 1/1/x, Rückmelde-Objekt → 1/2/x (sendend).

## Schritt für Schritt in ETS 5

1. **Projekt anlegen**: Projekte → Hinzufügen → Name, Medium TP, Gruppenadressen-Stil *3 Ebenen*.
2. **Gruppenadressen importieren**: Fenster *Gruppenadressen* → Rechtsklick „Gruppenadressen“ → *Importieren…* →
   `Gruppenadressen_ETS5.xml` (oder `Gruppenadressen_ETS5.csv`, Trennzeichen `;`).
3. **Gebäudestruktur**: Gebäude → Räume (Wohnzimmer, Küche, Schlafzimmer, Flur) anlegen.
4. **Geräte einfügen**: Katalog → Hersteller *Gira* → passenden Tastsensor (Artikelnr. auf dem Gerät) per Drag & Drop in die Räume ziehen.
5. **Physikalische Adressen vergeben**: Gerät markieren → Eigenschaften → Adresse `1.1.11` … `1.1.14`.
6. **Parameter**: Wippe 1 → Funktion *Dimmen* (kurz = Schalten UM, lang = Dimmen heller/dunkler);
   Status-LED → *Statusanzeige über Objekt*.
7. **Verknüpfen**: Kommunikationsobjekte per Drag & Drop auf die GAs laut Tabelle ziehen.
   Beim Schalt-Objekt zusätzlich 1/2/x verknüpfen, damit „UM“ den echten Status kennt (sendende GA bleibt 1/0/x).
8. **Programmieren** (Schnittstelle unter *Bus → Verbindungen* wählen):
   - Gerät markieren → *Programmieren → Physikalische Adresse* → Programmiertaste am Taster drücken (rote LED).
   - Danach *Programmieren → Applikationsprogramm*.
   - Für alle 4 Taster wiederholen.
9. **Testen**: *Diagnose → Gruppenmonitor*, Taster betätigen, Telegramme auf 1/0/x prüfen.
