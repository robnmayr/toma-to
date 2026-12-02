# TOMA-TO

[🇬🇧 English](README.md) | 🇩🇪 Deutsch

<p align="center">
  <img src="docs/images/photo-device.jpg" alt="Das TOMA-TO-Gerät" width="520">
</p>

**Ein kleiner, ruhiger Fokus-Timer für die Pomodoro-Technik.** TOMA-TO ist ein physisches Gerät, das dir beim konzentrierten Lernen hilft. Es hat keine Apps, keine Benachrichtigungen und keine blinkenden Zahlen. Du bedienst es mit einem einzigen Dreh-Druckknopf, ein Tomaten-Avatar auf dem E-Paper-Display gibt ihm Charakter, und ein eingebauter Lautsprecher bestätigt deine Aktionen mit kurzen Klängen statt mit einem schrillen Summer.

Es ist ein vollständiges Open-Hardware-Projekt: eigene Leiterplatte, 3D-druckbares Gehäuse und die Arduino-Firmware.

<p align="center">
  <img src="docs/images/poster.jpg" alt="TOMA-TO-Poster" width="520">
</p>

## Funktionen

- **Pomodoro-Timer:** Fokuszeit (Standard 25 Minuten) und Anzahl der Intervalle (Standard 4). Die Pause dauert ein Fünftel der Fokuszeit, auf 25 Minuten Fokus folgen also 5 Minuten Pause.
- **Bedienung mit einem Knopf:** Drehe den Encoder, um einen Wert zu ändern, drücke ihn zum Starten und halte ihn gedrückt, um zwischen Fokuszeit und Intervallen zu wechseln.
- **Avatar:** eine Tomaten-Figur auf dem E-Paper-Display, Pixel für Pixel gezeichnet.
- **Interaktiver Sound:** kurze Klänge beim Aufwachen, Bestätigen, Pausieren, Beenden eines Intervalls, bei Erfolg, beim Abbrechen und beim Einschlafen.
- **Sicheres Abbrechen:** Ein langer Druck pausiert den Timer und fragt „Timer abbrechen?“, damit nichts versehentlich verloren geht.
- **Akkubetrieb:** Ein LiPo-Akku mit 1200 mAh und eine Akkuanzeige auf dem Display. Nach 30 Sekunden ohne Bedienung geht das Gerät in den Tiefschlaf. Ein Druck auf den Knopf weckt es wieder auf.
- **Tragbar:** kompakt, leicht und mit optionalem Band und Karabiner.
- **Austauschbare Teile:** Die Komponenten sind so angeordnet, dass sich einzelne Teile leicht austauschen lassen.
- **Gespeicherte Einstellungen:** Timer-Einstellungen und Lautstärke bleiben im Flash-Speicher des Geräts erhalten.

Die Oberflächentexte sind deutsch („Fokus“, „Pause“, „Timer einstellen“).

<p align="center">
  <img src="docs/images/photo-timer.png" alt="Timer einstellen" height="230">
  <img src="docs/images/photo-focus.png" alt="Fokus-Modus" height="230">
  <img src="docs/images/photo-in-hand.png" alt="TOMA-TO in der Hand, schlafend" height="230">
</p>

## Hintergrund

TOMA-TO entstand zwischen April und Juli 2025 im Kurs „Digital/Physical Prototyping“ des Masterstudiengangs Human Factors an der Hochschule Furtwangen. Die Aufgabe der Prototyping Challenge war, einen interaktiven Prototyp zum Thema **„Sonic UX - smarte Alltagshelfer mit interaktivem Sound“** zu entwickeln. Das Poster trägt das Datum 2. Juli 2025.

## Hardware im Überblick

<p align="center">
  <img src="docs/images/photo-inside.jpg" alt="Innenleben von TOMA-TO" width="420">
  <img src="docs/images/render-white.png" alt="3D-Render des Gehäuses" width="420">
</p>

### Bauteile

| Bauteil | Hinweise |
|---|---|
| Seeed Studio XIAO ESP32-C6 | Mikrocontroller |
| 2,7"-E-Paper-Display, 264×176 | Waveshare; Treiberklasse im Code: `GxEPD2_270_GDEY027T91` |
| DFPlayer Mini | spielt die Sounds von der SD-Karte ab |
| microSD-Karte | im Prototyp 4 GB, FAT32 |
| Lautsprecher | ein passender kleiner Lautsprecher, am DFPlayer angeschlossen |
| EC11-Drehgeber, 3,3 V | der Prototyp nutzt ein EC11-Drehgeber-Modul von DFRobot |
| LiPo-Akku, 1200 mAh | passt neben die Displayplatte |
| Eigene Leiterplatte | siehe unten. 100-µF-Kondensator (25 V), 2 × 100 kΩ und 1 × 1 kΩ Widerstand |
| Einschmelzmuttern und Schrauben | es wurden mehrere Größen verwendet, die genaue Liste ist noch nicht dokumentiert |

Eine ausführliche Teileliste mit Links gibt es noch nicht. Alle Komponenten des Prototyps wurden von Hand gelötet. Die Leiterplatte wurde nicht von einem Hersteller bestückt.

### Leiterplatte

Die Platine wurde in der **EasyEDA Standard Edition** entworfen. Version **V2 ist die finale Version** (mit verändertem Formfaktor). V1 liegt zur Ansicht bei.

<p align="center">
  <img src="hardware/pcb/pcb-v2.png" alt="Leiterplatte V2" width="360">
</p>

