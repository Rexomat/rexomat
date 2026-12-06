// AB 1.99a Platformio UI
#if not defined __REX_H
#define __REX_H 
#define VERSION "3.3.32"
#define ARDUINO_ESP8266_SONOFF_BASIC 1
#include <stdio.h>

// Einige Defines , weil z.B. RexPrintf im DUE/AVR nicht unterstützt wird ... ABSOLETE, RexPrintf function is used now V1.84a
// TEST
/* Important : Buggy Verhalten ist oft auf die Spannung zurück zu führen.
 *  Gutes Netzteil wichtig , die Onboard USB reichen oft nicht , besonders ESP32 ist kritisch!!!!!
 *  Problem mit ESP32 2.X versionen (WLAN etc) , ESP32 1.6 benutzen
 *  Wenn Bluetooth benutzt wird muss die Formatierung auf Huge app /ota/small spiffs geändert werden
 */
////
// NOTE: PARTITIONS.CSV new in V1.9X   -----
// in this sketch is a partions.csv file for 16 MB Flash ESP32S3 3MB Prog/3MB OTA/8MB SPIFF
// rename/delete it for other chips
// Features
// TODO
//
// V 3.3.32 Version Check Für Guition 480x480, S3 mit Lovyan GFX
// V 3.3.31 Abgestgespeckte Version für 8266 , einige Libs verschoben in LIB_STD
// V3.3.3 Fingerprinter DB and some changes
// V3.32 Added Fingerprintreader FPM10A to config and Neopixel LED Control
// V3.3.1 WT99P4C5 remake with ILI9431, LovyanGFX & LVGL basic
// V3.3 ARDUINO GF & LVGL running, CAM ov02c10 aborted , no chance atm
// TODO :::: MQTT Req List & HTTP Menü , für alle remote Geräte, evtl rexomaten struct dafür verwenden
// V3.2 Jpeg from WEB with LVGL works, bad growing Realloc times after some uses, use now Images buffer to load 100 Image on startup via Web in array of Pointer images
// LVGL Monitor suspended until a solution for memory growing is found
//V3.1 Switch to V3 Directory , fixes , summertimes worked, fixes to lovyan Builds, lvgl temp charts. 
// V3.02 Feuchte_LICHT mit 4 extern Feuchtesensor neu definiert
// V 3.001 some new Measurement featuresn , aktivate with LANGZEITMESSUNG Flag
// V3.0 ... JC4880 TFT EPS32P4C6
// 2.9.1 Neue Build Struktur um direktories kleine rzu halten, TTGO tests / P4 weiter features
// V2.9 Serial Kommunikation CPU / CPU für WT99 Board , Mqtt Weiterleitung
// V2.8 ESP32C5 N8R4, Slave auf WT99P4C5-S1, standard Rexomaten läuft.
// V2.7  MQQT Liste basics, ESP32 P4 mit LaN connection fertig , Wifi / BLE offen WT99P4C5-S1
// 2.6 added Games Tetris for TTGO Tdisplay (tested) , and Starship for 320x240 (untested), ESN160 bissel was
// 2.5 MYSQL client für SQL DB , siehe mysql.cpp. Steuerung über Rexomaten FLAG, dort wird auch die weiterleitung an die DB geregelt.
//  Stand DB ESPDATA , auf Berechtigungen achten
// 2.4.3 fixes , Test mit Klassen für Buttons/Icons
// 2.4.2 Feinschliff , LTE Modul via Serial2 für ESP32, SMS Versand möglich
// 2.4.1 (Http_common eingeführt für HTTP/HTTPS gleiche Funktionen , MAKRO HTTPSERVERResponse in common_config.h), ESP8266 & ESP32 Tests erfolgreich
// 2.4.0 Little FS
// 2.3.3 NRF24L01 basic implementatiom
// 2.3.2 Kellertuer Projekt , Beeper , PIR und Relais überarbeitet
// 2.3.1 ESP32-C3 MINI OLED support , uses u8g2 libary, Watch platformio.ini USB-OTG settings to get serial IO output
// 2.3.01 LAN improvements, HTML Config Static IP
// V2.3 Task als programierbare Schalter für 4 x PCF8574 / KC868_A16 erweitert.
// V2.2.3 CHANGE TASK struct , all task must be set new. best ist delete all task before update. War nötig um die hohen taskid´s zu händeln
// V2.2.2 KC-868-A16 Support , first tests, Lan working use ESP-IDF@4.4.0 . LOcal IP Adresse must se ot in lan8720.cpp
// V2.2.0 New I2C Solar Based on SUNTON 2332S028 09.24, use BUILDSYS SYS_SOLAR2 . Beta
// V2.2 Viel viel neues , viel debug
// V2.1 Much improvement , Nucleo Remote Display , ESP32 4848 3 relay module. Full Platformio
// V2.0 Platformio  Achtung , bei neuen Projekten müssen immer die DUSK2DAWN (static löschen) und min() EInträge ("force cast to" (int) hinzufügen) bearbeitet werden
//
// All actual version tested well with code >V1.55 , 02.2024
// V1.99a Portierung zu Platformio, NTP etwas anders, CommonConfig stark gewachsen wegen anderen Compiler Einstellungen in
//     Platformio,Alles funktioniert im ersten Überblick
// V1.99 feinschliff
// V1.98 Adjust Clock/temp display to screens, Add Analog clock. tofdo Diashow from http
// V1.97 comeback from bad failure, Also small 1.44 & 1.8 TFT now managed by Loyvgan GFX, OLED also
// V1.96 .. / TFT Unique ,
// V1.95 fine tuning, PSRAM testing for ESP32S3 and equal Chips , ESP32-8048S070 Support added
// V1.94 back from 1.92. Filebrowser added for BG Jpeg, Buttons
// V!.93 FFAt Test , abboted , write makes system crash , no solution
// V1.92 ESP328048S043C added , 800x480 4,3 Zoll IPS,
// V 1.91 more GFX improvement, ESP-2424S012C build
// V1.9A , test new ESP-3248S035R , switch to LovyanGFX instead adafruit gfx
// V1.85 fixes
// V1.84 IR Optimize features, RexPrintf Macro optimized to function for multi chanel output,  TFT Display to web
// V1.83 IR upgrade , UNIVERSAL IR
// V1.82 SAVE / Tests , PAsst mit SD Card nicht mehr auf normale Build , HUGE app wählen. Kleine Apps gehen auch noch auf ESP8266
// V1.81 some remote station fixes & addons, SD Card access modified wegen ESP32_TFT, Onewire Save Routine to LittleFS eigebaut, Switch to new FTP Server ESP-FTP-LIB
// V1.8  Bugfixes , Desktop Load/save for TFT
// V1.73 MQTT tests , Master Database, Touch Button Design
// V1.72 restor of 1,70
// V1.71 tests , bad
// V1.7 Check Webserial ESP32, ESP32_TFT_2432S028 added, changed Touch access
// V1.63 Feuchte Licht modified to single intern ADC for single voltage measurement, Added INFOTEXT, some bugfixe. Set MQTTSERVER Name to ""/leer to disable MQTT
// V 1.62 ITEAD Sonnoff added
// V1.61 WebSerial added  ->> ESP32 not working ASYNCTCP error , must be fixed, solved
// V1.6 STable for ESP32/esp8266
// V1.55 Admin Control Page to defined 12 POST Buttons to control other devices, FTP changed to Simpleftp for ESP32
// V1.53 Test older builds
// V1.52 new FTP SimpleFtp , rol back to LittleFS . strange behaviour with 2.5 for ESP32, use 1.6.3 again
// V1.51 Little FS anstatt LittleFS
// V1.5 Ready to run ESP32 with Kernel 2.X.X, bug fixes, basic UDP (reboot Port 1883)
// V1.44 DUE implementation of Version V1.43, Config saved in Flash, erased when new programmed, W5100 Ethernet shield, Webserver working, some features disabled
// V1.43 Mega 2560 I2C Client, aka IO-Monster , see subdirectories for Sketch
// 1.42 bug fixes stellmotor u.a.
// V1.41 some bug fixes, invert touch now changable in html-settings , New Solar release 09/2022, save copy
// V1.4 extend I2C Usage of I2C avr328 client, with 8xRelais and TM1638 unit to display voltage and for keys to set relais directly
// V1.33 MT32-ETH01 support . Wird in 1.6.0 noch nicht unterstützt, deshalb : Define SDA / SCL for 14/15 in board_definitions, old SDA/SCL used by LAN8270.
//      Example file stored in project, exchange settings in pins_arduino of choosen board. I USE MAGICBIT BOARD AND CHANGE SETTINGS
//      Ansonsten wird der Adapter nicht richtig initialisiert und Programm steht. Auch SPI Pins müssen umgelegt werden wenn benötigt.
// V1.3 Email notification added
// V1.2 EPS8266 bugs, again new config syle , most define now in common_config.h
// V1.1  ESP32 Bluetooth Serial Command line , Kommandoausführung integriert. < und > zum ein/ausschalten per Serial. 50K Ram weniger inaktiv, 150K aktiv !!! Vorsicht bei Webserver Benutzung
// V1.094 ESP32 BLE UART , Build HUGE App
// V1.093 add MQTT Server to settings
// V1.092 ESP32 WIFI bad , no solution
// V1.091 Task fixes
// V1.09  Solar Fix
// V1.07 & 1.08 WEBRADIO Only
// V1.06 ESP32 Audio Kit mit ESP32 1S, Webradio, Mp3Player, Oled ,
// V1.05 TTGO TDISPLAY implemented
// V1.04 ADC Routinen geändert, kein delay mehr in den Routinen, spezial handling notwendig. Siehe ADS_I2C file
// V1.03 Stellmotor für Heizungssteuerung , HTML Optimierung, HW-622 inplemented. Bridge zwischen den Grounds Pins der Anschlussklemmen erforderlich
// V1.02 Solar Fixes, File Upload via HTTP
// V1.01 ALEXA Modifikations
// V1.00 First Final. Juchuu, Alexa changed from wemoswitch to espalexa
// V0.996 HTML color/frames, optimized static HTML code, bug fixes / optimierung
// V0.995 FROSt Wächter Funktion (Temperatursteuerung in TASK aufgenommen), config file erweitert.
// V0.994  TFT variables finished, tests. MQTT REXOMATEN Collection added. only new version are recognized.
// V0.993V21 Add TOUCH_INVERT Variable for ili9431-Touch 320x240
// V0.993 added station_config to Hardware Config, delete it via ftp to reload buildin vaules. Also modifiying the HexValue directly in file will work in some cases. Save and restrore via ftp.
// V0.992 Hardware Config saved in flash, atm for Relais1&2 and Switch1&2
// V0.992 Bug Fixes I2C Relais / Relais 5/6 schaltsequence getauscht !!
// V.0991 I2C Arduino Client,for 8fach Relais Steuerung, bessere PortKontrolle beim Einschalten/Reset, Siehe Unterverzeichnisse for files
// V0.99 Task Machine debugging, Relaisx8 via PCF implemented, TASK runflag used
// V0.98 RS485 to EPEVER 40 A implemented, Ampere Sensor 50A & 30A on ADS1115, Voltage reading on ADS 1015, combined relaisx8 switching 6/7/8 for 220V switch over
// V0.97 SOLAR , 8x Relais over PCF8574, ADS1115 & 1015, New Touch Library, ADC Config Website and file save
// V0.951 LC-Technology 2 x Relais via COM1
// V0.95 AOFO USB 4fach Steckdosenleiste, station_config auf 64 Bit erweitert
// V0.941 SUNRISE / SUNSET added
// V0.94 ROLLO Approved
// V0.93  HTML PROGMEM,to get more free RAM
// V0.92 ESP32 Support added, Use WEMOSSwitch Libs for both platforms
// V0.9 ALEXA asupport added, Settings changed, WEBSERVER now ESP8266WEBSERVER
// V0.8 IKSA01, some improvements
// V0.77 Cleared HTML output Bugs, SYS_Info added
// V0.76 Dimmer & Relais1/2 working via task, WEB Gui OK
// V0.751 Multi Task Web Interface basic ok
// V0.75 added first steps in task management, new cl_task.txt file is used, most funtions in timer.
// V 0.74 update for Feuchte_licht (Oled,3.3 V IRF for LED Control,2 Relais,1Wire,Atmel Ic2 Client for Multi ADC Feuchtemessung
// Added V 0.73 : BMP from LittleFS functions for TFT
// Added V 0.72 : Some wrong initialized variables changed, ESP32 LittleFS now working
// Added V 0.71 : Commands received via HTTP:POST
// V 0.7 : Added ST7735 TTGO TFT
// v 0.6 : Added OLED, Stepper
// V 0.52: Added Atmega I2C Client
// V 0.5 : Added PIR , x3, Rollo,

