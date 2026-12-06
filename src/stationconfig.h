// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#if ! (__REX_STATIONCONFIG_H)
#define __REX_STATIONCONFIG_H // Version 1 of station Config
/*
 * File will be included from rex.h , for more visibility on main config options in rex.h
 * please comment any changes here ;), 05/2022 Rex
 */
//#include "rex.h"
// #include <Arduino.h>

#if not defined BUILD_SYS
#error Build_Sys in REX.h definieren
#endif
// HARDWARE default switches to active / deactivate device support in Hardware
// these switches must defined to add hardware support for some device to the project
// they can defined individual to any project , watch the hardware defines then
// SOME ALSO DEFINED in REX.h ,
// Devices cant be used , also when later defined in software settings
// All Displays or other devices must be defined here in seperate Section for project
//
// #define HAS_SD 1      // SD 5CARD support
// define HAS_IR 1       // Ir Send/transmit
// #define HAS_GAME 1
// #define HAS_BLUETOOTH_SERIAL // Serial over Bluertooth
// #define HAS_1WIRE_STORE       //speicher 1wire Daten im LittleFS
// #define HAS_PCF8574   1
// #define HAS_PCF8574   1
// #define HAS_MCP23X17   1
//
#if BUILD_SYS == SYS_ESP32_C3
//#define Serial  &HardwareSerial(0)
#endif

#define TARGET_I2C_RELAISx8 8 // Slave Arduino Adress
////////////////////////////////
// change to unique number when using multiple Clients
#if BUILD_SYS == SYS_FEUCHTE_LICHT_OLD
#define I2C_ADC_DEVIVE_ID 8
#else
#define I2C_ADC_DEVIVE_ID 10
#endif
///////////////////////////////////

#if BUILD_SYS == SYS_1RELAIS_HW622 || BUILD_SYS == SYS_4xRelais_ESP12F || BUILD_SYS == SYS_SONOFF_PIR || BUILD_SYS == SYS_ESP32_TFT4848C //|| BUILD_SYS == SYS_ESP32_C3
#define INACTIVE_STATE LOW
#define ACTIVE_STATE HIGH
#else
#define INACTIVE_STATE HIGH
#define ACTIVE_STATE LOW
#endif
#if BUILD_SYS == SYS_8266_CLOCK
#define USE_MHZ433 1
#else
#define USE_MHZ433 0
#endif
// TEST
// #define USE_I2C_ADC_CLIENT  1

#define FTP_SERVER 0  // Default ON  1
#define FILEBROWSER 0 // default 1
/////// DISPLAY and more
#if BUILD_SYS == SYS_TTGO_TDISPLAY
// #define eTFT_DEVICE eTDISPLAY
#define eTFT_DEVICE eTDISPLAY_114
#define ACTIVE_ADCS 0
#define FILEBROWSER 0
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_SOLARGARAGE
#define eTFT_DEVICE eTDISPLAY
#define ACTIVE_ADCS 1
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_TTGO_TS_TFT_144
#define eTFT_DEVICE eTFT144
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#define FILEBROWSER 1
#elif BUILD_SYS == SYS_8266_CLOCK
#define eTFT_DEVICE ili9341
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#define FILEBROWSER 0
#elif BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLARPUMPE
#define USE_I2C_ADC_CLIENT 0
#define eTFT_DEVICE ili9341
#define ACTIVE_ADCS 0
#elif BUILD_SYS == SYS_SOLAR2
#define USE_I2C_ADC_CLIENT 1
#define eTFT_DEVICE ili9341
#define ACTIVE_ADCS 8
#define FTP_SERVER 1
#elif BUILD_SYS == SYS_KC868_A16
#define USE_I2C_ADC_CLIENT 0
// #define eTFT_DEVICE    eSSD1306
#define eTFT_DEVICE NODISPLAY
#define ACTIVE_ADCS 8
#define FTP_SERVER 1
#define HAS_PCF8574 1
// #define HAS_PCF8574   1
// #define HAS_MCP23X17   1
#define USE_REGULAR_RELAIS 1 // Shut off Schütz Solar Sonderschaltung
#elif BUILD_SYS == SYS_KC868_A6
#define USE_I2C_ADC_CLIENT 0
// #define eTFT_DEVICE    eSSD1306
#define eTFT_DEVICE eSSD1306
#define ACTIVE_ADCS 0
#define FTP_SERVER 1
#define HAS_PCF8574 1
// #define HAS_PCF8574   1
// #define HAS_MCP23X17   1
#define USE_REGULAR_RELAIS 1 // Shut off Schütz Solar Sonderschaltung
#elif BUILD_SYS == SYS_8266_SENSOR
#define USE_I2C_ADC_CLIENT 0
#define eTFT_DEVICE NODISPLAY
#define ACTIVE_ADCS 0
#elif BUILD_SYS == SYS_P4_DEV
#define eTFT_DEVICE eST7789
//#define eTFT_DEVICE    ili9341
// #define eTFT_DEVICE eSSD1306
//  #define ACTIVE_ADCS  4
//  #define eTFT_DEVICE    NODISPLAY      // Default NO Display
#define ACTIVE_ADCS 0
#define FTP_SERVER 1
#define USE_I2C_ADC_CLIENT 0
#define USE_HTTPS 0
#define USB_HOST 1
#elif BUILD_SYS == SYS_ESP32p4MipiLCD
#define eTFT_DEVICE eJC4880
// #define eTFT_DEVICE eSSD1306
//  #define ACTIVE_ADCS  4
//  #define eTFT_DEVICE    NODISPLAY      // Default NO Display
#define ACTIVE_ADCS 0
#define FTP_SERVER 1
#define USE_I2C_ADC_CLIENT 0
#define USE_HTTPS 0
#define USB_HOST 0
#define OLED_CONSOLE 0
#elif BUILD_SYS == SYS_TEST
#define eTFT_DEVICE ili9341
// #define eTFT_DEVICE eSSD1306
//  #define ACTIVE_ADCS  4
//  #define eTFT_DEVICE    NODISPLAY      // Default NO Display
#define ACTIVE_ADCS 0
#define FTP_SERVER 1
#define USE_I2C_ADC_CLIENT 0
#define USE_HTTPS 0
#define USB_HOST 0
#define OLED_CONSOLE 0
#elif BUILD_SYS == SYS_ESP32_TFT2424C
#define eTFT_DEVICE eGC9A01
#define FTP_SERVER 1
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_ESP32_TFT4848C
#define eTFT_DEVICE eTFT480
#define USE_TOUCH 1
#define FTP_SERVER 1
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#define USE_HTTPS 0
#elif BUILD_SYS == SYS_ESP32_EYES
#define eTFT_DEVICE eTFTEYES
#define FTP_SERVER 1
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_ESP32_TFT8048C
#define eTFT_DEVICE eTFT430
#define FTP_SERVER 1
#define FILEBROWSER 1
#define HAS_1WIRE_STORE 1
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#define USE_HTTPS 0
#elif BUILD_SYS == SYS_ESP32S3_GMT020
#define eTFT_DEVICE eGMT020
#define FTP_SERVER 1
#define FILEBROWSER 1
#define HAS_1WIRE_STORE 0
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_ESP32_TFT4880C
#define eTFT_DEVICE eTFT700
#define FTP_SERVER 1
#define FILEBROWSER 1
#define HAS_1WIRE_STORE 0
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#define USE_NO_I2C 1
#define USE_HTTPS 0
// #define USB_HOST     1  // Pin conflict , not working
#elif STATIONTYP == ESP32_2432S028
#define eTFT_DEVICE ili9341 // Version V1&V2 & V3 , settings tft_device.h
// #define eTFT_DEVICE    eST7789  // Version V3
#define FTP_SERVER 1
#define FILEBROWSER 1
// #define ACTIVE_ADCS  4
// #define eTFT_DEVICE    eSSD1306      // Default NO Display
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_ESP32_TFT3248R
#define eTFT_DEVICE eTFT350
#define FTP_SERVER 1
#define ACTIVE_ADCS 0
#define FILEBROWSER 1
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_SONOFF_PIR
#define eTFT_DEVICE NODISPLAY // Default NO Display
#define ACTIVE_ADCS 0
#define FTP_SERVER 0
#elif BUILD_SYS == SYS_4xRelais_ESP12F
#define eTFT_DEVICE NODISPLAY // Default NO Display
#define ACTIVE_ADCS 0
#elif BUILD_SYS == SYS_PAPA_AQUA || BUILD_SYS == SYS_FEUCHTE_LICHT_OLD || BUILD_SYS == SYS_FEUCHTE_LICHT
#define eTFT_DEVICE eSSD1306 // Default NO Display
#define ACTIVE_ADCS 4
#define USE_INTERN_ADC
#define USE_I2C_ADC_CLIENT 0
// #define eTFT_DEVICE eSSD1306      // Default I2C Oled
// #define ACTIVE_ADCS  0
#elif BUILD_SYS == SYS_CAM
#define eTFT_DEVICE NODISPLAY // Default NO Display
#define FTP_SERVER 0
#define ACTIVE_ADCS 0
// #define eTFT_DEVICE eSSD1306      // Default I2C Oled
// #define ACTIVE_ADCS  0
#elif BUILD_SYS == SYS_ESP32_C3
#define eTFT_DEVICE eC3OLED // Mini OLED Not handled by LVGL or other OLED driver, use U8G2 for that
#define FTP_SERVER 0
#define ACTIVE_ADCS 0
#define USE_HTTPS 0
// #define eTFT_DEVICE eSSD1306      // Default I2C Oled
// #define ACTIVE_ADCS  0
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_WT99P4C5_C5
#define eTFT_DEVICE NODISPLAY // Mini OLED Not handled by LVGL or other OLED driver, use U8G2 for that
#define FTP_SERVER 1
#define ACTIVE_ADCS 0
#define USE_HTTPS 0
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_KELLERTUER
#define eTFT_DEVICE NODISPLAY // Mini OLED Not handled by LVGL or other OLED driver, use U8G2 for that
#define FTP_SERVER 1
#define ACTIVE_ADCS 0
#define USE_HTTPS 1
#define USE_I2C_ADC_CLIENT 0
#elif BUILD_SYS == SYS_WEBRADIO
#define eTFT_DEVICE eI2C_REMOTE_TFT // Remote Display via I2C
#define FTP_SERVER 1
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
// #define eTFT_DEVICE eSSD1306      // Default I2C Oled
// #define ACTIVE_ADCS  0
#else
#define eTFT_DEVICE NODISPLAY // Default NO Display
#define ACTIVE_ADCS 0
#define USE_I2C_ADC_CLIENT 0
#endif

