#include <Arduino.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include <Fonts/FreeMonoBold18pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include <OneButton.h>
#include <DFRobotDFPlayerMini.h>
#include <esp_sleep.h>
#include <driver/rtc_io.h>

// DFPlayer-Kommunikation - WICHTIG: Genau wie im funktionierenden Testprogramm
HardwareSerial DFPlayerSerial(1); // Für DFPlayer Mini

// Includes for .h-Files
#include "config/config.h"
#include "managers/ScreenManager.h"
#include "managers/PreferencesManager.h"
#include "screens/SleepScreen.h"
#include "screens/WakeupScreen.h"
#include "screens/TimerSettingScreen.h"
#include "screens/TimerRunningScreen.h"
#include "screens/SettingsScreen.h"

// Includes for .cpp-Files
#include "managers/ScreenManager.cpp"
#include "managers/PreferencesManager.cpp"
#include "screens/SleepScreen.cpp"
#include "screens/WakeupScreen.cpp"
#include "screens/TimerSettingScreen.cpp"
#include "screens/TimerRunningScreen.cpp"
#include "screens/SettingsScreen.cpp"

// Display-Instanz
GxEPD2_BW<GxEPD2_DRIVER_CLASS, GxEPD2_DRIVER_CLASS::HEIGHT> display(GxEPD2_DRIVER_CLASS(PIN_CS, PIN_DC, PIN_RST, PIN_BUSY));

// Rotary Encoder und Button
volatile int rotaryPosition = 0;
volatile bool rotaryDirection = false;
volatile bool rotaryChange = false;
OneButton button(ROTARY_SW, true);

// Rotary encoder state tracking
volatile int encoderState = 0;
volatile int lastEncoderState = 0;
volatile int lastEncoded = 0;
const int ENCODER_STEP_THRESHOLD = 4;

// Debounce-Variablen
volatile unsigned long lastRotaryInterruptTime = 0;
const unsigned long rotaryDebounceTime = 10;

// Screen Manager
ScreenManager* screenManager;

// Interrupt-Handler für Rotary Encoder
void IRAM_ATTR handleEncoder() {
  unsigned long interruptTime = millis();
  
  if (interruptTime - lastRotaryInterruptTime > rotaryDebounceTime) {
    int MSB = digitalRead(ROTARY_CLK);
    int LSB = digitalRead(ROTARY_DT);
    
    int encoded = (MSB << 1) | LSB;
    
    if (encoded != lastEncoded) {
      if ((lastEncoded == 0b00 && encoded == 0b01) ||
          (lastEncoded == 0b01 && encoded == 0b11) ||
          (lastEncoded == 0b11 && encoded == 0b10) ||
          (lastEncoded == 0b10 && encoded == 0b00)) {
        encoderState++;
      } else if ((lastEncoded == 0b00 && encoded == 0b10) ||
                 (lastEncoded == 0b10 && encoded == 0b11) ||
                 (lastEncoded == 0b11 && encoded == 0b01) ||
                 (lastEncoded == 0b01 && encoded == 0b00)) {
        encoderState--;
      }
      
      lastEncoded = encoded;
    }
    
    if (abs(encoderState - lastEncoderState) >= ENCODER_STEP_THRESHOLD) {
      rotaryDirection = (encoderState > lastEncoderState);
      lastEncoderState = encoderState;
      rotaryChange = true;
    }
    
    lastRotaryInterruptTime = interruptTime;
  }
}

// Funktionsprototypen für Button Handler
void handleButtonClick();
void handleButtonLongPress();