#include <Arduino.h>
#include <stdio.h>
#include <stdarg.h>

///// USE HTTPS Server as default (also for HTTP on ESP32) V2.4, HTTPS can be switched ON / off by GUI

extern void RexPrintf(char ch);
extern void RexPrintf(int inti);
extern void RexPrintfln(char ch);
extern void RexPrintfln(int inti);
extern void RexPrintf(char *format, ...);
extern void RexPrintfln(char *format, ...);
extern void RexPrintf(const String format, ...);
extern void RexPrintfln(const String format, ...);
// Just local
extern void RexPrintfQ(char ch);
extern void RexPrintfQ(int inti);
extern void RexPrintflnQ(char ch);
extern void RexPrintflnQ(int inti);
extern void RexPrintfQ(char *format, ...);
extern void RexPrintfQ(const String format, ...);
extern void RexPrintflnQ(const String format, ...);
extern void RexPrintflnQ(char *format, ...);
/*#if not defined A0
#define A0 2
#endif
*/
// #include <Dusk2Dawn.h>
#include <String.h>
#if not defined TRUE
#define TRUE 1
#define FALSE 0
#endif
// #if !defined(PIN_WIRE_SDA)
// define PIN_WIRE_SDA 4
// define PIN_WIRE_SCL 3
// #endif
//  Arduino 64 Bit fixes

