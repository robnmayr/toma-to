#include "ScreenManager.h"
#include "PreferencesManager.h"
#include <esp_sleep.h>
#include <driver/rtc_io.h>
#include <DFRobotDFPlayerMini.h>

// DFPlayer-Objekt - als globale Instanz wie im funktionierenden Testprogramm
DFRobotDFPlayerMini dfPlayer;

ScreenManager::ScreenManager(GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT>* display) 
  : display(display), currentScreen(SCREEN_SLEEP), needsRedraw(true), 
    lastActivityTime(millis()), sleepEnabled(true), volume(2),
    dfPlayerInitialized(false), savedTimerMinutes(25), isPlayingSound(false),
    batteryVoltage(0.0), lastBatteryCheck(0) {
  
  // Initialisierung der Screen-Array
  for (int i = 0; i < SCREEN_COUNT; i++) {
    screens[i] = nullptr;
  }

  // Gespeicherte Lautstärke laden
  volume = PreferencesManager::loadVolume();

  // BATTERY_PIN für Batterie-Überwachung konfigurieren
  pinMode(BATTERY_PIN, INPUT);
  
  // DFPlayer initialisieren - NICHT hier, sondern in setup() nach Serial.begin()
  // initDFPlayer(); // Auskommentiert - wird später aufgerufen

  // Erste Batteriemessung durchführen
  checkBattery();
}

ScreenManager::~ScreenManager() {
  // Alle Screen-Objekte freigeben
  for (int i = 0; i < SCREEN_COUNT; i++) {
    if (screens[i] != nullptr) {
      delete screens[i];
      screens[i] = nullptr;
    }
  }
}

void ScreenManager::registerScreen(ScreenType type, Screen* screen) {
  // Vorherigen Screen freigeben, falls vorhanden
  if (screens[type] != nullptr) {
    delete screens[type];
  }
  
  screens[type] = screen;
}

void ScreenManager::switchToScreen(ScreenType type) {
  if (type >= SCREEN_COUNT || screens[type] == nullptr) {
    return; // Ungültiger Screen oder nicht registriert
  }
  
  // Aktuellen Screen verlassen
  if (screens[currentScreen] != nullptr) {
    screens[currentScreen]->exit();
  }
  
  // Zum neuen Screen wechseln
  currentScreen = type;
  
  // Neuen Screen betreten
  if (screens[currentScreen] != nullptr) {
    screens[currentScreen]->enter();
    needsRedraw = true;
  }
}

void ScreenManager::drawCurrentScreen() {
  if (needsRedraw && screens[currentScreen] != nullptr) {
    screens[currentScreen]->draw(*display);
    needsRedraw = false;
  }
}

void ScreenManager::updateCurrentScreen() {
  if (screens[currentScreen] != nullptr) {
    screens[currentScreen]->update();
  }
}

void ScreenManager::onRotaryClockwise() {
  // Aktivitätstimer aktualisieren
  updateActivityTimer(); 

  // Nur verarbeiten, wenn kein Sound abgespielt wird
  if (!isPlayingSound && screens[currentScreen] != nullptr) {
    screens[currentScreen]->onRotaryClockwise();
    needsRedraw = true;
  }
}

void ScreenManager::onRotaryCounterClockwise() {
  // Aktivitätstimer aktualisieren
  updateActivityTimer();

  // Nur verarbeiten, wenn kein Sound abgespielt wird
  if (!isPlayingSound && screens[currentScreen] != nullptr) {
    screens[currentScreen]->onRotaryCounterClockwise();
    needsRedraw = true;
  }
}

void ScreenManager::onButtonClick() {
  // Aktivitätstimer aktualisieren
  updateActivityTimer(); 
  
  // Nur verarbeiten, wenn kein Sound abgespielt wird
  if (!isPlayingSound && screens[currentScreen] != nullptr) {
    screens[currentScreen]->onButtonClick();
    needsRedraw = true;
  }
}

void ScreenManager::onButtonDoubleClick() {
  // Aktivitätstimer aktualisieren
  updateActivityTimer(); 
  
  // Nur für TimerSettingScreen weiterleiten
  if (!isPlayingSound && screens[currentScreen] != nullptr) {
    screens[currentScreen]->onButtonDoubleClick();
    needsRedraw = true;
  }
}