//
//
//
// Set the DEFAULT PIN assignement to your hardware needs
// Set Port VALUE to 0xff to disable this function/device
// At multiport devices only the fist port must set to 0xff to disable the device
// see setup_variables() in setup_config file.
//
//
#if (!ESP8266)
#if !(A0)       // Define A Pin vor A0 on Esp32
#define A0 12
#endif
#endif

#define WITTY_LIGHT_SENSOR A0
#define WITTY_BUTTON 4
#define MAX_1WIRE_DEVICES 3
// System Config definitions
#define CONFIG_HAS_1WIRE 0 //  Last Bit , Use GPIO D2 , Default all uses 1Wire
#if BUILD_SYS == SYS_THERMY
#define CONFIG_1WIRE_DEFAULT_PORT 0 // Use GPIO 3
#elif BUILD_SYS == SYS_P4_DEV
#define CONFIG_1WIRE_DEFAULT_PORT 4 // Use GPIO 4 on ESp32P4
#elif BUILD_SYS == SYS_AOFO4ACUSB
#define CONFIG_1WIRE_DEFAULT_PORT 4 // Use GPIO 4 on ESp32
#elif BUILD_SYS == SYS_SOLAR
#define CONFIG_1WIRE_DEFAULT_PORT 14 // Use GPIO 14 on ESp32
#elif BUILD_SYS == SYS_TTGO_TDISPLAY
#define CONFIG_1WIRE_DEFAULT_PORT 27 // Use GPIO 14 on ESp32
#elif STATIONTYP == ESP32_2432S028
#define CONFIG_1WIRE_DEFAULT_PORT 0xff // AUS
#elif STATIONTYP == SYS_ESP32_TFT2432R
#define CONFIG_1WIRE_DEFAULT_PORT 4 // direct am Chip angelötet
#elif BUILD_SYS == SYS_1RELAIS_HW622
#define CONFIG_1WIRE_DEFAULT_PORT 13 // Use GPIO 5 on HW622
#elif BUILD_SYS == SYS_ESP32_TFT4848C
#define CONFIG_1WIRE_DEFAULT_PORT 0 // Works
#elif BUILD_SYS == SYS_KC868_A16
#define CONFIG_1WIRE_DEFAULT_PORT 14 // Works
#elif BUILD_SYS == SYS_ESP32_C3
#define CONFIG_1WIRE_DEFAULT_PORT 2 // Works
#elif BUILD_SYS == SYS_KC868_A6
#define CONFIG_1WIRE_DEFAULT_PORT 14 // Works
#elif defined ARDUINO_ARCH_ESP8266
#define CONFIG_1WIRE_DEFAULT_PORT 2 // Use GPIO D2
#else
#define CONFIG_1WIRE_DEFAULT_PORT 0xff // Use GPIO 17 on TTGO
#endif
extern byte onewire_port;

#define CONFIG_HAS_MOTOR 1                 // Use GPIO 12 & 14 & A0
#define CONFIG_HAS_VENTIL CONFIG_HAS_MOTOR // Alias for ventilmotor
#define CONFIG_MOTOR_DEFAULT_PORT1 12      // Use GPIO 12 & 14 & A0
#define CONFIG_MOTOR_DEFAULT_PORT2 14      // Use GPIO 12 & 14 & A0
#define CONFIG_MOTOR_CURRENT_CONTROL A0    // Use GPIO 12 & 14 & A0
extern byte motor_port1, motor_port2, motor_controll;