#define bitRead64(avalue, bit) (((avalue) >> (bit)) & 0x01)
#define bitSet64(avalue, bit) ((avalue) |= (1ULL << (bit)))
#define bitClear64(avalue, bit) ((avalue) &= ~(1ULL << (bit)))
#define bitWrite64(avalue, bit, bitvalue) (bitvalue ? bitSet64(avalue, bit) : bitClear64(avalue, bit))

/*
    Base discription how it works

    1.) Client connect to WLAN, if not possible with stored settings go into AP Mode . connect to 192.168.4.1 , change and store WLAN access credentials
    2.) HTTP page , ftp , ntp access will be established
    3.) Subscribe to MQTT host for actions , publish values via MQTT -> read by openhab and other clients
    4.) Every station has a 64Bit Config string which can by configured via WEB , overwriting build in value. Some devices (displays/ ADCs) can only changed correct via new compile source code with activated settings
        Devices can be activated  when the coresporending CONFIG_HAS_XXXXX Bit is set, possible via WEB button. Some devices/functions needs to reboot then.

*/

// To report Pin settings , save a copy of this file into sketch path with used pin settings in this project. For every project u define make a new copy.
// This makes reflash of old devices more secure
//

#define SYS_WOHNZIMMER 0   // Heinzungsteuerung / Temp
#define SYS_WOHNZIMMER2 1  // Heinzungsteuerung / Temp
#define SYS_KELLERRAUM 2   // Witty & bewegungsmelder PIR
#define SYS_TROCKENRAUM 3  // FREE
#define SYS_GEWAECHSHAUS 4 // FREE
#define SYS_BLEPAD 5       // FREE
#define SYS_KELLER_HEIZUNG 6
#define SYS_ABSTELLRAUM 7
#define SYS_BASIS_TFT 8  // FREE
#define SYS_VENTILTEST 9 // FREE
#define SYS_HEIZUNG 10
#define SYS_ROLLOWOHN 11
#define SYS_PIRx3_WOHN 12
#define SYS_FEUCHTE 13
#define SYS_INFO 14 // Info Sammler
#define SYS_TTGO_TS_TFT_144 15
#define SYS_ESP32_CLOCK 16   // FREE
#define SYS_FEUCHTE_LICHT 17 // ESP8266
#define SYS_IRF_RELAIS 18
#define SYS_ESPBLUE 19
#define SYS_IKS01A1 20
#define SYS_SPYKEE 21
#define SYS_ALEXA_2XSWITCH 22
#define SYS_ESP32_OLED 23
#define SYS_THERMY 24 // NEW Heizung Temperatur setting via ROTARY Decoder Pins, Device is normal usable.
#define SYS_ROLLO_KOMBI 25
#define SYS_2xROLLO 26
#define SYS_AOFO4ACUSB 27
#define SYS_LCTECHx2 28
#define SYS_STM_SLAVE 29
#define SYS_SOLAR 30
#define SYS_SOLAR2 31
#define SYS_TOUCHCONTROL 32
#define SYS_STELLMOTOR 33
#define SYS_STELLMOTOR_OLED 34
#define SYS_STELLMOTOR_ROLLOKOMBI 35
#define SYS_1RELAIS_HW622 36
#define SYS_8266_CLOCK 37
#define SYS_TTGO_TDISPLAY 38 // Compiler auf TTGo V 2.1.6 , kein Flash
#define SYS_WEBRADIO 39
#define SYS_SOLARPUMPE 40
#define SYS_SOLARGARAGE 41     // TTGO_TDISPLAY Clone
#define SYS_4xRelais_ESP12F 42 // Rollo & Heizung
#define SYS_ETH01 43
#define SYS_ARDUINO_DUE 44
#define SYS_TEST 45
#define SYS_WITTYLIGHT 46
#define SYS_P4_DEV 47 // Auch für P4 auf WT99P4C5
#define SYS_WT99P4C5 47 // Auch für P4 auf WT99P4C5
#define SYS_CAM 48
#define SYS_SONOFF_PIR 49       // ITEAD Sonoff , Typ HT wählen
#define SYS_ESP32_TFT2432R 50   // Build it with SUNTON320
#define SYS_ESP32_TFT2432R_V3 1 // Actung , Doppelbelegung , andere TFT in V3 ST7789, ansonsten auf 0 setzten
#define SYS_ESP32_TFT3248R 51
#define SYS_ESP32_TFT2424C 52
#define SYS_ESP32_TFT8048C 53
#define SYS_ESP32_TFT4880C 54 // 7 Zoll
#define SYS_ESP32S3_GMT020 55
#define SYS_ESP32_EYES 56
#define SYS_8266_SENSOR 57
#define SYS_ESP32_TFT4848C 58
#define SYS_KC868_A16 59
#define SYS_ESP32_C3 60 // ESP32-C3 Mini OLED
#define SYS_KC868_A6 61
#define SYS_KELLERTUER 62
#define SYS_WT99P4C5_C5 63 // C5 Slave Cpu auf WT99P4C5 Dev Board
#define SYS_ESP32p4MipiLCD 64      // Esp32P4 mit 4 .3 Zoll 480x800 , für Tets auf JD9165 1020 x 600


