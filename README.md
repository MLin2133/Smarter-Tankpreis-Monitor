# ⛽ Smarter Tankpreis Pro (ESP8266)

Ein autarker, smarter Tankpreis-Monitor für den **ESP8266**, der aktuelle Kraftstoffpreise über die **Tankerkönig-API** abruft, auf einem **1,3" SH1106 OLED-Display** darstellt, per **Drehencoder (KY-040)** bedient wird und ein umfangreiches **Web-Dashboard** inkl. Preisanalyse, Tank-Buchführung und Push-Benachrichtigungen (**ntfy**) bereitstellt.

---

## ✨ Features

* **Live-Preisvergleich (E5, E10, Diesel), Öffnungszeiten & Status-LED:** Anzeige von bis zu 4 selbst gewählten Favoriten-Tankstellen mit Live-Öffnungsstatus, genauen Öffnungs-/Schließzeiten (*„öffnet um … Uhr“* / *„schließt um … Uhr“* / *„24h“*), direkter Google-Maps-Verlinkung sowie optionaler `WS2812B`-Status-LED (*Grün* = unter Alarmpreis, *Gelb–Rot* = je nach Preisspanne, *Blau* = wartet auf Daten, inkl. Regenbogen-Test).
* **7 OLED-Ansichten & Drehgeber-Steuerung:** Direktes Blättern und Ändern von Sorte, Stamm-Tankstelle, Preis-Alarm und Tönen am Gerät über den KY-040 Drehencoder (inkl. automatischem Display-Standby nach 5 Minuten und sicherem Aufwecken ohne Fehlklick).
* **E10- vs. E5-Spar-Check & Stamm-Tankstellen-Vergleich:** Berechnet automatisch in Echtzeit, ob sich E10 gegenüber E5 aktuell preislich lohnt und wie viel du gegenüber deiner Stamm-Tankstelle sparst.
* **24h-Preiskurve & Wochentags-Analyse:** Speichert Preisverläufe im 15-Minuten-Takt (inkl. CSV-Export & CSV-Wiederherstellung), erkennt das günstigste Zeitfenster des Tages (inkl. einmaligem Tages-Tipp per Push) und wertet Durchschnittstiefstpreise nach Wochentagen (`Mo–So`) aus.
* **Tank-Buchführung & Jahresstatistik:** Protokolliert bis zu 60 Tankvorgänge (Liter, Preis, optional Kilometerstand) dauerhaft im EEPROM inklusive Verbrauchsrechner (`L/100km`), Jahresübersicht, Einzel-Löschfunktion und CSV-Export.
* **Push-Alarme via ntfy:** Benachrichtigt automatisch auf das Smartphone (inkl. Signalton und LED-Blitz), sobald ein Wunschpreis unterboten wird oder ein API-Fehler auftritt (inkl. konfigurierbarer Nachtruhe).
* **Zero-Hardcode Setup & JSON-Backup:** Alle Zugangsdaten, Passwörter, Favoriten und Tank-Logs werden bequem über eine Einrichtungsseite im Browser konfiguriert, im EEPROM gespeichert und lassen sich als JSON-Backup sichern/wiederherstellen.
* **Komfortable Verwaltung im Web-Dashboard:** Passwortgeschützte Einstellungen inkl. direkter **Admin-/OTA-Passwortänderung**, **WLAN-Reset**, **Werks-Reset**, **ESP-Neustart** und direktem **Browser-Firmware-Update (`.bin`-Upload)** per Mausklick.
* **OTA-Updates & mDNS:** Erreichbar unter `http://benzin.local` sowie kabellose Firmware-Updates per ArduinoOTA und direkt im Web-Dashboard.

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Hardware
* **ESP8266 Board** (z. B. NodeMCU v2/v3 oder Wemos D1 Mini, 4 MB Flash)
* **1,3" OLED-Display (SH1106, I2C, 128×64 Pixel)**
* **KY-040 Drehencoder** (mit Taster)
* **Piezo-Buzzer** (passiv)
* **WS2812B RGB-LED (1 Pixel, optional)**

### Pin-Belegung (ESP8266 / NodeMCU / Wemos D1 Mini)

| Bauteil | Pin am Bauteil | ESP8266 Pin | GPIO |
| :--- | :--- | :--- | :--- |
| **1,3" OLED (SH1106)** | SCL | `D1` | GPIO 5 |
| **1,3" OLED (SH1106)** | SDA | `D2` | GPIO 4 |
| **KY-040 Encoder** | CLK | `D6` | GPIO 12 |
| **KY-040 Encoder** | DT | `D7` | GPIO 13 |
| **KY-040 Encoder** | SW (Button) | `D3` | GPIO 0 |
| **Piezo-Buzzer** | + (Signal) | `D8` | GPIO 15 |
| **WS2812B LED (optional)** | DIN | `D4` | GPIO 2 |