///// SCREEN / Display definitions
#define CONFIG_HAS_SCREEN 2 //
#define DUB_FAKTOR 2        // Teil von TFT , define HTML Screen multiplikator
// change to Stationtyp
#if BUILD_SYS == SYS_8266_SENSOR   // TTGO T10 ESP32 mit 3 Buttons
#define CONFIG_TFT_DEFAULT_MOSI 12 // MOSI
#define CONFIG_TFT_DEFAULT_MISO 13 // MISO -> BL
#define CONFIG_TFT_DEFAULT_SCLK 14 // SCLK
#define CONFIG_TFT_DEFAULT_CS 15   // CS
#define CONFIG_TFT_DEFAULT_DC 16   // DC
#define CONFIG_TFT_DEFAULT_RST -1  // RST
#define TFT_WIDTH 160
#define TFT_HEIGHT 128
#define TFT_BL 13                         // TFT BL
#elif STATIONTYP == ESP32_TTGO_TS_TFT_144 // TTGO T10 ESP32 mit 3 Buttons
#define CONFIG_TFT_DEFAULT_MOSI 23        // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1        // MISO
#define CONFIG_TFT_DEFAULT_SCLK 5         // SCLK
#define CONFIG_TFT_DEFAULT_CS 16          // CS
#define CONFIG_TFT_DEFAULT_DC 17          // DC
#define CONFIG_TFT_DEFAULT_RST -1         // RST,
#define TFT_BL 27                         // TFT BL
#define TFT_WIDTH 160
#define TFT_HEIGHT 160
#elif STATIONTYP == ESP32_TTGO_TDISPLAY // TTGO TDISPLAY mit 2 Buttons
#define CONFIG_TFT_DEFAULT_MOSI 19      // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1      // MISO
#define CONFIG_TFT_DEFAULT_SCLK 18      // SCLK
#define CONFIG_TFT_DEFAULT_CS 5         // CS
#define CONFIG_TFT_DEFAULT_DC 16        // DC
#define CONFIG_TFT_DEFAULT_RST 23       // RST,
#define TFT_BL 4                        // TFT BL
#define TFT_WIDTH 135
#define TFT_HEIGHT 240
#elif STATIONTYP == ESP32_2432S028
#define CONFIG_TFT_DEFAULT_MOSI 13 // MOSI
#define CONFIG_TFT_DEFAULT_MISO 12 // MISO
#define CONFIG_TFT_DEFAULT_SCLK 14 // SCLK
#define CONFIG_TFT_DEFAULT_CS 15   // CS
#define CONFIG_TFT_DEFAULT_DC 2    // DC
#define CONFIG_TFT_DEFAULT_RST -1  // RST,
#define TFT_BL 21                  // TFT BL
#define TFT_WIDTH 240
#define TFT_HEIGHT 320
#elif STATIONTYP == ESP32_EYES     // an ESP32-DEV , check this part
#define CONFIG_TFT_DEFAULT_MOSI 23 // MOSI
#define CONFIG_TFT_DEFAULT_MISO 19 // MISO
#define CONFIG_TFT_DEFAULT_SCLK 18 // SCLK
#define CONFIG_TFT_DEFAULT_CS 22   // CS
#define CONFIG_TFT_DEFAULT_DC 2    // DC
#define CONFIG_TFT_DEFAULT_RST 4   // RST,
#define TFT_BL -1                  // TFT BL
#define TFT_WIDTH 128
#define TFT_HEIGHT 128
#elif STATIONTYP == ESP32S3_GMT020 && !defined CONFIG_IDF_TARGET_ESP32S3 // an ESP32-DEV , check this part
#define CONFIG_TFT_DEFAULT_MOSI 23                                       // MOSI
#define CONFIG_TFT_DEFAULT_MISO 19                                       // MISO
#define CONFIG_TFT_DEFAULT_SCLK 18                                       // SCLK
#define CONFIG_TFT_DEFAULT_CS 5                                          // CS
#define CONFIG_TFT_DEFAULT_DC 22                                         // DC
#define CONFIG_TFT_DEFAULT_RST 21                                        // RST,
#define TFT_BL -1                                                        // TFT BL
#define TFT_WIDTH 240
#define TFT_HEIGHT 320
#elif STATIONTYP == ESP32S3_GMT020 // an ESP32-S3
#define CONFIG_TFT_DEFAULT_MOSI 11 // MOSI
#define CONFIG_TFT_DEFAULT_MISO 13 // MISO
#define CONFIG_TFT_DEFAULT_SCLK 12 // SCLK
#define CONFIG_TFT_DEFAULT_CS 10   // CS
#define CONFIG_TFT_DEFAULT_DC 4    // DC
#define CONFIG_TFT_DEFAULT_RST 5   // RST,
#define TFT_BL -1                  // TFT BL
#define TFT_WIDTH 240
#define TFT_HEIGHT 320
#elif STATIONTYP == ESP32_8048S043C || STATIONTYP == ESP32_8048S070C // Direct connected
#define CONFIG_TFT_DEFAULT_MOSI -1                                   // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1                                   // MISO
#define CONFIG_TFT_DEFAULT_SCLK -1                                   // SCLK
#define CONFIG_TFT_DEFAULT_CS -1                                     // CS
#define CONFIG_TFT_DEFAULT_DC -1                                     // DC
#define CONFIG_TFT_DEFAULT_RST -1                                    // RST, Fake , auf Miso
#define TFT_BL -1                                                    // TFT BL
#define TFT_WIDTH 800
#define TFT_HEIGHT 480
#elif STATIONTYP == ESP32_4848X040C // Direct connecte
#define CONFIG_TFT_DEFAULT_MOSI -1  // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1  // MISO
#define CONFIG_TFT_DEFAULT_SCLK -1  // SCLK
#define CONFIG_TFT_DEFAULT_CS -1    // CS
#define CONFIG_TFT_DEFAULT_DC -1    // DC
#define CONFIG_TFT_DEFAULT_RST -1   // RST, Fake , auf Miso
#define TFT_BL -1                   // TFT BL
#define TFT_WIDTH 480
#define TFT_HEIGHT 480
#elif STATIONTYP == ESP32_DEV_KITV2 // I2C Remote TFT
#define CONFIG_TFT_DEFAULT_MOSI -1  // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1  // MISO
#define CONFIG_TFT_DEFAULT_SCLK -1  // SCLK
#define CONFIG_TFT_DEFAULT_CS -1    // CS
#define CONFIG_TFT_DEFAULT_DC -1    // DC
#define CONFIG_TFT_DEFAULT_RST -1   // RST, Fake , auf Miso
#define TFT_BL -1                   // TFT BL
#define TFT_WIDTH 240
#define TFT_HEIGHT 400
#define DUB_FAKTOR 1 // Spezial DUB
#elif STATIONTYP == ESP32_2424S012C
#define CONFIG_TFT_DEFAULT_MOSI 7  // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1 // MISO
#define CONFIG_TFT_DEFAULT_SCLK 6  // SCLK
#define CONFIG_TFT_DEFAULT_CS 10   // CS
#define CONFIG_TFT_DEFAULT_DC 2    // DC
#define CONFIG_TFT_DEFAULT_RST -1  // RST,
#define TFT_BL 3                   // TFT BL
#define TFT_WIDTH 240
#define TFT_HEIGHT 240
#elif STATIONTYP == ESP32_3248S035R
#define CONFIG_TFT_DEFAULT_MOSI 13 // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1 // MISO
#define CONFIG_TFT_DEFAULT_SCLK 14 // SCLK
#define CONFIG_TFT_DEFAULT_CS 15   // CS
#define CONFIG_TFT_DEFAULT_DC 2    // DC
#define CONFIG_TFT_DEFAULT_RST 12  // RST,
#define TFT_WIDTH 320
#define TFT_HEIGHT 480
#define TFT_BL
#elif BUILD_SYS == SYS_P4_DEV
#define CONFIG_TFT_DEFAULT_MOSI 4 // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1 // MISO
#define CONFIG_TFT_DEFAULT_SCLK 5 // SCLK
#define CONFIG_TFT_DEFAULT_CS 2   // CS
#define CONFIG_TFT_DEFAULT_DC 32   // DC
#define CONFIG_TFT_DEFAULT_RST 33  // RST,
#define TFT_WIDTH 240
#define TFT_HEIGHT 320
#define TFT_BL -1 // Backlight
#define BSP_LCD_H_RES                       (800)
#define BSP_LCD_V_RES                       (1280)
#elif ARDUINO_ARCH_ESP8266
#define CONFIG_TFT_DEFAULT_MOSI 12 // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1 // 13      // MISO
#define CONFIG_TFT_DEFAULT_SCLK 14 // SCLK
#define CONFIG_TFT_DEFAULT_CS 15   // CS
#define CONFIG_TFT_DEFAULT_DC 16   // DC
#define CONFIG_TFT_DEFAULT_RST 5   // RST
#define TFT_WIDTH 320
#define TFT_HEIGHT 240
#define TFT_BL -1                  // Backlight
#else                              // setting für alte ILI9431 , tested mit altem Solar 12-2025
#define CONFIG_TFT_DEFAULT_MOSI 26 // MOSI
#define CONFIG_TFT_DEFAULT_MISO -1 // MISO
#define CONFIG_TFT_DEFAULT_SCLK 27 // SCLK
#define CONFIG_TFT_DEFAULT_CS 2   // CS
#define CONFIG_TFT_DEFAULT_DC 32   // DC
#define CONFIG_TFT_DEFAULT_RST 33  // RST,
#define TFT_WIDTH 240
#define TFT_HEIGHT 320
#define TFT_BL -1
#endif
/*#else   //ESP32 , Solar etc
#define CONFIG_TFT_DEFAULT_MOSI    23      // MOSI
#define CONFIG_TFT_DEFAULT_MISO    19      // MISO
#define CONFIG_TFT_DEFAULT_SCLK    18       // SCLK
#define CONFIG_TFT_DEFAULT_CS      26       // CS
#define CONFIG_TFT_DEFAULT_DC      25       // DC
#define CONFIG_TFT_DEFAULT_RST     27       // RST,
#endif*/
extern byte tft_mosi, tft_miso, tft_sclk, tft_cs, tft_dc, tft_rst, touch_cs, touch_irq;

