# ⛽ Smarter Tankpreis Pro (ESP8266)

Ein autarker, smarter Tankpreis-Monitor für den **ESP8266**, der aktuelle Kraftstoffpreise über die **Tankerkönig-API** abruft, auf einem **1,3" SH1106 OLED-Display** darstellt, per **Drehencoder (KY-040)** bedient wird und ein umfangreiches **Web-Dashboard** inkl. Preisanalyse, Tank-Buchführung und Push-Benachrichtigungen (**ntfy**) bereitstellt.

---

## ✨ Features

* **Live-Preisvergleich (E5, E10, Diesel) & Öffnungszeiten:** Anzeige von bis zu 4 selbst gewählten Favoriten-Tankstellen mit Live-Öffnungsstatus, genauen Öffnungs-/Schließzeiten (*„öffnet um … Uhr“* / *„schließt um … Uhr“* / *„24h“*) und direkter Google-Maps-Verlinkung.
* **7 OLED-Ansichten & Drehgeber-Steuerung:** Direktes Blättern und Ändern von Sorte, Stamm-Tankstelle, Preis-Alarm und Tönen am Gerät über den KY-040 Drehencoder (inkl. automatischem Display-Standby).
* **E10- vs. E5-Spar-Check:** Berechnet automatisch in Echtzeit, ob sich E10 gegenüber E5 aktuell preislich lohnt.
* **24h-Preiskurve & Wochentags-Analyse:** Speichert Preisverläufe im 15-Minuten-Takt, erkennt das günstigste Zeitfenster des Tages (inkl. Tages-Tipp per Push) und wertet Durchschnittstiefstpreise nach Wochentagen aus.
* **Tank-Buchführung & Jahresstatistik:** Protokolliert bis zu 60 Tankvorgänge (Liter, Preis, Kilometerstand) dauerhaft im EEPROM inklusive Verbrauchsrechner (`L/100km`), Jahresübersicht und CSV-Export.
* **Push-Alarme via ntfy:** Benachrichtigt automatisch auf das Smartphone, sobald ein Wunschpreis unterboten wird (inkl. konfigurierbarer Nachtruhe).
* **Zero-Hardcode Setup & JSON-Backup:** Alle Zugangsdaten, Passwörter und Favoriten werden bequem über eine Einrichtungsseite im Browser konfiguriert, im EEPROM gespeichert und lassen sich als JSON-Backup sichern/wiederherstellen.
* **Komfortable Verwaltung im Web-Dashboard:** Passwortgeschützte Einstellungen inkl. direkter **Admin-/OTA-Passwortänderung**, **WLAN-Reset**, **Werks-Reset**, **ESP-Neustart** und direktem **Browser-Firmware-Update (`.bin`-Upload)** per Mausklick.
* **OTA-Updates & mDNS:** Erreichbar unter `http://benzin.local` sowie kabellose Firmware-Updates per ArduinoOTA und direkt im Web-Dashboard.

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Hardware
* **ESP8266 Board** (z. B. NodeMCU v2/v3 oder Wemos D1 Mini, 4 MB Flash)
* **1,3" OLED-Display (SH1106, I2C, 128×64 Pixel)**
* **KY-040 Drehencoder** (mit Taster)
* **Piezo-Buzzer**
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

### Arduino-Bibliotheken
Bitte installiere folgende Bibliotheken über den Arduino Bibliotheksverwalter:
* `U8g2` (by oliver)
* `WiFiManager` (by tzapu)
* `ArduinoJson` (Version 7.x)
* `Adafruit NeoPixel` (by Adafruit)

*(Die Bibliotheken `ESP8266WiFi`, `ESP8266WebServer`, `ESP8266mDNS`, `ESP8266HTTPClient`, `WiFiClientSecure`, `Wire`, `EEPROM`, `time` und `ArduinoOTA` sind bereits im ESP8266-Core enthalten.)*

---

## 🚀 Installation & Ersteinrichtung