void ScreenManager::onButtonLongPress() {
  // Aktivitätstimer aktualisieren
  updateActivityTimer(); 
  
  // Nur verarbeiten, wenn kein Sound abgespielt wird
  if (!isPlayingSound && screens[currentScreen] != nullptr) {
    screens[currentScreen]->onButtonLongPress();
    needsRedraw = true;
  }
}

// Update der Aktivitätszeit bei jeder Nutzerinteraktion
void ScreenManager::updateActivityTimer() {
  lastActivityTime = millis();
}

// Überprüfung der Inaktivität
void ScreenManager::checkInactivity() {
  // Nur prüfen, wenn Sleep aktiviert ist und wir nicht im Sleep-Screen sind
  if (!sleepEnabled || currentScreen == SCREEN_SLEEP || isPlayingSound) {
    return;
  }
  
  // Prüfen, ob die Inaktivitätszeit überschritten wurde
  if (millis() - lastActivityTime > INACTIVITY_TIMEOUT) {
    // In den Sleep-Modus wechseln
    goToSleep();
  }
}

// Wechsel in den Sleep-Modus
void ScreenManager::goToSleep() {
  Serial.println("Preparing to enter sleep mode");
  
  // Zum Sleep-Screen wechseln
  switchToScreen(SCREEN_SLEEP);
  
  // Erzwingen einer sofortigen Aktualisierung des Displays
  needsRedraw = true;
  drawCurrentScreen();
  
  // Dem Display ausreichend Zeit geben, den Sleep-Screen vollständig zu rendern
  Serial.println("Giving display time to update...");
  delay(2000);
  
  // Display in den Stromsparmodus versetzen
  display->powerOff();
  
  Serial.println("Entering deep sleep mode");
  
  // ESP32 Deep Sleep mit Wakeup durch EXT1
  uint64_t bitmask = 1ULL << ROTARY_SW;
  esp_sleep_enable_ext1_wakeup(bitmask, ESP_EXT1_WAKEUP_ANY_LOW);
  
  delay(100);
  
  // Sleep starten
  esp_deep_sleep_start();
}

// Aufwecken aus dem Sleep-Modus
void ScreenManager::wakeUp() {
  Serial.println("Waking up from sleep mode");
  
  // Unbedingt zuerst den A0-Pin für die Batteriemessung konfigurieren
  pinMode(A0, INPUT);
  
  // Batterie messen
  checkBattery();

  // Zum Wakeup-Screen wechseln
  switchToScreen(SCREEN_WAKEUP);
  
  // Aktivitätstimer zurücksetzen
  updateActivityTimer();

  // Screen explizit zeichnen
  needsRedraw = true;
  drawCurrentScreen();
}

// DFPlayer initialisieren - verwendet die funktionierende Logik aus dem Testprogramm
void ScreenManager::initDFPlayer() {
  Serial.println("Initializing DFPlayer Mini...");
  
  // DFPlayer Serial-Verbindung wie im funktionierenden Testprogramm einrichten
  extern HardwareSerial DFPlayerSerial; // Referenz auf globale Instanz
  DFPlayerSerial.begin(9600, SERIAL_8N1, DFPLAYER_RX, DFPLAYER_TX);
  delay(1000); // Wichtige Wartezeit für DFPlayer-Initialisierung
  
  // DFPlayer initialisieren - exakt wie im funktionierenden Testprogramm
  if (dfPlayer.begin(DFPlayerSerial, false, false)) {
    dfPlayerInitialized = true;
    Serial.println("DFPlayer Mini initialized successfully!");
    
    // Grundeinstellungen - wie im Testprogramm
    dfPlayer.setTimeOut(2000);
    dfPlayer.EQ(DFPLAYER_EQ_NORMAL);
    dfPlayer.outputDevice(DFPLAYER_DEVICE_SD);
    
    // Lautstärke setzen - vereinfacht ohne Mapping
    dfPlayer.volume(volume * 3); // Einfache Multiplikation statt komplexes Mapping
    
    Serial.print("Initial volume set to: ");
    Serial.println(volume * 3);
    
    // Dateien zählen für Debug
    int fileCount = dfPlayer.readFileCounts();
    Serial.print("Files on SD card: ");
    Serial.println(fileCount);
    
  } else {
    dfPlayerInitialized = false;
    Serial.println("DFPlayer Mini initialization FAILED!");
    Serial.println("Please check wiring and SD card.");
  }
}