/////// OLED I2C Displays

#if BUILD_SYS == SYS_FEUCHTE_LICHT_OLD
#define CONFIG_OLED_I2C_SDA 4 // default is 5 , 12 for Atmega/esp Combi Board
#define CONFIG_OLED_I2C_SCL 5
#define CONFIG_OLED_ADDRESS 0x3c
#elif BUILD_SYS == SYS_FEUCHTE_LICHT
#define CONFIG_OLED_I2C_SDA 5 // default is 5 , 12 for Atmega/esp Combi Board
#define CONFIG_OLED_I2C_SCL 4
#define CONFIG_OLED_ADDRESS 0x3c
#elif BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_INFO // ESP32
#define CONFIG_OLED_I2C_SDA 22                        // default is 5 , 12 for Atmega/esp Combi Board
#define CONFIG_OLED_I2C_SCL 21
#elif BUILD_SYS == SYS_KC868_A16 // ESP32
#define CONFIG_OLED_I2C_SDA 4    // default is 5 , 12 for Atmega/esp Combi Board
#define CONFIG_OLED_I2C_SCL 5
#elif BUILD_SYS == SYS_KC868_A6 // ESP32
#define CONFIG_OLED_I2C_SDA 4   // default is 5 , 12 for Atmega/esp Combi Board
#define CONFIG_OLED_I2C_SCL 15
#elif BUILD_SYS == SYS_SOLAR2  // ESP32
#define CONFIG_OLED_I2C_SDA 22 // default is 5 , 12 for Atmega/esp Combi Board
#define CONFIG_OLED_I2C_SCL 27
#elif BUILD_SYS == SYS_ETH01
#define CONFIG_OLED_I2C_SDA 14 // default is 5 , 12 for Atmega/esp Combi Board
#define CONFIG_OLED_I2C_SCL 15
#elif BUILD_SYS == SYS_ESP32_TFT4880C
#define CONFIG_OLED_I2C_SDA 18 // default is 5 , 12 for Atmega/esp Combi Board
#define CONFIG_OLED_I2C_SCL 17
#elif BUILD_SYS == SYS_P4_DEV
#define CONFIG_OLED_I2C_SDA 7
#define CONFIG_OLED_I2C_SCL 8
#elif BUILD_SYS == SYS_TEST
#define CONFIG_OLED_I2C_SDA 6
#define CONFIG_OLED_I2C_SCL 7
#elif STATIONTYP == ESP32_C3
#define CONFIG_OLED_I2C_SDA 5
#define CONFIG_OLED_I2C_SCL 6
#elif BUILD_SYS == SYS_PAPA_AQUA
#define CONFIG_OLED_I2C_SDA 5 // default is 5 , 12 for Atmega/esp Combi Board, 21 for some esp32
#define CONFIG_OLED_I2C_SCL 4 // 4 or 22
#define CONFIG_OLED_ADDRESS 0x3c
#define TFT_WIDTH 128
#define TFT_HEIGHT 64
#define TFT_BL -1
#elif ARDUINO_ARCH_ESP8266
#define CONFIG_OLED_I2C_SDA 5 // default is 5 , 12 for Atmega/esp Combi Board, 21 for some esp32
#define CONFIG_OLED_I2C_SCL 4 // 4 or 22
#define CONFIG_OLED_ADDRESS 0x3c
#elif ARDUINO_ARCH_ESP32
#define CONFIG_OLED_I2C_SDA 21 // default is 5 , 12 for Atmega/esp Combi Board, 21 for some esp32
#define CONFIG_OLED_I2C_SCL 22 // 4 or 22
#endif
#if not defined CONFIG_OLED_ADDRESS
#define CONFIG_OLED_ADDRESS 0x3c
// #define CONFIG_OLED_ADDRESS   0x3d  // Alternative ADDRESS
#endif
extern int oled_sda, oled_scl, oled_addr;

