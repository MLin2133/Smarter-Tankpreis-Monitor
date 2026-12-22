#pragma once
#include <Arduino.h>

const char anleitung_text[] PROGMEM = R"rawliteral(
Smarter Tankpreis Pro – Projektbeschreibung & Bedienungsanleitung

1. Funktionsbeschreibung
Der Smarter Tankpreis Pro ist ein intelligentes, vollständig lokal im Heimnetz arbeitendes Kraftstoffpreis-Display auf Basis eines Wemos D1 Mini (ESP8266) und eines 1,3-Zoll-OLED-Displays. Der Monitor ruft alle 5 Minuten die aktuellen Live-Preise (Super E5, Super E10, Diesel) sowie den Öffnungsstatus (geöffnet / geschlossen) für deine 4 hinterlegten Tankstellen über die offizielle Tankerkönig-API ab, ermittelt automatisch die günstigste geöffnete Station, berechnet deine Ersparnis gegenüber der teuersten Tankstelle sowie optional gegenüber deiner Stamm-Tankstelle und speichert alle Einstellungen, Tankstellen-IDs, letzten Offline-Preise, deine Tank-Buchführung sowie den 7-Tage-Wochentags-Durchschnitt dauerhaft im EEPROM.

1.0 Highlights & Ausstattung
- Zero-Code-Inbetriebnahme (Web-Setup-Assistent): Nach dem Flashen sind keinerlei Änderungen am Quellcode nötig – nach der WLAN-Verbindung startet automatisch ein geführter Einrichtungs-Assistent im Browser (http://benzin.local) zur Festlegung von Passwort, Tankerkönig-API-Key, Start-Tankstellen per Ortssuche und optionalem Push-Kanal.
- Lokale Bedienung (7 Menüseiten): Kontrastreiches 1,3-Zoll-OLED-Display (SH1106, um 180° gedreht) mit Drehgeber (Rotary Encoder), individueller Startgrafik (bootscreen.h) inklusive Autoren-Monogramm, großer Preisanzeige mit hochgestellter Zehntelcent-Ziffer, Gesamtübersicht aller 4 Tankstellen, 3-Sorten-Detailansicht deiner Stamm-Tankstelle, Sortenwahl (E5/E10/Diesel), Preis-Alarm, akustischem Feedback über einen Piezo-Buzzer sowie einer optionalen WS2812B-Status-LED (Grün = unter Alarmpreis, Gelb = Mittelwert, Rot = teuerste Station).
- Smartes Web-Dashboard (http://benzin.local): Live-Datum & Uhrzeit, farbcodierter Bestpreis (Grün = unter Alarm-Schwelle, Gelb = Mittelwert, Rot = teuerste Station), exakte Öffnungszeiten („schließt um ... Uhr“ / „öffnet um ... Uhr“ / „24h“), Ersparnis-Rechner für deine Tankgröße (inkl. Vergleich zur Stamm-Tankstelle, E5-vs.-E10-Sparcheck und Cache-/Status-Warnhinweis), Tank-Buchführung mit Jahresstatistik und Verbrauchsanalyse (L/100km), robuste 24h-SVG-Preiskurve inklusive Y-Achse, günstigstem Zeitfenster, CSV-Export/Import und 7-Tage-Wochentags-Durchschnitt (Mo–So), Übersicht „Meine Favoriten“ inklusive Trend-Pfeil (+ / - / =) und 1-Klick-Navigation zu Google Maps, CSV-/Excel-Export, JSON-Backup & Restore sowie passwortgeschützte Einstellungen für Sorte, Stamm-Tankstelle, Preis-Alarm, Tankgröße, Ortssuche im Umkreis, alle 4 Tankstellen-IDs (mit bereinigter Namens- & Adress-Erkennung), ntfy-Kanal, ntfy-Server, Nachtruhe-Zeiten, NTP-Zeitserver, Passwort-Änderung, WLAN-/Werks-Reset, ESP-Neustart und direktem Browser-Firmware-Update (.bin).
- Flexible Push-Mitteilungen (ntfy.sh oder eigener ntfy-Server): Sofortige Benachrichtigung inklusive Signalton, sobald eine geöffnete Tankstelle deinen eingestellten Wunschpreis unterschreitet, ein einmaliger Tages-Tipp zum günstigsten Zeitfenster (ab 12 Messwerten im 24h-Puffer zwischen 07:00 und 20:00 Uhr) sowie Bestätigungen bei Einstellungsänderungen, Passwort-Änderungen, gespeicherten Tankvorgängen und wiederhergestellten Backups.
- WLAN & kabellose Updates (OTA & Web-Updater): Integrierter WiFiManager (WLAN: Tankpreis-Setup / IP: 192.168.4.1), automatische Uhrzeit-Synchronisation (NTP) inklusive Nachtruhe (Standard: 22:00–07:00 Uhr) sowie kabellose Firmware-Updates sowohl direkt aus der Arduino IDE (ArduinoOTA) als auch per .bin-Upload direkt im Web-Dashboard.

1.1 Warum ein eigener Tankpreis-Monitor statt einer Smartphone-App? (Pro & Kontra)
Da sowohl dieses Projekt als auch offizielle Tank-Apps und Preisportale (wie Clever Tanken, mehr-tanken oder ADAC Drive) auf exakt dieselbe staatliche Datenquelle der Markttransparenzstelle für Kraftstoffe (via Tankerkönig-API) zugreifen, sind die angezeigten Preise zu 100 % identisch.

Vorteile des eigenen Tankpreis-Monitors (Pros)
- Sofort im Blick (Zero-Click / Ambient Display): Ein kurzer Blick im Vorbeigehen genügt – kein Smartphone entsperren, keine App öffnen und keine Werbung wegklicken.
- 100 % werbefrei & voller Datenschutz: Kostenlose Tank-Apps finanzieren sich oft über Vollbild-Werbung oder werten Standort- und Bewegungsprofile aus; der Monitor fragt ausschließlich direkt, ohne Tracking und ohne Account-Zwang die offizielle Tankerkönig-API ab.
- Private Push-Alarme ohne Abo: Benachrichtigungen laufen wahlweise über einen eigenen lokalen ntfy-Server im Heimnetz oder über ntfy.sh (inklusive konfigurierbarer Nachtruhe und akustischem Signalton direkt am Gerät) – ganz ohne Bezahl-Abo.
- Tiefergehende Preis- & Verbrauchsanalysen: Bietet mit 24h-Preiskurve, 7-Tage-Wochentags-Schnitt (Mo–So), automatischem E5/E10-Sparcheck, Tages-Tipp, Stamm-Tankstellen-Vergleich und integrierter Verbrauchs-Buchführung (L/100 km) deutlich mehr Auswertungen als die meisten kostenlosen Store-Apps.
- Volle Datenhoheit & Lernprojekt: Komplette Sicherung und Weiterverarbeitung aller Preis- und Verbrauchsdaten über offenen CSV- und JSON-Export; zudem bist du unabhängig von App-Updates oder eingestellten Diensten und kannst jedes Detail in Hard- und Software selbst anpassen.

Vorteile einer fertigen Smartphone-App (Kontras des DIY-Monitors)
- GPS & Routenplanung auf Langstrecken: Auf langen Urlaubs- oder Autobahnfahrten zeigt eine App per Live-GPS automatisch die günstigsten Tankstellen entlang der Route, während der Monitor auf deine 4 gespeicherten Favoriten (bzw. manuelle Umkreissuche) optimiert ist.
- Mobile Payment an der Zapfsäule: Funktionen wie das direkte Bezahlen per Smartphone direkt an der Säule sind offiziellen Anbieter-Apps vorbehalten.
- Sofort startklar & kostenlos: Eine App ist in wenigen Sekunden aus dem App-Store installiert – beim Monitor fallen ca. 10–15 € Materialkosten (Wemos D1 Mini, OLED, Drehgeber, Buzzer, Gehäuse) und einmaliger Bau-/Einrichtungsaufwand an.
- Kein Dauerbetrieb nötig: Eine App verbraucht nur Strom, wenn du sie öffnest – der Monitor läuft 24/7 am USB-Netzteil (allerdings mit sehr geringen Stromkosten von ca. 1–1,50 € pro Jahr).
- Mobilfunk-Integration: Eine App nutzt unterwegs automatisch mobile Daten, während der Monitor an ein WLAN (oder einen Smartphone-Hotspot) gebunden ist.

2. Inbetriebnahme & Erste Einrichtung

Schritt 1: Firmware flashen & WLAN verbinden (WiFiManager)
1. Flashe den Sketch ohne vorherige Code-Anpassung auf deinen Wemos D1 Mini (ESP8266).
2. Nach dem Start öffnet das Gerät automatisch für 3 Minuten (180 Sekunden) den WLAN-Hotspot „Tankpreis-Setup“ (erfolgt in dieser Zeit keine Eingabe, schließt sich das Portal automatisch).
3. Verbinde dich mit deinem Smartphone oder PC mit „Tankpreis-Setup“ (ohne Passwort), öffne im Browser http://192.168.4.1, tippe auf „Configure WiFi“, wähle dein 2,4-GHz-Heimnetz aus, gib das WLAN-Passwort ein und bestätige mit „Save“.

Schritt 2: Ersteinrichtung im Browser (Setup-Assistent)
1. Sobald der Monitor mit deinem WLAN verbunden ist, zeigt das OLED-Display den Hinweis „Ersteinrichtung: http://benzin.local“.
2. Öffne http://benzin.local (oder die auf Menüseite 7 angezeigte IP-Adresse) im Browser – es erscheint automatisch der Einrichtungs-Assistent:
  - Lege dein persönliches Admin- & OTA-Passwort fest (mindestens 4 Zeichen).
  - Trage deinen kostenlosen 36-stelligen Tankerkönig-API-Key ein (erhältlich unter onboarding.tankerkoenig.de).
  - Wähle deine bevorzugte Kraftstoffsorte (E5, E10 oder Diesel).
  - Gib deinen Ort oder deine 5-stellige Postleitzahl ein und klicke auf „Suchen“ – die 4 günstigsten Tankstellen im Umkreis von 5 km werden automatisch ermittelt und übernommen.
  - Optional: Trage deinen persönlichen ntfy-Kanalnamen (Topic) sowie die ntfy-Server-Adresse ein (Standard: http://ntfy.sh oder dein lokaler Heimserver).
3. Klicke auf „Einrichtung abschließen & starten“ – alle Daten werden dauerhaft im EEPROM gespeichert, die aktuellen Preise werden sofort geladen und das normale Web-Dashboard öffnet sich.

Schritt 3: Verhalten bei Stromausfall & Neustart
- Alle Einstellungen, Passwörter, Tankstellen-IDs, der 7-Tage-Wochentags-Durchschnitt, die letzten abgerufenen Preise sowie die gespeicherten Tankvorgänge (Tank-Buchführung) bleiben dauerhaft im EEPROM erhalten.
- Bei kurzem Internet-Ausfall zeigt der Monitor automatisch die zuletzt gespeicherten Offline-Preise an und blendet im Dashboard einen entsprechenden Hinweis ein. Der 24h-Preisverlauf füllt sich nach einem Neustart im 15-Minuten-Takt neu im Arbeitsspeicher (RAM) und zeigt bis zum Vorliegen von mindestens 3 gültigen Messwerten sauber einen Statushinweis statt einer Fehlerkurve.

Schritt 4: Smartphone-Benachrichtigungen (ntfy)
1. Öffne die kostenlose App ntfy (Android / iOS) auf deinem Smartphone.
2. Tippe auf + (Thema abonnieren) und wähle deinen Server (Standard: https://ntfy.sh oder deinen eigenen lokalen ntfy-Server).
3. Trage deinen im Setup gewählten Kanalnamen (Topic) ein und bestätige mit „Abonnieren“.

Schritt 5: Mobiler Betrieb über Smartphone-Hotspot (unterwegs)
1. Hotspot vorbereiten (2,4 GHz):
  - Der Wemos D1 Mini unterstützt ausschließlich 2,4-GHz-WLAN. Aktiviere am Smartphone im mobilen Hotspot die Option „2,4 GHz“ (bzw. beim iPhone „Kompatibilität maximieren“).
2. Mit dem Hotspot verbinden:
  - Wird das Gerät außerhalb deines Heimnetzes gestartet, öffnet es automatisch das Setup-WLAN „Tankpreis-Setup“ (http://192.168.4.1). Wähle dort unter „Configure WiFi“ deinen Smartphone-Hotspot aus und speichere die Zugangsdaten (Hinweis: Bei Rückkehr ins Heimnetz kannst du im Web-Dashboard bequem auf „WLAN zurücksetzen“ klicken, um wieder dein Heimnetz einzurichten).
3. Zeitserver (NTP) & ntfy-Push unterwegs:
  - Falls du zu Hause einen lokalen NTP- oder ntfy-Server nutzt, trage im Web-Dashboard unter NTP-Zeitserver pool.ntp.org sowie unter ntfy-Server https://ntfy.sh ein (oder schalte „ntfy-Push: AUS“).
4. Tankstellen vor Ort anpassen:
  - Öffne am Smartphone http://benzin.local (oder die auf Menüseite 7 angezeigte Hotspot-IP) und nutze in den Einstellungen die Umkreissuche („Ort suchen“), um mit einem Klick die 4 günstigsten Tankstellen an deinem aktuellen Aufenthaltsort zu übernehmen.

3. Bedienungsanleitung am Gerät (OLED & Drehgeber)
Beim Einschalten zeigt das Display für 3,5 Sekunden den Startbildschirm („SMARTER TANKPREIS – TANKPREIS PRO“) mit Zapfsäulen-Symbol und dem Autoren-Logo unten rechts. Nach 5 Minuten Inaktivität schaltet sich das Display automatisch ab – der erste Dreh oder Klick weckt es auf, zeigt für 1,5 Sekunden erneut den Startbildschirm und wechselt anschließend wieder auf die aktive Preisanzeige (ohne dabei versehentlich etwas zu verstellen).
Durch Drehen wechselst du zwischen den 7 Menü-Ansichten (oben links wird die aktuelle Uhrzeit und oben rechts das Datum eingeblendet):

1. E5 / E10 / DIESEL / GÜNSTIG! (Hauptansicht):
  - Zeigt den günstigsten aktuellen Literpreis der gewählten Sorte in großer Schrift mit hochgestellter dritter Nachkommastelle, einen Bereichsbalken sowie darunter den Stationsnamen inklusive gekürzter Straße (z. B. „ARAL Bahnhofstr.“) zur eindeutigen Unterscheidung und den Preistrend ([+], [-], [=]).
  - Liegt der Preis unter deinem Preis-Alarm, wechselt die Überschrift auf „GUENSTIG!“. Ein Klick lädt sofort aktuelle Preise nach.
2. ALLE 4 (FAVORITEN):
  - Zeigt alle 4 konfigurierten Tankstellen (jeweils mit Marke und gekürzter Straße) untereinander mit ihrem aktuellen Preis für die gewählte Sorte (geschlossene Stationen sind mit „ZU“ markiert).
3. STAMM-ST. / ALLE SORTEN:
  - Zeigt alle 3 Kraftstoffsorten (E5, E10, Diesel) samt Preistrend für deine gewählte Stamm-Tankstelle (oder die günstigste Station).
  - Ein Klick aktiviert den Bearbeitungsmodus, Drehen wechselt direkt zwischen den 4 Stationen und „Automatisch“, erneuter Klick speichert im EEPROM.
4. SORTE:
  - Klick aktiviert den Bearbeitungsmodus, Drehen wechselt zwischen E5, E10 und Diesel, erneuter Klick speichert dauerhaft.
5. PREISALARM:
  - Klick aktiviert den Bearbeitungsmodus, Drehen verändert die Alarm-Schwelle in 1-Cent-Schritten, erneuter Klick speichert im EEPROM.
6. TÖNE:
  - Klick schaltet die akustischen Signale des Piezo-Buzzers dauerhaft AN oder AUS.
7. WLAN-INFO:
  - Zeigt die lokale Webadresse (http://benzin.local), die IP-Adresse, den Zeitpunkt der letzten API-Aktualisierung, die WLAN-Signalstärke in dBm inklusive 4-Ring-Fächersymbol sowie rechts ein Smartphone-Symbol mit Häkchen bei aktiver Browser-Verbindung.

4. Bedienung über das Web-Dashboard & OTA-Updates
Öffne im Browser http://benzin.local (oder die auf Seite 7 angezeigte IP-Adresse); ein integriertes Zapfsäulen-SVG-Favicon wird sowohl direkt im HTML als auch über /favicon.ico ausgeliefert:
- Bestpreis, Öffnungszeiten & Ersparnis-Rechner: Zeigt oben Live-Datum und Uhrzeit, den aktuell günstigsten Literpreis (farblich in Grün, Gelb oder Rot hervorgehoben) samt Zapfsäulen-SVG-Icon, den Stationsnamen inklusive gekürzter Straße, Öffnungsstatus samt genauer Öffnungs- bzw. Schließzeit („Geöffnet (schließt um ... Uhr)“ / „Geschlossen (öffnet um ... Uhr)“ / „Geöffnet (24h)“), den Zeitpunkt der letzten Aktualisierung sowie deine rechnerische Ersparnis pro Tankfüllung im Vergleich zur teuersten Tankstelle. Ist eine feste Stamm-Tankstelle gewählt, wird darunter zusätzlich die Preisdifferenz pro Liter und die Ersparnis auf deine Tankgröße gegenüber der Stamm-Tankstelle eingeblendet; bei Benzin (E5/E10) prüft ein farblich hervorgehobener Spar-Check-Kasten zudem live, ob die Preisdifferenz zwischen E10 und E5 groß genug ist (Grün ab 3,5 ct/L = E10 lohnt sich, Gelb darunter = E5 reicht, Blau = E5 günstiger). Bei Cache-/Offline- oder Abrufhinweisen erscheint ein Warnbanner direkt in der Karte.
- Tank-Buchführung & Jahresstatistik: Erfasse deine Tankvorgänge direkt über die Felder für Liter, Literpreis (€/L) und optional gefahrene Kilometer (km) per Klick auf „Getankt!“ (ohne Passwortabfrage) – Liter und Preis werden beim Laden automatisch mit deiner hinterlegten Tankgröße und dem aktuellen Bestpreis vorausgefüllt. Die letzten 60 Tankungen werden dauerhaft im EEPROM gespeichert; einzelne Einträge lassen sich per 2-Klick-Schutz (✕ -> ?) oder die gesamte Liste über „Alle löschen“ (inklusive Passwortschutz) entfernen, und über „CSV speichern“ lädst du die Buchführung jederzeit inklusive Strecke und Verbrauch (L/100km) als Excel-Tabelle (tank_buchfuehrung.csv) herunter. Oberhalb der Liste zeigt die Jahresstatistik automatisch die Anzahl der Tankungen, die Gesamtliter, die Gesamtkosten, den Durchschnittspreis sowie bei erfassten Kilometern den Durchschnittsverbrauch (Ø L/100km) des laufenden Jahres an.
- Meine Favoriten (aktuelle Sorte) & 1-Klick-Navigation: Listet deine 4 hinterlegten Stationen (jeweils mit der aktuell gewählten Sorte in der Überschrift) mit dem bereinigten Markennamen, der vollständigen, getrimmten Adresse darunter, Öffnungsstatus inklusive genauer Schließ- oder Öffnungszeit („geöffnet (schließt um ... Uhr)“ / „geschlossen (öffnet um ... Uhr)“ / „geöffnet (24h)“), Preistrend (+ / - / =) und aktuellem Literpreis auf; deine gewählte Stamm-Tankstelle ist mit einem Stern (★) markiert, und über das Karten-Symbol (🗺) rechts neben jedem Preis startest du auf dem Smartphone direkt die Navigation per Google Maps.
- 24h-Preiskurve, beste Tank-Uhrzeit & 7-Tage-Wochentags-Schnitt: Ein Ringpuffer im Arbeitsspeicher (96 Werte im 15-Minuten-Takt für E5, E10 und Diesel) zeichnet ab mindestens 3 gültigen Messwerten den Tagesverlauf als SVG-Linie mit gelben Messpunkten sowie einem rot hervorgehobenen Punkt samt gestrichelter Zeitlinie für den aktuellen Zeitpunkt, einer Y-Achse für Tageshöchst- und Tiefstpreis in € sowie gestrichelten Hilfslinien und hebt das günstigste Zeitfenster des Tages farblich hervor; über „24h-CSV speichern“ exportierst du den kompletten Tagesverlauf aller 3 Sorten (tankpreise_24h.csv) und kannst ihn nach einem Neustart oder OTA-Update über „24h-CSV laden“ (passwortgeschützt) jederzeit wieder einspielen. Darunter speichert eine 7-Tage-Statistik (Mo–So) dauerhaft im EEPROM den durchschnittlichen Tages-Tiefstpreis pro Wochentag und hebt den günstigsten Tag der Woche farblich hervor. Sobald zwischen 07:00 und 20:00 Uhr mindestens 12 Messwerte vorliegen, sendet der Monitor zudem einmal täglich einen ntfy-Tages-Tipp mit dem günstigsten Zeitfenster.
- CSV-/Excel-Export: Über den Button „Als CSV Datei speichern“ lädst du die aktuelle Preisübersicht (E5, E10, Diesel) aller 4 Tankstellen (inklusive gekürztem Straßennamen) als Excel-kompatible Tabelle (tankpreise.csv) herunter.
- Einheitliche Button-Farben & Rückmeldung: Alle Bedienungs- und Aktions-Buttons sind Blau, alle Speicher- und Sicherungs-Buttons Grün, alle CSV-Export- und Reset-Buttons Rot, der Passwort-Ändern-Button Pink und der Neustart-Button Lila gestaltet; beim Anklicken bestätigen die Buttons ihre Ausführung direkt auf der Schaltfläche (z. B. „Gespeichert ✓“).
- Passwortgeschützte Einstellungen:
  - Einstellungen entsperren: Alle Konfigurationsfelder sind durch dein im Setup festgelegtes Admin- / OTA-Passwort geschützt und werden erst nach Eingabe und Klick auf „Entsperren“ freigeschaltet.
  - Sorte, Stamm-Tankstelle, Preis-Alarm, Tankgröße & API-Key: Wähle deine Kraftstoffsorte (E5, E10, Diesel), lege deine Stamm-Tankstelle fest, passe den Preis-Alarm (€/L) und deine Tankgröße (Liter) an oder ändere deinen 36-stelligen Tankerkönig-API-Key direkt im Browser.
  - Tankerkönig-Umkreissuche im Browser („Ort suchen“): Gib einen beliebigen Ortsnamen oder eine 5-stellige Postleitzahl sowie einen Suchradius in Kilometern ein und klicke auf „Ort suchen“. Der Browser ermittelt die Koordinaten und ruft über die kostenlose Tankerkönig-List-API die 4 günstigsten Tankstellen im Umkreis für die gewählte Sorte ab. Mit einem Klick auf „Alle 4 in ID0–ID3 übernehmen“ werden die vier Tankstellen-IDs direkt in die Formularfelder eingetragen und nach Klick auf „Einstellungen speichern“ samt bereinigter Namen, Adressen und Öffnungszeiten dauerhaft im EEPROM gesichert.
  - Tankstellen-IDs manuell ändern: Alternativ kannst du beliebige 36-stellige Tankstellen-IDs manuell in ID0–ID3 eintragen und speichern (Name, Adresse und Öffnungszeiten werden automatisch von Tankerkönig geladen und eine Push-Bestätigung gesendet; bei ungültigem API-Key oder Abruffehler erfolgt zudem automatisch eine ntfy-Warnung).
  - ntfy-Kanal, ntfy-Server, Nachtruhe-Zeiten & NTP-Zeitserver anpassen: Ändere jederzeit den ntfy-Kanalnamen (Topic), die Adresse des ntfy-Servers (Standard: http://ntfy.sh oder dein eigener lokaler Server), den Nachtruhe-Zeitraum (von–bis Uhr, Standard: 22–7 Uhr) sowie die Adresse des NTP-Zeitservers (Standard: pool.ntp.org oder dein Router) über ihre eigenen Speicher-Buttons direkt im Browser – jede Änderung wird dauerhaft im EEPROM gesichert und per Push-Mitteilung bestätigt.
  - Ton, Nachtruhe, Push, Status-LED, Display aufwecken & manueller Abruf: Schalte Piezo-Töne, Nachtruhe, ntfy-Push und die optionale WS2812B-Status-LED dauerhaft AN oder AUS (inklusive Push-Bestätigung; die Nachtruhe schaltet neben den Tönen auch die Status-LED automatisch während deiner konfigurierten Ruhezeiten ab), teste die Alarm-Melodie über „Test-Ton“, lasse die Status-LED über „LED-Test“ einmal das komplette Regenbogen-Farbspektrum durchlaufen (danach kehrt sie automatisch zur aktuellen Preisfarbe zurück), wecke das OLED-Display aus dem Standby über „Display aufwecken“ direkt aus dem Browser auf oder lade über „Jetzt abrufen“ sofort die neuesten Preise von Tankerkönig nach.
  - Backup & Wiederherstellung (JSON): Mit „Einstellungen sichern“ lädst du alle gespeicherten EEPROM-Einstellungen sowie deine komplette Tank-Buchführung (inklusive Tankstellen-IDs, Namen/Adressen, Preis-Alarm, Tankgröße, Ton/Nachtruhe/Push, Nachtruhe-Zeiten, API-Key, ntfy- und NTP-Werten) als Datei (tankpreis_pro_backup.json) herunter. Über „Einstellungen wiederherstellen“ wählst du eine gesicherte .json-Datei aus, schreibst Einstellungen und Tankvorgänge zurück ins EEPROM und lädst die aktuellen Preise neu (fehlen in der Datei Stationsnamen zu einer ID, werden Name, Adresse und Öffnungszeiten automatisch frisch von Tankerkönig nachgeladen).
  - Admin / OTA Passwort ändern: Ändere direkt im Browser über den pinken Button „Passwort ändern“ dein gemeinsames Admin- und OTA-Passwort (4–31 Zeichen). Das neue Passwort wird sofort im EEPROM gespeichert, für ArduinoOTA sowie das direkte Browser-Update im laufenden Betrieb aktiviert und per ntfy-Push bestätigt.
  - Einstellungen Zurücksetzen und ESP8266 neu starten: Über die beiden nebeneinanderliegenden roten Buttons unter „Einstellungen Zurücksetzen und ESP8266 neu starten“ kannst du (jeweils nach Sicherheitsabfrage) entweder über „WLAN zurücksetzen“ ausschließlich die gespeicherten WLAN-Zugangsdaten löschen (öffnet beim Neustart wieder den Hotspot „Tankpreis-Setup“) oder über „Einstellungen zurücksetzen“ alle Konfigurationen (API-Key, Tankstellen, Passwort, Preis-Alarm) auf die Werkseinstellungen zurücksetzen und den Setup-Assistenten erneut starten (Tank-Buchführung und Wochentags-Schnitt bleiben dabei erhalten). Darunter startet der lila Button „ESP neu starten“ den Wemos D1 Mini bei Bedarf sauber neu.
  - Firmware-Update (.bin Datei) direkt im Browser: Über den blauen Button „Firmware-Update“ ganz unten in den entsperrten Einstellungen wählst du eine in der Arduino IDE exportierte .bin-Firmwaredatei (Sketch -> Kompilierte Binärdatei exportieren) direkt aus. Das Update wird ohne neues Browser-Fenster im Hintergrund übertragen und der ESP8266 startet danach automatisch neu. (Alternativ ist ein .bin-Upload auch im WiFiManager-Hotspot „Tankpreis-Setup“ unter http://192.168.4.1 -> „Update“ möglich.)
- Kabellose Firmware-Updates (ArduinoOTA): Künftige Code-Anpassungen können außerdem direkt aus der Arduino IDE über Werkzeuge -> Port -> Netzwerk-Ports (benzin @ lokale IP) per WLAN hochgeladen werden (OTA-Passwort = dein im Setup festgelegtes bzw. im Browser geändertes Admin-Passwort).
- Fußzeile (WLAN-Status, Easter-Egg & System-Diagnose): In der oberen Zeile der Fußzeile werden links die aktuelle WLAN-Empfangsstärke in Prozent und dBm inklusive farbigem 4-Balken-Symbol und rechts „Tankpreis Pro“ samt ML-Logo angezeigt; darunter stehen zentriert das π-Easter-Egg sowie die laufende System-Diagnose (Uptime, freier RAM und letzter Reset-Grund).

5. Technischer Anschlussplan (Wemos D1 Mini / ESP8266)
A. Pin-Belegung am Wemos D1 Mini
- 1,3" OLED Display (SH1106): VCC / GND -> Wemos 3V3 / G (Stromversorgung 3,3V)
- 1,3" OLED Display (SH1106): SCL / SDA -> Wemos D1 / D2 (I2C Takt- und Datenleitung, im Code um 180 Grad gedreht: U8G2_R2)
- Drehgeber (KY-040): + / GND -> Wemos 3V3 / G (Stromversorgung 3,3V)
- Drehgeber (KY-040): CLK / DT / SW -> Wemos D6 / D7 / D3 (Drehrichtung A/B und Tastendruck)
- Piezo-Buzzer (passiv): + / - -> Wemos D8 / GND (PWM-Signal fuer Klick-Toene & Preis-Alarm-Melodie)
- WS2812B LED (1 Pixel, optional): DIN / 5V / GND -> Wemos D4 / 5V / G (farbliche Preisanzeige & Alarm-Blitz)

B. Stromversorgung & Hinweise zum Aufbau
- Spannungsversorgung: Der Wemos D1 Mini wird ueber ein handelsuebliches 5V-USB-Netzteil versorgt. Alle GND-Leitungen der Bauteile muessen miteinander verbunden sein.
- Display-Ausrichtung: Falls das Display auf dem Kopf steht, in der Hauptdatei bei der Initialisierung von u8g2 zwischen U8G2_R0 (0 Grad) und U8G2_R2 (180 Grad) wechseln.
- Hardware-Kompatibilitaet: Die Pin-Belegung von OLED, Drehgeber und Buzzer ist zu 100 % identisch mit dem Strompreis-Monitor – du kannst das Gehaeuse und die Platine direkt weiterverwenden.
)rawliteral";