// Sound abspielen - vereinfacht basierend auf funktionierendem Testprogramm
void ScreenManager::playSound(int soundNumber) {
  if (!dfPlayerInitialized || volume <= 0 || isPlayingSound) {
    Serial.println("Cannot play sound - DFPlayer not initialized, volume 0, or already playing");
    return;
  }
  
  Serial.print("Playing sound #");
  Serial.println(soundNumber);
  
  // Sound abspielen - genau wie im Testprogramm
  dfPlayer.play(soundNumber);
  
  // Sound-Status setzen
  isPlayingSound = true;
  soundStartTime = millis();
}

// Sound-Status prüfen - basierend auf funktionierendem Testprogramm
void ScreenManager::checkSoundStatus() {
  if (!isPlayingSound) return;
  
  // DFPlayer-Events prüfen - wie im Testprogramm
  if (dfPlayerInitialized && dfPlayer.available()) {
    uint8_t type = dfPlayer.readType();
    int value = dfPlayer.read();
    
    // Behandle nur das Ende der Wiedergabe - wie im Testprogramm
    if (type == DFPlayerPlayFinished) {
      Serial.println("Sound playback finished (from event)");
      isPlayingSound = false;
      return;
    }
  }
  
  // Sicherheitstimeout - wenn Sound zu lange läuft
  if (millis() - soundStartTime > MAX_SOUND_DURATION) {
    Serial.println("Sound playback finished (from timeout)");
    isPlayingSound = false;
  }
}

// Lautstärke einstellen - vereinfacht ohne komplexes Mapping
void ScreenManager::setVolume(int newVolume) {
  if (newVolume < 0) newVolume = 0;
  if (newVolume > MAX_VOLUME_LEVEL) newVolume = MAX_VOLUME_LEVEL;
  
  volume = newVolume;

  PreferencesManager::saveVolume(volume);
  
  if (dfPlayerInitialized) {
    // Einfache Lautstärke-Berechnung wie im Testprogramm
    int dfPlayerVolume = volume * 3; // 0-9 wird zu 0-27 (max 30)
    if (dfPlayerVolume > 30) dfPlayerVolume = 30;
    
    dfPlayer.volume(dfPlayerVolume);
    
    Serial.print("Setting DFPlayer volume to: ");
    Serial.print(dfPlayerVolume);
    Serial.print(" (level ");
    Serial.print(volume);
    Serial.println(")");
  }
}

void ScreenManager::checkBattery() {
  uint32_t currentTime = millis();

  pinMode(A0, INPUT);
  
  // Batterie nur in Intervallen prüfen, um Stromverbrauch zu reduzieren
  if (currentTime - lastBatteryCheck >= BATTERY_CHECK_INTERVAL) {
    lastBatteryCheck = currentTime;
    
    // 16 Messungen durchführen und Durchschnitt bilden
    uint32_t Vbatt = 0;
    for(int i = 0; i < 16; i++) {
      Vbatt += analogReadMilliVolts(BATTERY_PIN);
    }
    batteryVoltage = 2 * Vbatt / 16 / 1000.0; // Für 1:2-Teiler anpassen und in Volt umrechnen
    
    Serial.print("Battery voltage: ");
    Serial.println(batteryVoltage, 3);

    needsRedraw = true;
  }
}

IconType ScreenManager::getBatteryIcon() const {
  // Batterie-Icon basierend auf Spannung auswählen
  if (batteryVoltage < 3.5) {
    return ICON_BATTERY_LOW;
  } else if (batteryVoltage >= 3.5 && batteryVoltage < 3.8) {
    return ICON_BATTERY_MEDIUM;
  } else {
    return ICON_BATTERY_FULL;
  }
}