#define CONFIG_HAS_RELAIS1_1 3 //
#if BUILD_SYS == SYS_ROLLOWOHN
#define CONFIG_RELAIS1_1_DEFAULT_PORT 4 // USE GPIO 4 or 10 by default , Rollo uses GPIO 4 / Feuchte_licht 14
#elif BUILD_SYS == SYS_4xRelais_ESP12F
#define CONFIG_RELAIS1_1_DEFAULT_PORT 16 // 4x Relais Karte mit netzteil
#elif BUILD_SYS == SYS_FEUCHTE_LICHT_OLD
#define CONFIG_RELAIS1_1_DEFAULT_PORT 14 // USE GPIO 4 or 10 by default , Rollo uses GPIO 4 / Feuchte_licht 14
#elif BUILD_SYS == SYS_PIRx3_WOHN
#define CONFIG_RELAIS1_1_DEFAULT_PORT 4
#elif BUILD_SYS == SYS_ROLLO_KOMBI
#define CONFIG_RELAIS1_1_DEFAULT_PORT 4
#elif BUILD_SYS == SYS_STELLMOTOR_ROLLOKOMBI
#define CONFIG_RELAIS1_1_DEFAULT_PORT 4
#elif BUILD_SYS == SYS_STELLMOTOR
#define CONFIG_RELAIS1_1_DEFAULT_PORT 4
#elif BUILD_SYS == SYS_1RELAIS_HW622
#define CONFIG_RELAIS1_1_DEFAULT_PORT 4
#elif BUILD_SYS == SYS_ESP32_C3
#define CONFIG_RELAIS1_1_DEFAULT_PORT 4
#elif BUILD_SYS == SYS_ESP32_TFT4848C
#define CONFIG_RELAIS1_1_DEFAULT_PORT 40
#elif BUILD_SYS == SYS_SONOFF_PIR
#define CONFIG_RELAIS1_1_DEFAULT_PORT 12
/*
 * GPIO00 - BUTTON
GPIO12 - RELAY
GPIO13 - LED1
 */
#else
#define CONFIG_RELAIS1_1_DEFAULT_PORT 14 // USE GPIO 4 or 10 by default , Rollo uses GPIO 4 / Feuchte_licht 14
#endif

#define CONFIG_HAS_RELAIS1_2 7 // USE GPIO 4 and 5  by defualt
#if BUILD_SYS == SYS_ROLLOWOHN
#define CONFIG_RELAIS1_2_DEFAULT_PORT 5 // USE GPIO 4 and 5/13  by defualt, Rollo uses GPIO 5 / Feuchte_licht 13
#elif BUILD_SYS == SYS_4xRelais_ESP12F
#define CONFIG_RELAIS1_2_DEFAULT_PORT 14 // 4x Relais Karte mit netzteil
#elif BUILD_SYS == SYS_FEUCHTE_LICHT_OLD
#define CONFIG_RELAIS1_2_DEFAULT_PORT 13 // USE GPIO 4 and 5/13  by defualt, Rollo uses GPIO 5 / Feuchte_licht 13
#elif BUILD_SYS == SYS_ROLLO_KOMBI
#define CONFIG_RELAIS1_2_DEFAULT_PORT 13 // USE GPIO 4 and 5/13  by defualt, Rollo uses GPIO 5 / Feuchte_licht 13
#elif BUILD_SYS == SYS_KELLERTUER
#define CONFIG_RELAIS1_2_DEFAULT_PORT 3 // USE GPIO 4 and 5/13  by defualt, Rollo uses GPIO 5 / Feuchte_licht 13
#elif BUILD_SYS == SYS_ESP32_C3
#define CONFIG_RELAIS1_2_DEFAULT_PORT 5
#elif BUILD_SYS == SYS_ESP32_TFT4848C
#define CONFIG_RELAIS1_2_DEFAULT_PORT 2
#else
#define CONFIG_RELAIS1_2_DEFAULT_PORT 13 // USE GPIO 4 and 5/13  by defualt, Rollo uses GPIO 5 / Feuchte_licht 13
#endif

#define CONFIG_HAS_433_TX 4          //  Use GPIO 4
#define CONFIG_HAS_433 4             //  Use GPIO 4
#define CONFIG_433_TX_DEFAULT_PORT 4 //  Use GPIO 4
extern byte tx433_port;

#define CONFIG_HAS_433_RX 5           //  Use GPIO 5 or 10 with TFT
#define CONFIG_433_RX_DEFAULT_PORT 10 //  Use GPIO 5 or 10 with TFT
extern byte rx433_port;

#define CONFIG_HAS_SWITCH 6 //  Use GPIO 5 or 14
#if BUILD_SYS == SYS_1RELAIS_HW622
#define CONFIG_SWITCH_DEFAULT_PORT 14 //  Use GPIO 5 or 14
#elif BUILD_SYS == SYS_KELLERTUER
#define CONFIG_SWITCH_DEFAULT_PORT 4 //  Use GPIO 5 or 14
#elif BUILD_SYS == SYS_4xRelais_ESP12F
#define CONFIG_SWITCH_DEFAULT_PORT 15 //  Use GPIO 5 or 14
#elif BUILD_SYS == SYS_ESP32_C3_DONTUSE
#define CONFIG_SWITCH_DEFAULT_PORT 3 //  Use GPIO 5 or 14
#else
#define CONFIG_SWITCH_DEFAULT_PORT 5 //  Use GPIO 5 or 14
#endif
extern byte switch_port;

#define CONFIG_HAS_PIR 8 // Use GPIO 5 by default#
#if BUILD_SYS == SYS_KELLERTUER
#define CONFIG_PIR_DEFAULT_PORT 5 // Use GPIO 5 by default
#elif BUILD_SYS == SYS_SONOFF_PIR
#define CONFIG_PIR_DEFAULT_PORT 0 // Use GPIO 5 by default
#elif BUILD_SYS == SYS_ESP32_C3
#define CONFIG_PIR_DEFAULT_PORT 2 // Use GPIO 5 by default
#define PIR_Relais_state relais2_onoff
#define PIR_Relais sw_relais2_onoff
#else
#define CONFIG_PIR_DEFAULT_PORT 5 // Use GPIO 5 by default
#define PIR_Relais_state relais1_onoff
#define PIR_Relais sw_relais1_onoff
#endif

#define CONFIG_HAS_RGBLED 9 // use 12/13/15
#if BUILD_SYS == SYS_ESP32_TFT3248R || STATIONTYP == ESP32_2432S028
#define CONFIG_RGBLED_DEFAULT_PORT1 4  // use 12/13/15 Red
#define CONFIG_RGBLED_DEFAULT_PORT2 16 // use 12/13/15 Green
#define CONFIG_RGBLED_DEFAULT_PORT3 17 // use 12/13/15 Blue
#elif BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C
#define CONFIG_RGBLED_DEFAULT_PORT1 0 // use 12/13/15
#define CONFIG_RGBLED_DEFAULT_PORT2 0 // use 12/13/15
#define CONFIG_RGBLED_DEFAULT_PORT3 0 // use 12/13/15
#else
#define CONFIG_RGBLED_DEFAULT_PORT1 12 // use 12/13/15
#define CONFIG_RGBLED_DEFAULT_PORT2 13 // use 12/13/15
#define CONFIG_RGBLED_DEFAULT_PORT3 15 // use 12/13/15
#endif
#define RED_LED CONFIG_RGBLED_DEFAULT_PORT1
#define GREEN_LED CONFIG_RGBLED_DEFAULT_PORT2
#define BLUE_LED CONFIG_RGBLED_DEFAULT_PORT3
extern byte rgbled_port1, rgbled_port2, rgbled_port3;