![Gesamtverkabelung](Anschlussplan.svg)

### Arduino-Bibliotheken
Bitte installiere folgende Bibliotheken über den Arduino Bibliotheksverwalter:
* `U8g2` (by oliver)
* `WiFiManager` (by tzapu)
* `ArduinoJson` (Version 7.x)
* `Adafruit NeoPixel` (by Adafruit)

*(Die Bibliotheken `ESP8266WiFi`, `ESP8266WebServer`, `ESP8266mDNS`, `ESP8266HTTPClient`, `WiFiClientSecure`, `Wire`, `EEPROM`, `time` und `ArduinoOTA` sind bereits im ESP8266-Core enthalten.)*

---

## 🚀 Installation & Ersteinrichtung

Du musst den Quellcode **nicht** bearbeiten oder neu kompilieren. Alle Einstellungen (WLAN, API-Keys, Passwörter, Grenzwerte und `ntfy`-Push-Kanäle) werden nach dem Flashen bequem im Browser eingerichtet.

### Option 1: 1-Klick-Installation im Browser (Empfohlen)
1. Öffne den **[Circuit Boards & Grain Web-Flasher](https://mlin2133.github.io/Smart-Pro-Flasher/)** mit **Google Chrome**, **Microsoft Edge** oder **Brave**.
2. Verbinde deinen **Wemos D1 Mini (ESP8266)** per Daten-USB-Kabel mit dem Computer *(bei der **Smarten Spardose Pro** vorher `RX`/`TX` kurz abziehen)*.
3. Wähle dieses Projekt aus dem Dropdown-Menü, klicke auf **„Firmware jetzt per USB flashen“** und wähle den USB-COM-Port (`CH340` / `CP2102`) aus.

### Option 2: Fertige `.bin`-Datei herunterladen (für manuelles Flashen oder Browser-Update)
Falls du die Firmware lieber manuell einspielen möchtest, kannst du die aktuellste `.bin`-Datei direkt aus dem zentralen Firmware-Ordner herunterladen:
* 📥 **Direkt-Download:** [`DATEINAME.bin` herunterladen]([RAW_URLDATEINAME.bin](https://github.com + /MLin2133/Smart-Pro-Flasher/raw/main/firmware/))

### Ersteinrichtung nach dem Flashen
1. Verbinde dich nach dem Neustart mit dem offenen WLAN-Hotspot **`HOTSPOT-NAME`** und hinterlege im Portal (`http://192.168.4.1`) dein 2,4-GHz-Heimnetz.
2. Öffne anschließend **`http://LOCAL-NAME.local`** im Browser und durchlaufe den **Ersteinrichtungs-Assistenten**.

### 2. Kostenlosen Tankerkönig API-Key besorgen
1. Besuche die offizielle Registrierungsseite von [Tankerkönig](https://tankerkoenig.de "Tankerkönig API-Key beantragen"):  
   👉 **[Tankerkönig API-Key kostenlos beantragen](https://tankerkoenig.de "Tankerkönig Onboarding API-Key")**
2. Fülle das Formular aus (Kategorie z. B. *Anderes Home-Automation-System* oder *private Website*).
3. Nach kurzer Prüfung erhältst du deinen 36-stelligen persönlichen API-Key per E-Mail.

### 3. WLAN & Basis-Setup durchführen
1. Nach dem ersten Start spannt der ESP8266 für 3 Minuten ein eigenes offenes WLAN auf: **`Tankpreis-Setup`** (ohne Passwort).
2. Verbinde dich mit diesem WLAN – es öffnet sich automatisch das Konfigurationsportal für dein Heimnetzwerk (`http://192.168.4.1`).
3. Öffne anschließend im Browser **`http://benzin.local`** (oder die auf dem OLED-Display unter *WLAN-INFO* angezeigte IP-Adresse).
4. Es erscheint automatisch die **Ersteinrichtungs-Maske** (siehe `Ersteinrichtung.pdf`):
   * **Admin- & OTA-Passwort** festlegen (schützt Einstellungen und Over-the-Air-Updates)
   * **Tankerkönig API-Key** eintragen
   * **Kraftstoffsorte** wählen (E5, E10 oder Diesel)
   * **Tankstellen per Ort oder PLZ suchen** (übernimmt automatisch die 4 günstigsten Stationen im 5-km-Umkreis)
   * *(Optional)* **ntfy-Kanalname** und **ntfy-Server** (Standard: `http://ntfy.sh`) für Push-Benachrichtigungen hinterlegen
5. Klicke auf **„Einrichtung abschließen & starten“** – fertig!

---

## 🎛️ Bedienung am Gerät & im Browser

### Am Gerät (OLED & Drehencoder)
* **Standby & Aufwecken:** Nach 5 Minuten Inaktivität schaltet sich das Display automatisch ab. Der erste Dreh oder Klick weckt es auf, ohne versehentlich Einstellungen zu verändern.
* **Navigation:** Durch **Drehen** wechselst du durch die 7 Menü-Ansichten:

| Seite | Titel | Funktion & Taster-Aktion (`Klick`) |
| :--- | :--- | :--- |
| **1** | **E5 / E10 / DIESEL / GUENSTIG! / OFFLINE** | Zeigt den aktuellen Bestpreis (mit hochgestellter Zehntelcent-Ziffer), Bereichsbalken, Station und Preistrend (`+`/`-`/`=`). **Klick:** Preise sofort aktualisieren. |
| **2** | **FAVORITEN** | Übersicht aller 4 gespeicherten Tankstellen mit ihrem aktuellen Preis für die gewählte Sorte (`ZU` = geschlossen). |
| **3** | **STAMM-ST. / ALLE SORTEN** | Zeigt alle 3 Sorten (E5, E10, Diesel) für deine Stamm-Tankstelle. **Klick:** Bearbeitungsmodus aktivieren, per Drehen Station wählen, erneut klicken zum Speichern. |
| **4** | **SORTE** | **Klick & Drehen:** Wechselt dauerhaft zwischen `E5`, `E10` und `Diesel`. |
| **5** | **PREISALARM** | **Klick & Drehen:** Passt die Alarm-Schwelle in 1-Cent-Schritten dauerhaft an. |
| **6** | **TOENE** | **Klick:** Schaltet die akustischen Signale des Piezo-Buzzers dauerhaft `AN` oder `AUS`. |
| **7** | **WLAN-INFO** | Zeigt `http://benzin.local`, die IP-Adresse, den letzten API-Abruf, die WLAN-Signalstärke (`dBm`) und ein Smartphone-Symbol bei aktiver Browser-Verbindung. |

### Im Web-Dashboard (`http://benzin.local`)
* **Bestpreis, Öffnungszeiten & Spar-Checks:** Farbcodierte Preisanzeige (*Grün* = unter Alarm, *Gelb* = Mittelwert, *Rot* = teuerste Station) samt genauen Öffnungs-/Schließzeiten (*„schließt um … Uhr“* / *„öffnet um … Uhr“*), Ersparnis-Rechner für deine Tankgröße, Vergleich zur Stamm-Tankstelle sowie automatischem **E5-vs.-E10-Spar-Check**.
* **Tank-Buchführung:** Schnelles Eintragen von Liter, Preis und optional gefahrenen Kilometern (ohne Passwort) inklusive Jahresstatistik, Durchschnittsverbrauch (`L/100km`), Einzel-Löschfunktion und CSV-Export (`tank_buchfuehrung.csv`).
* **Favoriten-Export:** Über den Button **„Als CSV Datei speichern“** lassen sich alle aktuellen Preise der 4 Favoriten als `tankpreise.csv` herunterladen.
* **24h-Preiskurve & Wochentags-Schnitt:** Grafische Tageskurve im 15-Minuten-Takt mit günstigstem Zeitfenster, CSV-Export/Import (`tankpreise_24h.csv`) sowie 7-Tage-Durchschnitt (`Mo–So`).
* **Einstellungen (passwortgeschützt):** Nach Eingabe deines Passworts lassen sich Sorte, Stamm-Tankstelle, Preis-Alarm, Tankgröße, API-Key, Favoriten per Umkreissuche (`1–25 km`), ntfy- & NTP-Server, Ruhezeiten sowie Ton, Nachtruhe, Push und Status-LED (inkl. Test-Ton, LED-Test, Display aufwecken und Sofort-Abruf) anpassen.

---

## 🔄 Kabellose Firmware-Updates (OTA & Browser)

Künftige Updates lassen sich auf drei Wegen ohne USB-Kabel einspielen:
1. **Direkt im Web-Dashboard (`http://benzin.local`):** In der Arduino IDE über **Sketch → Kompilierte Binärdatei exportieren** eine `.bin`-Datei erzeugen, im entsperrten Einstellungsbereich unten auf den blauen Button **„Firmware-Update“** klicken und die `.ino.bin`-Datei auswählen – Upload und Neustart laufen vollautomatisch im Hintergrund.
2. **Über die Arduino IDE (ArduinoOTA):** Unter **Werkzeuge → Port → Netzwerk-Ports** (`benzin @ lokale IP`) auswählen und direkt flashen (Passwort = dein Admin-/OTA-Passwort).
3. **Über das WiFiManager-Portal (`http://192.168.4.1`):** Falls der Hotspot `Tankpreis-Setup` aktiv ist, lässt sich dort unter **„Update“** ebenfalls eine `.bin`-Datei hochladen.

---

## 📄 Vorschau & Dokumentation

* **`Ersteinrichtung.pdf`** – Ansicht der Setup-Maske beim ersten Start
* **`Tankpreis_Monitor_Start.pdf` und `Tankpreis_Monitor_Einstellungen.pdf`** – Ansicht des Web-Dashboards im laufenden Betrieb

---

## 🔒 Datenschutz, Sicherheit & Systemverwaltung

* Alle Zugangsdaten (WLAN, API-Key, Passwort, ntfy-Kanal) sowie deine Tank-Buchführung und Wochentags-Statistik werden ausschließlich lokal im **EEPROM** deines ESP8266 abgelegt.
* Über den Button **„Einstellungen sichern“** im entsperrten Einstellungsbereich kannst du deine gesamte Konfiguration inklusive Tank-Historie jederzeit als `tankpreis_pro_backup.json` sichern und über **„Einstellungen wiederherstellen“** wieder einspielen.
* Im entsperrten Einstellungsbereich stehen dir zudem folgende Verwaltungsfunktionen zur Verfügung:
  * **Admin / OTA Passwort ändern:** Aktualisiert das Passwort sofort im EEPROM und für kabellose OTA-Updates.
  * **WLAN zurücksetzen:** Löscht die gespeicherten WLAN-Zugangsdaten und startet den Hotspot `Tankpreis-Setup` erneut (ideal für den mobilen Betrieb oder Routerwechsel).
  * **Einstellungen zurücksetzen:** Setzt die Konfiguration auf Werkseinstellungen zurück und startet den Einrichtungs-Assistenten neu (Tank-Buchführung und Wochentags-Statistik bleiben erhalten).
  * **ESP neu starten:** Führt einen sauberen Neustart des ESP8266 aus.
  * **Firmware-Update:** Spielt eine kompilierte `.bin`-Datei direkt aus dem Browser heraus ein.


## ☕ Unterstützung

Wenn dir dieses Projekt gefällt, du es erfolgreich nachgebaut hast und meine Arbeit freiwillig mit einem Kaffee unterstützen möchtest, freue ich mich sehr darüber:

[![GitHub Sponsors – Kaffee spendieren](https://img.shields.io/badge/GitHub%20Sponsors-Kaffee%20spendieren-EA4AAA?style=for-the-badge&logo=githubsponsors&logoColor=white)](https://github.com/sponsors/MLin2133)

---

## ⚠️ Haftungsausschluss & Sicherheitshinweis

Alle in diesem Repository bereitgestellten Schaltpläne, Quellcodes, 3D-Druckdateien und Anleitungen wurden nach bestem Wissen und Gewissen erstellt, dienen jedoch ausschließlich zu Informations- und Bastelzwecken.

* **Nachbau auf eigene Gefahr:** Der Nachbau, die Installation und der Betrieb der Hardware und Software erfolgen vollständig auf eigenes Risiko.
* **Elektrische Sicherheit:** Bei Projekten, die mit Kleinspannung (`bis 24V DC`), Wechselspannung (`8V–12V AC` Klingeltrafo) oder in der Nähe von Netzspannung (`230V AC`, z. B. im Sicherungskasten auf einer Hutschiene) betrieben werden, sind die geltenden VDE-Vorschriften und Sicherheitsregeln einzuhalten. Arbeiten an 230V-Anlagen dürfen ausschließlich von einer ausgebildeten Elektrofachkraft durchgeführt werden.
* **Keine Gewährleistung:** Es wird keinerlei Haftung oder Gewährleistung für die Richtigkeit, Vollständigkeit, Funktion sowie für eventuelle direkte oder indirekte Schäden an Personen, Geräten (z. B. ESP8266, FRITZ!Box, Uhrenmechanik) oder Gebäuden übernommen.
