#ifndef CONFIG_H
#define CONFIG_H

// ePaper Display configuration
#define GxEPD2_DRIVER_CLASS GxEPD2_270_GDEY027T91
#define PIN_BUSY 23  // GPIO23
#define PIN_RST  22  // GPIO22
#define PIN_DC   21  // GPIO21
#define PIN_CS   20  // GPIO20
#define PIN_CLK  19  // GPIO19 (SCK)
#define PIN_DIN  18  // GPIO18 (MOSI)

// Pins for EC11 Rotary Encoder 
#define ROTARY_CLK 4  // GPIO4
#define ROTARY_DT  1  // GPIO1
#define ROTARY_SW  2  // GPIO2

// Pins for DFPlayer Mini
#define DFPLAYER_TX 16  // ESP32 TX Pin (connected to RX on DFPlayer)
#define DFPLAYER_RX 17  // ESP32 RX Pin (connected to TX on DFPlayer)

// Pin for Battery Measurement
#define BATTERY_PIN 0

// Screen IDs
enum ScreenType {
  SCREEN_SLEEP,
  SCREEN_WAKEUP,
  SCREEN_TIMER_SETTING,
  SCREEN_TIMER_RUNNING,
  SCREEN_SETTINGS,
  SCREEN_COUNT
};

// Display dimensions
#define DISPLAY_WIDTH 176
#define DISPLAY_HEIGHT 264

// Sound definitions
#define SOUND_AWAKE 1
#define SOUND_CANCEL 2
#define SOUND_PAUSE 3
#define SOUND_INTERVALL 4
#define SOUND_SUCCESS 5
#define SOUND_CLICK 6
#define SOUND_ASLEEP 7

// Volume Settings
#define MAX_SOUND_DURATION 2000 // 2 seconds
#define MAX_VOLUME_LEVEL 9
const int VOLUME_MAPPING[] = {0, 5, 8, 11, 14, 17, 20, 23, 26, 30};

// Sleep Mode
#define INACTIVITY_TIMEOUT 30000 // 30 seconds

#endif // CONFIG_H