#define CONFIG_HAS_SERVO 10          // USE GPIO 12
#define CONFIG_SERVO_DEFAULT_PORT 12 // USE GPIO 12
#define CONFIG_SERVO_MIN 0           // Servo MIn Set
#define CONFIG_SERVO_MAX 180         // Servo MAX set
#define CONFIG_SERVO_MID1 130        // Servo MAX set
#define CONFIG_SERVO_MID2 80         // Servo MAX set
extern byte servo_port;

#define CONFIG_HAS_BEEPER 11 // USE GPIO
#if BUILD_SYS == SYS_KELLERTUER
#define CONFIG_BEEPER_DEFAULT_PORT 21 // USE GPIO 0 for Wemos mini
#else
#define CONFIG_BEEPER_DEFAULT_PORT 2 // USE GPIO 0 for Wemos mini
#endif
extern byte beeper_port;

#define CONFIG_HAS_PIRx3 12         // Use GPIO 5 by default
#define CONFIG_PIR1_DEFAULT_PORT 5  // Use GPIO 5 by default
#define CONFIG_PIR2_DEFAULT_PORT 14 // Use GPIO 14 by default
#define CONFIG_PIR3_DEFAULT_PORT 16 // Use GPIO 16 by default

#define CONFIG_HAS_LIGHTSENSOR 13
#define CONFIG_LIGHT_SENSOR A0

#define CONFIG_HAS_SERIAL_CLIENT 14
#define CONFIG_SERIAL_CLIENT_BAUD 57600
#define CONFIG_SERIAL_CLIENT_RX RX
#define CONFIG_SERIAL_CLIENT_TX TX

#define CONFIG_HAS_MULTI_ADC 15 // Not working , Used Atmega328 client instead
#define CONFIG_ADC1_ON_PIN 12
#define CONFIG_ADC2_ON_PIN 13
#define CONFIG_ADC3_ON_PIN 15

#define OLD_CONFIG_HAS_SCREEN 16 // FREE

#define CONFIG_HAS_IRF520 17 // Mosfet
#define CONFIG_IRF520_PIN 12
#define IRF_OFF_V 1024
#define IRF_ON_V 0

#define CONFIG_HAS_GASSENSOR 18
#define CONFIG_GASSENSOR_PIN A0

#define CONFIG_HAS_I2C_CLIENT 19 // Atmel as I2C Client
#if BUILD_SYS == SYS_STM_SLAVE

#define CONFIG_I2C_CLIENT_SDA 4 // Select 5 by default or 12 for KOmbi Board
#define CONFIG_I2C_CLIENT_SCL 5
#else
#define CONFIG_I2C_CLIENT_SDA CONFIG_OLED_I2C_SDA // Select 5 by default or 12 for KOmbi Board
#define CONFIG_I2C_CLIENT_SCL CONFIG_OLED_I2C_SCL
#endif

#define CONFIG_HAS_STEPPER 20 // use 12/13/14/15
#define CONFIG_STEPPER_IN1 14
#define CONFIG_STEPPER_IN2 12
#define CONFIG_STEPPER_IN3 13
#define CONFIG_STEPPER_IN4 15
extern byte step_in1, step_in2, step_in3, step_in4;

#define CONFIG_HAS_RELAIS2_1 21 //
#if BUILD_SYS == SYS_STELLMOTOR_ROLLOKOMBI
#define CONFIG_RELAIS2_1_DEFAULT_PORT 12 // Stellmotor Heizung
#elif BUILD_SYS == SYS_4xRelais_ESP12F
#define CONFIG_RELAIS2_1_DEFAULT_PORT 12 // 4x Relais Karte mit netzteil
#elif BUILD_SYS == SYS_ESP32_TFT4848C
#define CONFIG_RELAIS2_1_DEFAULT_PORT 1
#else
#define CONFIG_RELAIS2_1_DEFAULT_PORT 4 //
#endif
extern byte relais2_1_port;

// TTGO TS TFT
#define CONFIG_HAS_SCREEN_144 22                //
#define CONFIG_TFT_144_DEFAULT_PORT_CS 16       //
#define CONFIG_TFT_144_DEFAULT_PORT_A0 17       //
#define CONFIG_TFT_144_DEFAULT_PORT_SDA 23      //
#define CONFIG_TFT_144_DEFAULT_PORT_SCK 5       //
#define CONFIG_TFT_144_DEFAULT_PORT_RESET 9     //
#define CONFIG_TFT_144_DEFAULT_PORT_RESET_ALT 4 // Alternative bei ESP32 DEV Kit mit 1,8 Zoll TFT
#define CONFIG_TFT_144_BUTTON_1 35
#define CONFIG_TFT_144_BUTTON_2 34
#define CONFIG_TFT_144_BUTTON_3 39

#define CONFIG_HAS_SCREEN_180 23 //

#define CONFIG_HAS_IKS01A1 24
#define CONFIG_I2C_IKS01A1_SDA CONFIG_I2C_CLIENT_SDA // Select 5 by default
#define CONFIG_I2C_IKS01A1_SCL CONFIG_I2C_CLIENT_SCL

#define CONFIG_HAS_MOTORSHIELD 25 // Avoid port conflict using this shield !!!
#define CONFIG_MOTOR_A 14
#define CONFIG_MOTOR_B 12
#define CONFIG_MOTOR_A_DIR 13
#define CONFIG_MOTOR_B_DIR 15

#define CONFIG_HAS_RELAIS2_2 26 // USE GPIO 4 and 5  by defualt
#if BUILD_SYS == SYS_4xRelais_ESP12F
#define CONFIG_RELAIS2_2_DEFAULT_PORT 13 // 4x Relais Karte mit netzteil
#else
#define CONFIG_RELAIS2_2_DEFAULT_PORT 5 //
#endif
extern byte relais2_2_port;

#define CONFIG_HAS_ALEXA 27
#define CONFIG_ALEXA_DEV1 "-" /// Feuchte_LICHT settings
#define CONFIG_ALEXA_DEV2 "-"

#define CONFIG_HAS_THERMY 28
#define CONFIG_THERMY_ROTARY_1 12
#if BUILD_SYS == SYS_ROLLO_KOMBI
#define CONFIG_THERMY_ROTARY_2 0
#else
#define CONFIG_THERMY_ROTARY_2 14
#endif

