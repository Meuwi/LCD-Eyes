# LCD-Augen für 3D-gedruckte Figuren · LCD Eyes for 3D-printed figures

<p align="center"><img src="bilder/panda.jpg" width="560" alt="Panda mit LCD-Augen"></p>

Zwei runde GC9A01-Displays werden zu lebendigen Augen: Sie blinzeln, schauen sich um und zeigen 16 Emotionen. Gesteuert wird alles von einem **ESP32-C3 Super Mini**. Die Emotion lässt sich per Handy über ein eigenes WLAN umschalten – ganz ohne neuen Code.

> **Update 12/2026:** Displays jetzt an **5V** statt 3V3 (läuft stabiler). Das **Augen-Studio v3.0** enthält neue Vorlagen für ein oder zwei Displays, Ghost-Face mit einstellbarer Animation und Grinch-Augen.

**[🇬🇧 English version below](#english)**

| | |
|---|---|
| 🎨 **Augen-Studio** – Augen gestalten im Browser | **[Studio öffnen](https://meuwi.github.io/LCD-Eyes/)** |
| 🐼 **Panda-Modell** (MakerWorld) | [Cute Panda mit animierten LCD-Augen](https://makerworld.com/de/models/3590003) |
| 🐴 **Pony-Modell** (MakerWorld) | [Pony mit animierten LCD-Augen](https://makerworld.com/de/models/3560319) |
| 📄 **Bauanleitung** (PDF) | [Deutsch](anleitung/LCD-Augen_Anleitung_DE.pdf) · [English](anleitung/LCD-Eyes_Guide_EN.pdf) |

---

## Inhalt

| Ordner / Datei | Was es ist |
|---|---|
| [`firmware/LCD_Augen_C3/LCD_Augen_C3.ino`](firmware/LCD_Augen_C3/LCD_Augen_C3.ino) | Fertiger Sketch für den ESP32-C3: Panda-Augen, WLAN-Steuerung, Taster |
| [`docs/index.html`](docs/index.html) | Das Augen-Studio v3.0 im Browser |
| [`docs/Augen-Studio_offline.html`](docs/Augen-Studio_offline.html) | Offline-Datei zum Herunterladen und Doppelklicken |
| [`anleitung/`](anleitung/) | Bauanleitung mit Materialliste, Drucken, Verkabelung, Software, Einbau, Fehlerbehebung |
| [`bilder/`](bilder/) | Schaltplan und Bilder |

## Materialliste

- 2× GC9A01 Rund-Display 1,28", 240×240, SPI, mit Spannungsregler U3 auf der Rückseite
- 1× ESP32-C3 Super Mini (USB-C)
- Dünne Litzen (26–30 AWG), Lötkolben, Schrumpfschlauch
- USB-C-**Daten**kabel + 5-V-Netzteil (1 A) oder Powerbank
- 12× Neodym-Magnete Ø 8 × 2 mm (für die Kopfhälften)
- optional: ein Taster für das Umschalten der Emotionen

## Verkabelung

![Schaltplan](bilder/verkabelung.png)

| Display | ESP32-C3 | |
|---|---|---|
| VCC | **5V** | beide Displays |
| GND | GND | beide Displays |
| SCL | GPIO 4 | beide Displays |
| SDA | GPIO 6 | beide Displays |
| DC | GPIO 3 | beide Displays |
| RST | GPIO 1 | beide Displays |
| CS | GPIO 7 | nur linkes Display |
| CS | GPIO 0 | nur rechtes Display |
| *Taster (optional)* | *GPIO 5 ↔ GND* | |

> **VCC an 5V** (nicht 3V3) – die üblichen Displays mit Spannungsregler U3 laufen so stabiler. Nur falls dein Modul keinen Regler hat: 3V3. SCL/SDA heißen nur so – es ist SPI, kein I²C.

## Hochladen

1. [Arduino IDE 2.x](https://www.arduino.cc/en/software) installieren.
2. Boardverwalter: **esp32 by Espressif Systems** installieren.
3. Bibliotheksverwalter: **LovyanGFX** installieren.
4. `firmware/LCD_Augen_C3/LCD_Augen_C3.ino` öffnen.
5. Werkzeuge → Board → **ESP32C3 Dev Module**, **USB CDC On Boot: Enabled**, Port wählen.
6. Hochladen.

Beim Start zeigt das linke Display kurz **Rot**, das rechte **Blau**, jeweils mit einem weißen Dreieck. Das Dreieck muss **oben** stehen – sonst `ROT_L` / `ROT_R` oben im Sketch ändern (0–3 = drehen, 4–7 = drehen + spiegeln). Den Test schaltest du mit `WIRING_TEST 0` ab.

## Emotionen per Handy

Nach dem Start öffnet der ESP32 ein WLAN namens **Panda-Augen**. Handy verbinden – die Steuerseite öffnet sich meist von selbst, sonst **http://192.168.4.1** aufrufen.

<img src="bilder/handy-seite.png" width="280" alt="Steuerseite auf dem Handy">

- **Normal** – nur Blinzeln und Umschauen
- **Auto** – ab und zu eine zufällige Emotion (Standard)
- **Feste Emotion** – Freude, Verliebt, Begeistert, K.O., Schwindelig, Fröhlich, Zwinkern, Traurig, Weinen, Wütend, Erschrocken, Aufgeregt, Müde, Misstrauisch, Neugierig, Verlegen

Die Auswahl bleibt gespeichert, auch nach dem Ausschalten. WLAN-Name, Passwort oder WLAN aus: oben im Sketch (`WIFI_SSID`, `WIFI_PASS`, `USE_WIFI`).

**Taster:** Jeder Druck schaltet weiter (Normal → Auto → Emotion 1 … 16). Funktioniert mit dem **BOOT-Taster** auf dem Board oder einem externen Taster an GPIO 5 ↔ GND.

## Eigene Augen gestalten

![Augen-Studio](bilder/studio.jpg)

Im **[Augen-Studio](https://meuwi.github.io/LCD-Eyes/)** wählst du eine Vorlage (Panda, Katze, Eule, Roboter, Halloween …), passt Iris, Pupille, Lider, Bewegung und Emotionen an und klickst auf **Board & Arduino-Code**. Der erzeugte Code läuft auf ESP32-C3, ESP32 (WROOM) und ESP32-S3.

Eigenes Design **mit** WLAN-Steuerung: Im erzeugten Code den Block `// ================= DESIGN =================` bis vor `// Emotionen` kopieren und im Sketch `LCD_Augen_C3.ino` an derselben Stelle ersetzen.

## Fehlerbehebung (kurz)

| Problem | Lösung |
|---|---|
| Display bleibt schwarz | VCC an 5V? GND, RST und DC prüfen; USB-Kabel mit Datenleitung nutzen |
| Bild instabil / Display startet neu | VCC an 5V statt 3V3; Netzteil mit mind. 1 A |
| Farben negativ | im Sketch `cfg.invert = false` |
| Rot und Blau vertauscht | im Sketch `cfg.rgb_order = true` |
| Bildstreifen | `cfg.freq_write = 20000000` (Standard ist 27 MHz) |
| Augen vertauscht | `PIN_CS_L` und `PIN_CS_R` tauschen |
| WLAN taucht nicht auf / verbindet nicht | Handy näher ran; manche C3-Boards haben eine schwache Antenne |

Ausführlich: [Bauanleitung (PDF)](anleitung/LCD-Augen_Anleitung_DE.pdf)

---

<a id="english"></a>
## English

Two round GC9A01 displays become living eyes: they blink, look around and show 16 emotions, driven by an **ESP32-C3 Super Mini**. Switch the emotion from your phone over the board's own Wi-Fi – no new upload needed.

- **Eye Studio v3.0** (single-display Ghost Face animation, Grinch eyes for two displays): **[open](https://meuwi.github.io/LCD-Eyes/)**
- **Guide (PDF):** [English](anleitung/LCD-Eyes_Guide_EN.pdf) · [Deutsch](anleitung/LCD-Augen_Anleitung_DE.pdf)
- **Models on MakerWorld:** [Panda](https://makerworld.com/de/models/3590003) · [Pony](https://makerworld.com/de/models/3560319)

**Parts:** 2× GC9A01 1.28" round display (240×240, SPI, with voltage regulator U3 on the back), 1× ESP32-C3 Super Mini, thin wire, USB-C data cable, 12× 8 × 2 mm magnets, optional push button.

**Wiring:** VCC → **5V**, GND → GND, SCL → GPIO 4, SDA → GPIO 6, DC → GPIO 3, RST → GPIO 1 (all shared by both displays). CS left eye → GPIO 7, CS right eye → GPIO 0. Optional button: GPIO 5 ↔ GND. Use 5V for VCC – displays with regulator U3 run more stable (only modules without a regulator go to 3V3).

**Upload:** Arduino IDE 2.x → install board package *esp32 by Espressif Systems* and library *LovyanGFX* → open `firmware/LCD_Augen_C3/LCD_Augen_C3.ino` → board **ESP32C3 Dev Module**, **USB CDC On Boot: Enabled** → upload. On boot the left eye flashes red, the right one blue, each with a white triangle that must point up; otherwise change `ROT_L` / `ROT_R`.

**Phone control:** join the Wi-Fi **Panda-Augen**; the page usually opens by itself, otherwise browse to **http://192.168.4.1**. Choose *Normal*, *Auto* (random emotions, default) or a fixed emotion. The choice is saved across power cycles. Each press of the BOOT button (or a button on GPIO 5) steps to the next mode.

**Your own design with phone control:** generate code in the studio, copy the block from `// ================= DESIGN =================` up to `// Emotionen` and replace the same block in `LCD_Augen_C3.ino`.

---

## Lizenz · License

Code und Augen-Studio: [MIT](LICENSE) © MEUWI.
Die 3D-Modelle liegen auf MakerWorld und stehen unter der dort angegebenen Lizenz.
The 3D models are published on MakerWorld under the license shown there.

Made by **MEUWI** · [MakerWorld](https://makerworld.com/de/@meuwi) · [TikTok](https://www.tiktok.com/@meuwi85) · [Instagram](https://www.instagram.com/meuwi85)