### 1. Dateien vorbereiten & flashen
1. Flashe die Datei Tankpreis_Monitor_Final.ino.bin auf deinen ESP8266.
2. Verbinde dich nach dem Start mit dem WLAN-Hotspot Tankpreis-Setup (ohne Passwort) und hinterlege unter http://192.168.4.1 deine Heimnetz-Zugangsdaten.
3. Öffne anschließend im Browser http://aktien.local (oder die auf dem OLED-Display unter WLAN-INFO angezeigte IP-Adresse).
4. Lege im Einrichtungs-Assistenten dein Admin-/OTA-Passwort, die Datenquelle (Yahoo Finance ohne Key oder Finnhub mit Key), deine 3 Aktien-Symbole (z. B. SIE.DE, ENR.DE, SHL.DE) sowie optional deinen ntfy-Kanal fest und klicke auf „Einrichtung abschließen & starten“.

### 2. Kostenlosen Tankerkönig API-Key besorgen
1. Besuche die offizielle Registrierungsseite von Tankerkönig:  
   👉 **[Tankerkönig API-Key kostenlos beantragen](https://tankerkoenig.de)**
2. Fülle das Formular aus (Kategorie z. B. *Anderes Home-Automation-System* oder *private Website*).
3. Nach kurzer Prüfung erhältst du deinen 36-stelligen persönlichen API-Key per E-Mail.

### 3. WLAN & Basis-Setup durchführen
1. Nach dem ersten Start spannt der ESP8266 ein eigenes offenes WLAN auf: **`Tankpreis-Setup`** (ohne Passwort).
2. Verbinde dich mit diesem WLAN – es öffnet sich automatisch das Konfigurationsportal für dein Heimnetzwerk.
3. Öffne anschließend im Browser **`http://benzin.local`** (oder die auf dem OLED-Display unter *WLAN-INFO* angezeigte IP-Adresse).
4. Es erscheint automatisch die **Ersteinrichtungs-Maske** (siehe `Ersteinrichtung.pdf`):
   * **Admin- & OTA-Passwort** festlegen (schützt Einstellungen und Over-the-Air-Updates)
   * **Tankerkönig API-Key** eintragen
   * **Kraftstoffsorte** wählen (E5, E10 oder Diesel)
   * **Tankstellen per Ort oder PLZ suchen** (übernimmt automatisch die 4 günstigsten Stationen)
   * *(Optional)* **ntfy-Kanalname** für Push-Benachrichtigungen hinterlegen
5. Klicke auf **„Einrichtung abschließen & starten“** – fertig!

---

## 🎛️ Bedienung am Gerät & im Browser

### Am Gerät (OLED & Drehencoder)
* **Standby & Aufwecken:** Nach 5 Minuten Inaktivität schaltet sich das Display automatisch ab. Der erste Dreh oder Klick weckt es auf, ohne versehentlich Einstellungen zu verändern.
* **Navigation:** Durch **Drehen** wechselst du durch die 7 Menü-Ansichten:

| Seite | Titel | Funktion & Taster-Aktion (`Klick`) |
| :--- | :--- | :--- |
| **1** | **E5 / E10 / DIESEL / GUENSTIG!** | Zeigt den aktuellen Bestpreis (mit hochgestellter Zehntelcent-Ziffer), Bereichsbalken, Station und Preistrend (`+`/`-`/`=`). **Klick:** Preise sofort aktualisieren. |
| **2** | **FAVORITEN** | Übersicht aller 4 gespeicherten Tankstellen mit ihrem aktuellen Preis für die gewählte Sorte (`ZU` = geschlossen). |
| **3** | **STAMM-ST. / ALLE SORTEN** | Zeigt alle 3 Sorten (E5, E10, Diesel) für deine Stamm-Tankstelle. **Klick:** Bearbeitungsmodus aktivieren, per Drehen Station wählen, erneut klicken zum Speichern. |
| **4** | **SORTE** | **Klick & Drehen:** Wechselt dauerhaft zwischen `E5`, `E10` und `Diesel`. |
| **5** | **PREISALARM** | **Klick & Drehen:** Passt die Alarm-Schwelle in 1-Cent-Schritten dauerhaft an. |
| **6** | **TOENE** | **Klick:** Schaltet die akustischen Signale des Piezo-Buzzers dauerhaft `AN` oder `AUS`. |
| **7** | **WLAN-INFO** | Zeigt `http://benzin.local`, die IP-Adresse, den letzten API-Abruf, die WLAN-Signalstärke und ein Icon bei aktiver Browser-Verbindung. |

### Im Web-Dashboard (`http://benzin.local`)
* **Bestpreis, Öffnungszeiten & Spar-Check:** Farbcodierte Preisanzeige (Grün = unter Alarm, Gelb = Mittelwert, Rot = teuerste Station) samt genauen Öffnungs-/Schließzeiten (*„schließt um … Uhr“* / *„öffnet um … Uhr“*), Ersparnis-Rechner für deine Tankgröße sowie automatischer E5-vs.-E10-Spar-Check.
* **Tank-Buchführung:** Schnelles Eintragen von Liter, Preis und optional gefahrenen Kilometern (ohne Passwort) inklusive Jahresstatistik, Durchschnittsverbrauch (`L/100km`) und CSV-Export.
* **24h-Preiskurve & Wochentags-Schnitt:** Grafische Tageskurve im 15-Minuten-Takt mit günstigstem Zeitfenster, CSV-Export/Import sowie 7-Tage-Durchschnitt (`Mo–So`).
* **Einstellungen (passwortgeschützt):** Nach Eingabe deines Passworts lassen sich Sorte, Stamm-Tankstelle, Preis-Alarm, Tankgröße, API-Key, Favoriten per Umkreissuche, ntfy- & NTP-Server sowie Ruhezeiten anpassen.

---

## 🔄 Kabellose Firmware-Updates (OTA & Browser)

Künftige Updates lassen sich auf drei Wegen ohne USB-Kabel einspielen:
1. **Direkt im Web-Dashboard (`http://benzin.local`):** In der Arduino IDE über **Sketch → Kompilierte Binärdatei exportieren** eine `.bin`-Datei erzeugen, im entsperrten Einstellungsbereich unten auf den blauen Button **„Firmware-Update“** klicken und die `.ino.bin`-Datei auswählen – Upload und Neustart laufen vollautomatisch im Hintergrund.
2. **Über die Arduino IDE (ArduinoOTA):** Unter **Werkzeuge → Port → Netzwerk-Ports** (`benzin @ lokale IP`) auswählen und direkt flashen (Passwort = dein Admin-/OTA-Passwort).
3. **Über das WiFiManager-Portal (`http://192.168.4`):** Falls der Hotspot `Tankpreis-Setup` aktiv ist, lässt sich dort unter **„Update“** ebenfalls eine `.bin`-Datei hochladen.

---

## 📄 Vorschau & Dokumentation

* **`Ersteinrichtung.pdf`** – Ansicht der Setup-Maske beim ersten Start
* **`Tankpreis_Monitor_Start.pdf und Tankpreis_Monitor_Einstellungen.pdf`** – Ansicht des Web-Dashboards im laufenden Betrieb
---

## 🔒 Datenschutz, Sicherheit & Systemverwaltung

* Alle Zugangsdaten (WLAN, API-Key, Passwort, ntfy-Kanal) sowie deine Tank-Buchführung werden ausschließlich lokal im **EEPROM** deines ESP8266 abgelegt.
* Über den Button **„Einstellungen sichern“** im entsperrten Einstellungsbereich kannst du deine gesamte Konfiguration inklusive Tank-Historie jederzeit als `.json`-Datei sichern und bei Bedarf wiederherstellen.
* Im entsperrten Einstellungsbereich stehen dir zudem folgende Verwaltungsfunktionen zur Verfügung:
  * **Admin / OTA Passwort ändern:** Aktualisiert das Passwort sofort im EEPROM und für kabellose OTA-Updates.
  * **WLAN zurücksetzen:** Löscht die gespeicherten WLAN-Zugangsdaten und startet den Hotspot `Tankpreis-Setup` erneut (ideal für den mobilen Betrieb oder Routerwechsel).
  * **Einstellungen zurücksetzen:** Setzt die Konfiguration auf Werkseinstellungen zurück und startet den Einrichtungs-Assistenten neu (Tank-Buchführung und Wochentags-Statistik bleiben erhalten).
  * **ESP neu starten:** Führt einen sauberen Neustart des ESP8266 aus.
  * **Firmware-Update:** Spielt eine kompilierte `.bin`-Datei direkt aus dem Browser heraus ein.