#define CONFIG_HAS_2BUTTON 29 // Typically Up/Down for Rollo, also buildin TTGO
#if BUILD_SYS == SYS_4xRelais_ESP12F
#define CONFIG_2BUTTON_B1 4 // 14
#define CONFIG_2BUTTON_B2 5 // 15
#elif BUILD_SYS == SYS_KC868_A16
#define CONFIG_2BUTTON_B1 36 // 14
#define CONFIG_2BUTTON_B2 34 // 15
#elif BUILD_SYS == SYS_KELLERTUER
#define CONFIG_2BUTTON_B1 18 // 14
#define CONFIG_2BUTTON_B2 19 // 15
#else                        // TTGO Tdisplay
#define CONFIG_2BUTTON_B1 35 // 14
#define CONFIG_2BUTTON_B2 0  // 15
#endif
extern int buttonx2_1_port, buttonx2_2_port;
#define CONFIG_HAS_SINGLE_ADC 30
#define CONFIG_SINGLE_ADC_PORT 34 // ESP32 TTGO

#define CONFIG_HAS_ANALOG_SWITCH 31
#define CONFIG_ANALOG_SWITCH_PORT A0

#define CONFIG_HAS_5BUTTONS 32 // Only for ESP32 , Buttons didnt work because electric miss behaviour of the device
#define CONFIG_5BUTTON1 32     // Use it to set LEISTE LEDS oand Power to ON
#define CONFIG_5BUTTON2 34
#define CONFIG_5BUTTON3 33
#define CONFIG_5BUTTON4 4
#define CONFIG_5BUTTON5 35

#define CONFIG_HAS_4RELAIS 33 // Sysaofo test
#define CONFIG_4RELAIS1 25    // 15
#define CONFIG_4RELAIS2 26    // 13
#define CONFIG_4RELAIS3 14    // 12
#define CONFIG_4RELAIS4 27    // 14
#define CONFIG_4RELAIS_LED1 17
#define CONFIG_4RELAIS_LED2 12
#define CONFIG_4RELAIS_USB 15

#define CONFIG_HAS_ROLLO 34 // Bit for handling different Alexa behaviour

#define CONFIG_HAS_PORTMANIPULATION 35 // FREE NOT USED

#if BUILD_SYS == SYS_FEUCHTE_LICHT_OLD
#define CONFIG_HAS_VOLTMETER 36 // ESP32 Solar , settings for ADC Mode 11   // MOD for Feuchte_Licht
#define CONFIG_VMETER_PORT A0
#define CONFIG_VMETER2_PORT 39
#define CONFIG_VMETER3_PORT 35
#define CONFIG_VU_5V 170 // Value at 5V , minimal accurate messare voltage
#define STEPS_IN_5V 150  // Steps per 5V above 5V
#define CONFIG_VU_STEP 0.033
#define CONFIG_BATLED1_PORT 16 // Dummy
#define CONFIG_BATLED2_PORT 16
#else
#define CONFIG_HAS_VOLTMETER 36 // ESP32 Solar , settings for ADC Mode 11   Not used anymore
#define CONFIG_VMETER_PORT A0
#define CONFIG_VMETER2_PORT 39
#define CONFIG_VMETER3_PORT 35
#define CONFIG_VU_5V 300 // Value at 5V , minimal accurate messare voltage
#define STEPS_IN_5V 320  // Steps per 5V above 5V
#define CONFIG_VU_STEP 0.0156
#define CONFIG_BATLED1_PORT 12
#define CONFIG_BATLED2_PORT 13
#endif

#define CONFIG_HAS_3BUTTON 37 // Typically Up/Down/ENTER for Menu
#define CONFIG_3BUTTON_B1 25
#define CONFIG_3BUTTON_B2 26
#define CONFIG_3BUTTON_B3 0

#define CONFIG_HAS_ADS1015 38

#define CONFIG_HAS_TOUCH 39 // Uses TFT SPI Pins
#if STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_ESP32_TFT3248R
#define CONFIG_TOUCH_IRQ 36
#define CONFIG_TOUCH_CS 33
#else
#define CONFIG_TOUCH_IRQ 4
#define CONFIG_TOUCH_CS 2
#endif

#define CONFIG_HAS_PCF8574 40
#define CONFIG_HAS_RELAISx8 41
#define CONFIG_HAS_I2C_RELAISx8 42
#define CONFIG_HAS_RELAISx16 43

#define CONFIG_HAS_EPEVER_RS485 44
#define CONFIG_MYSERIAL_PORT1 16
#define CONFIG_MYSERIAL_PORT2 17

#define CONFIG_HAS_CONTROL 45

#define CONFIG_REXOMATEN 46

#define CONFIG_HAS_HWCONFIG 47

#define CONFIG_HAS_FROSTWAECHTER 48

#define CONFIG_HAS_STELLMOTOR 49

#define CONFIG_HAS_TTGO_TDISPLAY 50 // Look at TFT_ESPI Source User Settings for proper settings

#define CONFIG_HAS_CLIENT_ADC 51
#define CONFIG_HAS_VOLTMETER12 52 // settings for ADC Mode 11

#define CONFIG_HAS_SDCARD 53
#if STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_ESP32_TFT3248R
#define SDCARD_SCLK 18 // ESP32_TFT
#define SDCARD_MISO 19 // ESP32_TFT
#define SDCARD_MOSI 23 // ESP32_TFT
#define SDCARD_CS 5    // ESP32_TFT
#elif BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C
#define SDCARD_SCLK 12
#define SDCARD_MISO 13
#define SDCARD_MOSI 11
#define SDCARD_CS 10
#elif BUILD_SYS == SYS_WEBRADIO
#define SDCARD_SCLK 14
#define SDCARD_MISO 2
#define SDCARD_MOSI 15
#define SDCARD_CS 13
#elif BUILD_SYS == SYS_P4_DEV // Use direct SD_MMC, SPI Pins nicht genutzt
#define SDCARD_SCLK 43
#define SDCARD_MISO 39
#define SDCARD_MOSI 44
#define SDCARD_CS 42
#define SD_POWER 46
#else
#define SDCARD_SCLK 18
#define SDCARD_MISO 19
#define SDCARD_MOSI 23
#define SDCARD_CS 5
#endif
/*
#define SD_SCK 12
#define SD_MISO 13
#define SD_MOSI 11
#define SD_CS 10
*/