#define SYS_END 99

// define non bitset relevant
#define SYS_TEST_I2C_ADC 1

// NEW For different TFT_ESpi devices
#define eSSD1306 0 // Adafruit Oled
#define eTDISPLAY 1
#define eTFT144 2
#define eTFT180 3
#define ili9341 4
#define TM180 5
#define eTFT350 6
#define NODISPLAY 7
#define eGC9A01 8
#define eTFT430 9
#define eTFT700 10
#define eGMT020 11
#define eTFTEYES 12
#define eST7735 13         // no Touch
#define eTFT480 14         // 480x480
#define eI2C_REMOTE_TFT 15 // Nucleo/UNO mit 240x400 Displax
#define eST7789 16
#define eC3OLED 17       // ESP32-C3 Mini OLED
#define eTDISPLAY_114 18 // T-Disply 1.14 ST7789V
#define eSSD1306_V2 19   // Lovyan Oled
#define eJC4880 20       // Esp32P4 mit 4 .3 Zoll 480x800

// will be set in device file
// #define eTFT_DEVICE   eTDISPLAY
// #define eTFT_DEVICE   eTFT144
// #define eTFT_DEVICE   eTFT180
// #define eTFT_DEVICE   ili9341
// #define eTFT_DEVICE    eSSD1306 // Default is OLED