void setup() {
  Serial.begin(115200);
  delay(1000); // Wichtige Wartezeit für stabile Serial-Verbindung
  Serial.println("Toma-TO Pomodoro Timer starting up...");
  
  // Prüfen, ob es ein Aufwachen aus dem Deep Sleep ist
  esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_cause();
  bool isWakeUp = (wakeup_reason != ESP_SLEEP_WAKEUP_UNDEFINED);
  
  Serial.print("Wakeup reason: ");
  Serial.println(wakeup_reason);
  
  // SPI initialisieren für das Display
  SPI.begin(PIN_CLK, -1, PIN_DIN, PIN_CS);
  
  // Display initialisieren
  display.init(115200, true, 20, false);
  display.setRotation(0); 
  display.setTextWrap(false);

  // A0-Pin für Batterie-Überwachung konfigurieren
  pinMode(A0, INPUT);
  
  // Rotary-Encoder-Pins konfigurieren
  pinMode(ROTARY_CLK, INPUT_PULLUP);
  pinMode(ROTARY_DT, INPUT_PULLUP);
  pinMode(ROTARY_SW, INPUT_PULLUP);

  // Initialen Encoder-Zustand lesen
  lastEncoded = (digitalRead(ROTARY_CLK) << 1) | digitalRead(ROTARY_DT);
  
  // RTC GPIO für Wakeup konfigurieren
  rtc_gpio_deinit((gpio_num_t)ROTARY_SW);
  rtc_gpio_init((gpio_num_t)ROTARY_SW);
  rtc_gpio_set_direction((gpio_num_t)ROTARY_SW, RTC_GPIO_MODE_INPUT_ONLY);
  rtc_gpio_pullup_en((gpio_num_t)ROTARY_SW);
  rtc_gpio_hold_dis((gpio_num_t)ROTARY_SW);
  
  // Interrupts für Rotary Encoder einrichten
  attachInterrupt(digitalPinToInterrupt(ROTARY_CLK), handleEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ROTARY_DT), handleEncoder, CHANGE);

  // Button-Handler einrichten
  button.attachClick(handleButtonClick);
  button.attachLongPressStart(handleButtonLongPress);
  
  // Screen Manager erstellen (OHNE DFPlayer-Initialisierung im Konstruktor)
  screenManager = new ScreenManager(&display);
  
  // *** WICHTIG: DFPlayer NACH ScreenManager-Erstellung initialisieren ***
  // Das ist der Schlüssel - genau wie im funktionierenden Testprogramm
  Serial.println("Now initializing DFPlayer...");
  screenManager->initDFPlayer();

  // Erste Batteriemessung erzwingen
  screenManager->checkBattery();
  
  // Screens erstellen und registrieren
  screenManager->registerScreen(SCREEN_SLEEP, new SleepScreen(screenManager));
  screenManager->registerScreen(SCREEN_WAKEUP, new WakeupScreen(screenManager));
  screenManager->registerScreen(SCREEN_TIMER_SETTING, new TimerSettingScreen(screenManager));
  screenManager->registerScreen(SCREEN_TIMER_RUNNING, new TimerRunningScreen(screenManager));
  screenManager->registerScreen(SCREEN_SETTINGS, new SettingsScreen(screenManager));
  
  // Anfangsscreen basierend auf Wakeup-Status wählen
  if (isWakeUp) {
    Serial.println("Waking up from sleep mode");
    screenManager->wakeUp();
  } else {
    Serial.println("Normal startup - going to sleep screen");
    screenManager->switchToScreen(SCREEN_SLEEP);
    screenManager->setNeedsRedraw(true);
    screenManager->drawCurrentScreen();
  }
  
  screenManager->drawCurrentScreen();
  
  Serial.println("Setup completed");
  
  // *** TEST: Einen Testsound abspielen um zu prüfen, ob DFPlayer funktioniert ***
  if (screenManager->isDFPlayerInitialized()) {
    Serial.println("Testing DFPlayer with sound #1...");
    delay(1000); // Kurz warten
    screenManager->playSound(SOUND_CLICK); // Testsound abspielen
  }
}

void loop() {
  // Button-Zustand aktualisieren
  button.tick();

  // Sound-Status prüfen - WICHTIG: Vor allen anderen Aktionen
  screenManager->checkSoundStatus();
  
  // Rotary Encoder-Änderungen verarbeiten
  if (rotaryChange) {
    if (rotaryDirection) {
      screenManager->onRotaryClockwise();
    } else {
      screenManager->onRotaryCounterClockwise();
    }
    rotaryChange = false;
    screenManager->drawCurrentScreen();
  }

  // Batteriestatus prüfen
  screenManager->checkBattery();
  
  // Aktuellen Screen aktualisieren
  screenManager->updateCurrentScreen();
  screenManager->drawCurrentScreen();
  
  // Inaktivität prüfen
  screenManager->checkInactivity();
  
  // Kurze Pause
  delay(5);
}

// Button-Event-Handler
void handleButtonClick() {
  // Spezialfall für Timer-Start
  if (screenManager->getCurrentScreenType() == SCREEN_TIMER_SETTING) {
    TimerSettingScreen* settingScreen = (TimerSettingScreen*)screenManager->getScreenByType(SCREEN_TIMER_SETTING);
    TimerRunningScreen* runningScreen = (TimerRunningScreen*)screenManager->getScreenByType(SCREEN_TIMER_RUNNING);
    
    if (settingScreen && runningScreen) {
      int minutes = settingScreen->getMinutes();
      int intervalle = settingScreen->getIntervalle();
      
      runningScreen->setupTimer(minutes, intervalle);
      screenManager->setSavedTimerMinutes(minutes);
    }
  }

  screenManager->onButtonClick();
  screenManager->drawCurrentScreen();
}

void handleButtonLongPress() {
  screenManager->onButtonLongPress();
  screenManager->drawCurrentScreen();
}