#define CONFIG_HAS_IR 54
#if (STATIONTYP == ESP32_2432S028 && BUILD_SYS != SYS_SOLAR2)
#define IR_TRANSMITTER_LED 27 // IR LED
#define IR_RECEIVER_LED 22    // IR LED
#define HAS_IR 0
#elif BUILD_SYS == SYS_SOLAR2
#define IR_TRANSMITTER_LED 0xff // IR LED
#define IR_RECEIVER_LED 0xff    // IR LED
#define HAS_IR 0
#define PCF_SDA 22
#define PCF_SCL 27
#elif BUILD_SYS == SYS_KC868_A16
#define IR_TRANSMITTER_LED 0xff // IR LED
#define IR_RECEIVER_LED 0xff    // IR LED
#define HAS_IR 0
#define PCF_SDA 4
#define PCF_SCL 5
#elif BUILD_SYS == SYS_KC868_A6
#define IR_TRANSMITTER_LED 0xff // IR LED
#define IR_RECEIVER_LED 0xff    // IR LED
#define HAS_IR 0
#define PCF_SDA 4
#define PCF_SCL 15
#elif BUILD_SYS == SYS_SOLAR
#define IR_TRANSMITTER_LED 0xff // IR LED
#define IR_RECEIVER_LED 0xff    // IR LED
#define HAS_IR 0
#elif BUILD_SYS == SYS_ESP32_TFT3248R
#define IR_TRANSMITTER_LED 21 // IR LED
#define IR_RECEIVER_LED 22    // IR LED
#define HAS_IR 1
#elif BUILD_SYS == SYS_8266_SENSOR
#define IR_TRANSMITTER_LED 11 // IR LED
#define IR_RECEIVER_LED 10    // IR LED
#define HAS_IR 0
#else
#define IR_TRANSMITTER_LED 4 // IR LED
#define IR_RECEIVER_LED 5    // IR LED
#endif
extern byte ir_send_port, ir_recv;

#define CONFIG_HAS_SLEEP 55

#define CONFIG_HAS_ENS160 56
#if BUILD_SYS == SYS_ESP32_TFT2432R
#define ESN_SDA 22 // ESP32TFT Board 2432S028 usable
#define ESN_SCL 27
#elif BUILD_SYS == SYS_ESP32_TFT4880C
#define ESN_SDA 18 // ESP32TFT Board 2432S028 usable
#define ESN_SCL 17
#elif BUILD_SYS == SYS_TTGO_TDISPLAY
#define ESN_SDA 21 // ESP32TFT Board 2432S028 usable
#define ESN_SCL 22
#else
// use STDWIRE
// #define ESN_SDA 21 // ESP32TFT Board 2432S028 usable
// #define ESN_SCL 22

#endif
///// Problems read higher values , go to ext_station_config
/*#define HAS_SOLAR    57    // New für TFT mit I2C , Neu ab V2.2.0
#define CONFIG_HAS_PCF8575 58
#define CONFIG_HAS_MCP23X17 59
*/
#define LAST_CONFIG_AT_63 63 // 64 bIT ///////

/// EXTENDED Station Config , more Bits to set

///// Problems read higher values than 56, go to ext_station_config
#define HAS_SOLAR 0 // New für TFT mit I2C , Neu ab V2.2.0
#define CONFIG_HAS_PCF8575 1
#define CONFIG_HAS_MCP23X17 2
#define CONFIG_HAS_LAN 3
#define CONFIG_LAN_DHCP 4
#define CONFIG_USE_HTTPS 5
#define CONFIG_HAS_NRF24L01 6
#if defined ARDUINO_ARCH_ESP32S3
#define NRF_CE_PIN 9
#define NRF_CS_PIN 10
#elif BUILD_SYS == SYS_KC868_A6
#define NRF_CE_PIN 22
#define NRF_CS_PIN 5
#else
#define NRF_CE_PIN 17
#define NRF_CS_PIN 16
#endif

#define CONFIG_HAS_LTEMODUL 7
#define LTE_PEIN 14
#define LTE_RX 16
#define LTE_TX 17

#define CONFIG_HAS_SQLBASE 8

#define CONFIG_HAS_EXTERN_MQTT 9
#define CONFIG_HAS_LANGZEITMESSUNG 10
/*
#define CONFIG_HAS_GAMEPAD  9

#define CONFIG_HAS_BUTTON1  10
#define BUTTON1_PIN 25
#define CONFIG_HAS_BUTTON2  11
#define BUTTON2_PIN 26
#define CONFIG_HAS_BUTTON3  12
#define BUTTON3_PIN 27
#define CONFIG_HAS_BUTTON4  13
#define BUTTON4_PIN 14
#define CONFIG_HAS_BUTTON5  14
#define BUTTON5_PIN 0x2
#define CONFIG_HAS_BUTTON6  15
#define BUTTON6_PIN 0x2
*/
#define CONFIG_HAS_FINGERPRINTREADER    11   //Serial Fingerprintermodul FPM10A, uses Softserial
#if (BUILD_SYS == SYS_ESP32_C3)
#define FINGER_BAUDRATE  57600
#define FINGER_RX_PIN  20
#define FINGER_TX_PIN  21
#define FINGER_DETECT  8
#define FINGER_ACTIVATE  9
#else
#define FINGER_BAUDRATE  57600
#define FINGER_RX_PIN  12
#define FINGER_TX_PIN  13
#define FINGER_DETECT  11
#define FINGER_ACTIVATE  10
#endif

#define CONFIG_USE_NEOPIXEL     12
#define NEOPIXEL_RGB  10    //RGB LED Pin
/*
#define NEOPIXEL_RED  RexPrintf("RED")
#define NEOPIXEL_BLUE  RexPrintf("BLUE")
#define NEOPIXEL_GREEN  RexPrintf("GREEN")
#define NEOPIXEL_WHITE  RexPrintf("WHITE")
#define NEOPIXEL_OFF  RexPrintf("OFF")
*/
#if (HAS_NEOPIXEL)
#define NEOPIXEL_RED  MyrgbLedWrite(NEOPIXEL_RGB,255,0,0)
#define NEOPIXEL_BLUE  MyrgbLedWrite(NEOPIXEL_RGB,0,255,0)
#define NEOPIXEL_GREEN MyrgbLedWrite(NEOPIXEL_RGB,33,44,255)// MyrgbLedWrite(NEOPIXEL_RGB,0,0,255)
#define NEOPIXEL_WHITE  MyrgbLedWrite(NEOPIXEL_RGB,255,255,255)
#define NEOPIXEL_YELLOW  MyrgbLedWrite(NEOPIXEL_RGB,128,128,0)
#define NEOPIXEL_ORANGE  MyrgbLedWrite(NEOPIXEL_RGB,170,0,50)
#define NEOPIXEL_OFF  MyrgbLedWrite(NEOPIXEL_RGB,0,0,0)
#define NEOPIXEL_TURKIS MyrgbLedWrite(NEOPIXEL_RGB,33,44,255)
#define NEOPIXEL_LIGHT_BLUE  MyrgbLedWrite(NEOPIXEL_RGB,0,219,73)
#define NEOPIXEL_XXX(xx1,xx2,xx3) MyrgbLedWrite(NEOPIXEL_RGB,xx1,xx2,xx3)
#define NEOPIXEL_BLINK(y,z)  for(int x=0;x < y; x++) { NEOPIXEL_GREEN; delay(z); NEOPIXEL_OFF; delay(z); }
#else
#define NEOPIXEL_RED  
#define NEOPIXEL_BLUE 
#define NEOPIXEL_GREEN
#define NEOPIXEL_WHITE
#define NEOPIXEL_YELLOW
#define NEOPIXEL_ORANGE 
#define NEOPIXEL_OFF 
#define NEOPIXEL_TURKIS
#define NEOPIXEL_LIGHT_BLUE
#define NEOPIXEL_XXX(xx1,xx2,xx3) 
#define NEOPIXEL_BLINK(y,z) 
#endif

//////////
////////////////
///////// END of BUILDS
#endif