//
// MoSt important defines
//
#define LOGMODUS 1     // 1 for ON
#define USE_HWCONFIG 1 //
#define HAS_BLUETOOTH_SERIAL 0
#define HAS_ADMINPAGES 1 // disable for small build

#include "mysecrets.h"
// #define YPASS "";
#define MQTTSERVERIP "192.168.2.236"
// Attention , System setting as defined in rex.h
//////////////////////////////*********************************   MODELL / BUILDSYS define      *********************************************************************
//
// Changed to optional USE, better set VIA -DBUILD_SYS=SYS_ESP32p4MipiLCD  in platformio.ini 

#define BUILD_SYS SYS_ESP32_TFT4848C

//
//
#define USE_IKS01A1 0 // STM32 Multi Sensor Module , also usable on other , use I2C only when no interrupt defined
#define RAUMNAME "Labor"
#define MACHINENAME "LABTEST"

// #define EXTERN_TEMP "-" // Neu ab V 1.1 kein Extern Temp
#define EXTERN_TEMP "REXAPPS/remote/Terrasse/Terrasse/TEMP1/1W_1/OUT" // Neu ab V 1.1
#define INTERN_TEMP "REXAPPS/remote/Wohnzimmer/Thermi/TEMP/1W_1/OUT"  // Neu ab V 2.0X , speziell für esp32-4848 mangels pins
#define KELLER_TEMP "REXAPPS/remote/Keller/HeizungKeller/TEMP1/1W_1/OUT"
// #define EXTERN_TEMP "REXAPPS/remote/Terrasse/REXMCU-d75d7b/TEMP1/1W_1/OUT"    // Old Terasse
#define CONFIG_MQTT_SPEED 500 // 500ms mqtt abfrage (x12) sec MQTT Update Intervall
extern int mqtt_speed;
// Module type
#define STD_MODULE 0 // Nodemcu/Wemos D1 etc
#define BASE 1       // Relikt
#define WITTYCLOUD 2 // Eps8266 compact
#define WT32_ETH01 3 // MIth ethernet Module
#define ESP12F_4RELAISMODUL 4
#define ARDUINO_DUE 5
#define ESP32_DEV_KITV2 6  // Mit MP3 Decoder
#define HW622 7            // Esp8266 & 1 x Relais module
#define ESP32_2432S028 8   // 2.8 Zoll 240x320 Esp32 NO PSRAM WROOM DA Module
#define ESP32_3248S035R 9  // 3.5 Zoll 320x480 Esp32 NO PSRAM WROOM DA Module
#define ESP32_2424S012C 10 // 1,28 Clock NO PSRAM ESP32-C3
#define ESP32_8048S043C 11 // 4.3 800x480 TFT , ESP32-S3
#define ESP32_8048S070C 12 // 7 Zoll 800x480 TFT , ESP32-S3
#define ESP32_TTGO_TS_TFT_144 13
#define ESP32_TTGO_TDISPLAY 14
#define ESP32S3_GMT020 15
#define ESP32_EYES 16 // two displays
#define ESP32_4848X040C 17
#define ESP32_KC868_A16 18
#define ESP32_C3 19 // ESP32-C3 Mini OLED
#define ESP32_KC868_A6 20
#define WT99P4C5 21
#define JC4880 22 // Esp32P4 & C6  480x800