- Schaltplan: [`hardware/pcb/schematic.pdf`](hardware/pcb/schematic.pdf) ([PNG](hardware/pcb/schematic.png))
- EasyEDA-Quelldateien: [`hardware/pcb/easyeda/`](hardware/pcb/easyeda/)
- Zum Öffnen in EasyEDA Standard wähle *File → Open → EasyEDA...* und dann eine `.json`-Datei. Dort kannst du auch die Gerber-Dateien für die Fertigung erzeugen (Gerber-Dateien liegen noch nicht bei).
- KiCad (ab Version 6) kann EasyEDA-Standard-Dateien über *File → Import → Non-KiCad Project* importieren. Diese Umwandlung wurde für dieses Projekt nicht ausprobiert, prüfe das Ergebnis also, bevor du es verwendest.

### Pin-Belegung

| Funktion | GPIO |
|---|---|
| E-Paper BUSY / RST / DC / CS / CLK / DIN | 23 / 22 / 21 / 20 / 19 / 18 |
| Drehgeber CLK / DT / Taster | 4 / 1 / 2 |
| DFPlayer TX / RX (Seite des ESP32) | 16 / 17 |
| Akkuspannung (über Spannungsteiler) | 0 |

Dieselben Werte stehen in [`config.h`](firmware/toma-to_v3/config/config.h).

### Gehäuse (3D-Druck)

Drucke jedes Teil einmal (der Karabiner ist optional). Zum Zusammenbauen brauchst du Einschmelzmuttern und Schrauben. Im Gehäuse wurden Einschmelzmuttern in mehreren Größen verwendet. Die Farbe ist dir überlassen. Die STL-Dateien wurden mit Shapr3D erstellt.

| Datei | Zweck |
|---|---|
| [`case.stl`](hardware/enclosure/case.stl) | Hauptgehäuse mit Öffnungen für Display, Knopf und Lautsprecher |
| [`knob.stl`](hardware/enclosure/knob.stl) | der große Drehknopf (das orangefarbene Rad) |
| [`display_battery_plate.stl`](hardware/enclosure/display_battery_plate.stl) | hält das Display an seinem Platz und hat einen Schacht, in den der LiPo-Akku geschoben und fixiert wird |
| [`speaker_holder.stl`](hardware/enclosure/speaker_holder.stl) | fixiert den Lautsprecher an seinem Platz |
| [`encoder_shield.stl`](hardware/enclosure/encoder_shield.stl) | deckt die Fläche um den Drehgeber ab, damit es von hinten oder durch eine transparente Rückplatte ordentlicher aussieht (im Prototyp schwarz) |
| [`back_plate_strap.stl`](hardware/enclosure/back_plate_strap.stl) | Rückplatte mit Schlitzen für ein Band, an dem sich ein Karabiner befestigen lässt |
| [`carabiner.stl`](hardware/enclosure/carabiner.stl) | optionaler druckbarer Karabiner, um das Gerät am Band zu tragen |

<p align="center">
  <img src="docs/images/wireframe.png" alt="Drahtmodell des Gehäuses" width="420">
</p>

## Firmware

Die Firmware ist ein Arduino-Sketch für den XIAO ESP32-C6. Der Autor hat sie auf dem fertigen Gerät getestet.

1. Installiere die [Arduino IDE](https://www.arduino.cc/en/software) und füge das Board-Paket **esp32 von Espressif Systems** mit dem Board **XIAO_ESP32C6** hinzu.
2. Installiere diese Bibliotheken über den Bibliotheksverwalter: **GxEPD2** (mit der Adafruit GFX Library), **OneButton** und **DFRobotDFPlayerMini**. Die genauen Bibliotheksversionen des Autors wurden nicht festgehalten, nimm also aktuelle Versionen.
3. Öffne [`firmware/toma-to_v3/toma-to_v3.ino`](firmware/toma-to_v3/toma-to_v3.ino), wähle Board und Port und lade den Sketch hoch.
4. Bereite die SD-Karte vor, wie in [`firmware/sd-card/`](firmware/sd-card/README.md) beschrieben.

Die Quellbilder der Avatar- und Icon-Bitmaps liegen in [`firmware/assets-src/`](firmware/assets-src/).

## Credits und Lizenzen

- **Code, Firmware und Bitmap-Daten** (einschließlich der Avatare, Icons und der Titelschrift, die ich selbst in Aseprite gezeichnet habe): [MIT-Lizenz](LICENSE).
- **Hardware** (Leiterplatte und Gehäuse): [CERN Open Hardware Licence Version 2 - Permissive](hardware/LICENSE).
- **Dokumentationsbilder** (`docs/`): alle Rechte vorbehalten, siehe [LICENSE-ASSETS.md](LICENSE-ASSETS.md).
- **Sounds:** basieren auf Audio-Paketen von [Kenney](https://kenney.nl/assets/category:Audio) (CC0), siehe [`firmware/sd-card`](firmware/sd-card/README.md).
- **Bubble-Schrift:** `Bubble8pt7b.h` stammt aus einer Bibliothek unter MIT-Lizenz. Laut Autor wurde die genaue Quelle nicht dokumentiert.
- **Bibliotheken:** GxEPD2, OneButton und DFRobotDFPlayerMini haben eigene Lizenzen. GxEPD2 steht zum Beispiel unter der GPL-3.0, was wichtig wird, wenn du kompilierte Firmware weitergibst.
- *The Pomodoro Technique®* ist eine eingetragene Marke von Francesco Cirillo. Dieses Projekt steht in keiner Verbindung zu ihm und wird nicht von ihm unterstützt.

Erstellt von Robin Mayer.