#define HAS_MQTTDB 1
/*#define ANALOG_A1  36
#define ANALOG_A2  34
#define ANALOG_A3  35
#define ANALOG_A4  39

IIC SDA:4
IIC SCL:5

Relay_IIC_address 0x24
Relay_IIC_address 0x25

Input_IIC_address 0x21
Input_IIC_address 0x22

DS18B20/DHT11/DHT21/LED strip -1: 32
DS18B20/DHT11/DHT21/LED strip -2: 33
DS18B20/DHT11/DHT21/LED strip -2: 14


RF433MHz wireless receiver: 2
RF433MHz wireless sender: 15

Ethernet (LAN8720) I/O define:

#define ETH_ADDR        0
#define ETH_POWER_PIN  -1
#define ETH_MDC_PIN    23
#define ETH_MDIO_PIN  18
#define ETH_TYPE      ETH_PHY_LAN8720
#define ETH_CLK_MODE  ETH_CLOCK_GPIO17_OUT

RS485:
RXD:16
TXD:13*/
// #define MAX_PORTEXPANDER 1      // STD settings only 1, sett it in your device Part

// #define SMALL_NO_TFT 1
#define USE_ALEXA 0
#define HTTP_GET_PORT   80
#define HTTP_POST_PORT 8080
#define URL_SUB_PATH "/"
#define NO_EMAIL 1
#define HAS_FINGERPRINTREADER 0

#if BUILD_SYS == SYS_ETH01
#define STATIONTYP WT32_ETH01
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 0
#define NO_OTA 0
#elif BUILD_SYS == SYS_ESP32_C3
#define STATIONTYP ESP32_C3
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define HAS_FINGERPRINTREADER 1
#elif BUILD_SYS == SYS_WT99P4C5_C5
#define STATIONTYP STD_MODULE
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#elif BUILD_SYS == SYS_KELLERTUER
#define STATIONTYP STD_MODULE
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#elif BUILD_SYS == SYS_PIRx3_WOHN
#define STATIONTYP STD_MODULE // WITTYCLOUD
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#elif BUILD_SYS == SYS_WITTYLIGHT
#define STATIONTYP WITTYCLOUD
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 1
#elif BUILD_SYS == SYS_TTGO_TDISPLAY
#define STATIONTYP ESP32_TTGO_TDISPLAY
#define HAS_IR 0
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0
#define HAS_ESN160 1
// #define HAS_TETRIS  1     // only 135x250
// #define HAS_STARSHIP 1 // only 320x240
#define USE_TONE32 1
#elif BUILD_SYS == SYS_ESP32_TFT2432R
#define STATIONTYP ESP32_2432S028
#define HAS_IR 0
#define USE_NO_LittleFS 0
#define HAS_SD 1
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0
#define HAS_ESN160 0
#elif BUILD_SYS == SYS_ESP32_EYES
#define STATIONTYP ESP32_EYES
#define HAS_IR 0
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 0
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0
#define USE_EYES 1
#elif BUILD_SYS == SYS_ESP32S3_GMT020
#if defined CONFIG_IDF_TARGET_ESP32S3
// #define CONFIG_IDF_TARGET_ESP32S3 1 // TEST
#endif
#define STATIONTYP ESP32S3_GMT020
#define HAS_IR 0
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0
#elif BUILD_SYS == SYS_ESP32_TFT4848C
#define CONFIG_IDF_TARGET_ESP32S3 1 // TEST
#define STATIONTYP ESP32_4848X040C
#define HAS_IR 0
#define USE_NO_LittleFS 0
#define HAS_SD 1
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0
#define HAS_GAME 0
#elif BUILD_SYS == SYS_ESP32_TFT4880C
#define CONFIG_IDF_TARGET_ESP32S3 1 // TEST
#define STATIONTYP ESP32_8048S070C
#define HAS_IR 0
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0
#define HAS_GAME 0
#define HAS_ESN160 0
#elif BUILD_SYS == SYS_ESP32_TFT8048C
#define CONFIG_IDF_TARGET_ESP32S3 1 // TEST
#define STATIONTYP ESP32_8048S043C
#define HAS_IR 0
#define USE_NO_LittleFS 0
#define HAS_SD 1
#define NO_EMAIL 0
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0
#define HAS_GAME 0
#elif BUILD_SYS == SYS_ESP32_TFT2424C
#define STATIONTYP ESP32_2424S012C
#define HAS_IR 0
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0
#elif BUILD_SYS == SYS_ESP32_TFT3248R
#define STATIONTYP ESP32_3248S035R
#define HAS_IR 0
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 0
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0
#elif BUILD_SYS == SYS_1RELAIS_HW622
#define STATIONTYP HW622
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 0
#define NO_OTA 0
#define USE_ALEXA 1
#elif BUILD_SYS == SYS_ARDUINO_DUE
#define STATIONTYP ARDUINO_DUE
#define USE_NO_LittleFS 1
#define HAS_SD 1
#define NO_EMAIL 1
#define NO_OTA 1
#define USE_ALEXA 0
#elif BUILD_SYS == SYS_4xRelais_ESP12F
#define STATIONTYP ESP12F_4RELAISMODUL
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 1
#elif BUILD_SYS == SYS_SOLAR
#define STATIONTYP STD_MODULE
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0 // NEW ADS1118 an SPI PIN 15
#define HAS_RS485 0
#elif BUILD_SYS == SYS_SOLAR2
#define STATIONTYP ESP32_2432S028
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0 // NEW ADS1118 an SPI PIN 15
#define HAS_RS485 0
#elif BUILD_SYS == SYS_KC868_A16
#define STATIONTYP ESP32_KC868_A16
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0 // NEW ADS1118 an SPI PIN 15
#define HAS_RS485 0
#define MAX_PORTEXPANDER 4
#define HAS_LAN8270 1
#elif BUILD_SYS == SYS_KC868_A6
#define STATIONTYP ESP32_KC868_A6
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0 // NEW ADS1118 an SPI PIN 15
#define HAS_RS485 0
#define MAX_PORTEXPANDER 2
#elif BUILD_SYS == SYS_PAPA_AQUA || BUILD_SYS == SYS_FEUCHTE_LICHT
#define STATIONTYP STD_MODULE
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_INTERN_ADC  1
#elif BUILD_SYS == SYS_P4_DEV
#define STATIONTYP WT99P4C5
#define USE_NO_LittleFS 0
#define HAS_SD 1
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define HAS_LAN8270 0
#define HAS_NRF24 0
#define HAS_ESN160 0
#undef URL_SUB_PATH
#define URL_SUB_PATH "/320X240/"
#elif BUILD_SYS == SYS_TEST
#define STATIONTYP STD_MODULE
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define HAS_LAN8270 0
// #define HAS_NRF24   0
#define HAS_ESN160 0
#elif BUILD_SYS == SYS_SONOFF_PIR
#define STATIONTYP STD_MODULE
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#elif BUILD_SYS == SYS_WEBRADIO
#define STATIONTYP ESP32_DEV_KITV2
#define USE_NO_LittleFS 0
#define HAS_SD 1
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#elif BUILD_SYS == SYS_TTGO_TS_TFT_144
#define STATIONTYP ESP32_TTGO_TS_TFT_144
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 0
#define NO_OTA 0
#define USE_ALEXA 0
#elif BUILD_SYS == SYS_8266_SENSOR //
#define STATIONTYP STD_MODULE
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0         // USE ADC I2C
#elif BUILD_SYS == SYS_ESP32p4MipiLCD //
#define STATIONTYP JC4880
#define USE_NO_LittleFS 0
#define HAS_SD 1
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0 // USE ADC I2C
#define USE_JD9165 0 // set to 0 for STD screen
#define USE_ARDUINO_GFX 0
#undef HTTP_GET_PORT
#define HTTP_GET_PORT   80                // Access special HTTP server 
#undef URL_SUB_PATH
#define URL_SUB_PATH "/320X240/"
#elif BUILD_SYS == SYS_ROLLO_KOMBI //
#define STATIONTYP STD_MODULE
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0 // USE ADC I2C
#else
#define STATIONTYP STD_MODULE // all other Lolin/wemos boards
#define USE_NO_LittleFS 0
#define HAS_SD 0
#define NO_EMAIL 1
#define NO_OTA 0
#define USE_ALEXA 0
#define USE_ADC_SPI 0 // USE ADC I2C
#endif
// uncomment this when using 1Wire and TFT at 8266
// #define STATIONTYP BASE
// uncomment this when using WITTY Cloud module 1Wire and RGB , only when Witty Buttons/LED are used
// #define STATIONTYP WITTYCLOUD
#if not defined SDA // WT32_ETH01 uses std i2c
#define SDA 14
#define SCL 15
#endif

#include "common_config.h"

#endif // __REX.H