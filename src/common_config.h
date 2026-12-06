//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#if not defined _COMMON_CONFIG_H
#define _COMMON_CONFIG_H 1 // Version 1 of common Config
/*
 * File will be included from rex.h , for more visibility on main config options in rex.h
 * please comment any changes here ;), 05/2022 Rex
 */
#include "rex.h"
#include "stationconfig.h"
#include <Dusk2Dawn.h>
#if (USE_LVGL)
#include "lvgl.h"
#endif
#ifndef ARDUINO_ARCH_ESP8266
#include <LittleFS.h>
#endif
#include <time.h>
// #include <NTPClient.h>

#if not defined BUILD_SYS
#error Build_Sys in REX.h definieren
#endif
#if (HAS_SD)
#include <SD.h>
#include <SD_MMC.h>
#endif

#if BUILD_SYS == SYS_P4_DEV  || USB_HOST
extern unsigned char usb_received;
extern void kb_main(void);
extern void p4_mount_sd();
#define CPUCHAT_BAUDRATE 230400
#if BUILD_SYS == SYS_P4_DEV
#define CPU_CHAT_TX 14
#define CPU_CHAT_RX 15
#define CCSerial Serial2
#define SD_DUMMY SD_MMC
#else
#define CCSerial Serial1
#define CPU_CHAT_TX 7
#define CPU_CHAT_RX 8
#define SD_DUMMY SD
#endif
#define SD_DUMMY SD
#elif BUILD_SYS == SYS_ESP32p4MipiLCD
#define SD_DUMMY SD_MMC
#else
#include <SD.h>
#define SD_DUMMY SD
#endif


/*
#define PRINT(...) if (PRINT_REQUEST) {if (SERIAL_PRINT) {RexPrintf(__VA_ARGS__);} if (SD_CARD) {if (PRINT_TIMESTAMP && timeStatus() == timeSet) {char timeStamp[12] = {}; sprintf_P(timeStamp, PSTR("[%02d/%02d][%02d:%02d:%02d]"), day(), month(), hour(), minute(), second()); strcat(BACKUP, timeStamp);} strcat_P(BACKUP, (const char *)__VA_ARGS__); PRINT_TIMESTAMP = false; dataLogger();}}
#define PRINTLN(...) if (PRINT_REQUEST) {if (SERIAL_PRINT) {RexPrintfln(__VA_ARGS__);} if (SD_CARD) {if (PRINT_TIMESTAMP && timeStatus() == timeSet) {char timeStamp[12] = {}; sprintf_P(timeStamp, PSTR("[%02d/%02d][%02d:%02d:%02d]"), day(), month(), hour(), minute(), second()); strcat(BACKUP, timeStamp);} strcat_P(BACKUP, (const char *)__VA_ARGS__); strcat_P(BACKUP, PSTR("\r\n")); PRINT_TIMESTAMP = true; dataLogger();}}
#define PRINTF(...) if (PRINT_REQUEST) {if (SERIAL_PRINT) {RexPrintf(__VA_ARGS__);} if (SD_CARD) {if (PRINT_TIMESTAMP && timeStatus() == timeSet) {char timeStamp[12] = {}; sprintf_P(timeStamp, PSTR("[%02d/%02d][%02d:%02d:%02d]"), day(), month(), hour(), minute(), second()); strcat(BACKUP, timeStamp);} char printf_buffer[LRG_BUF] = {}; sprintf_P(printf_buffer, (const char *)__VA_ARGS__); strcat(BACKUP, printf_buffer); PRINT_TIMESTAMP = false; dataLogger();}}
#define PRINTFN(...) if (PRINT_REQUEST) {if (SERIAL_PRINT) {RexPrintfn(__VA_ARGS__);} if (SD_CARD) {if (PRINT_TIMESTAMP && timeStatus() == timeSet) {char timeStamp[12] = {}; sprintf_P(timeStamp, PSTR("[%02d/%02d][%02d:%02d:%02d]"), day(), month(), hour(), minute(), second()); strcat(BACKUP, timeStamp);} char printf_buffer[LRG_BUF] = {}; sprintf_P(printf_buffer, (const char *)__VA_ARGS__); strcat(BACKUP, printf_buffer); strcat_P(BACKUP, PSTR("\r\n")); PRINT_TIMESTAMP = true; dataLogger();}}

*/
// TM1638_TFT
#if USE_MHZ433 == 1
#include <RCSwitch.h>
extern RCSwitch mySwitch;
#endif
#include <LittleFS.h>
#ifdef ARDUINO_ARCH_ESP8266
// #include <ESP8266WiFi.h>
#define H_WEBSERVER <ESP8266WebServer.h>
#include H_WEBSERVER
#define A_WEBSERVER ESP8266WebServer
#include <WiFiUdp.h>

// #include <ESP8266WiFi.h>
/*
#define H_WEBSERVER <HTTPSServer.hpp>
#include <HTTPSServer.hpp>
#include <SSLCert.hpp>
#include <HTTPRequest.hpp>
#include <HTTPResponse.hpp>
using namespace httpsserver;
#define A_WEBSERVER HTTPSServer

//#endif
#include <WiFiUdp.h>*/
#elif defined ARDUINO_ARCH_ESP32
#include <WiFi.h>
#include <ETH.h>
#if USE_HTTPS != 1
//#define H_WEBSERVER <ESP32WebServer.h>
#define H_WEBSERVER <WebServer.h>
#include H_WEBSERVER
#define A_WEBSERVER WebServer
//##define H_WEBSERVER <WebServer.h>
#else
#define H_WEBSERVER <HTTPSServer.hpp>
#include <HTTPSServer.hpp>
#include <SSLCert.hpp>
#include <HTTPRequest.hpp>
#include <HTTPResponse.hpp>
using namespace httpsserver;
#define A_WEBSERVER HTTPSServer
#endif

#if not defined UDP_TX_PACKET_MAX_SIZE
#define UDP_TX_PACKET_MAX_SIZE 2048
#endif
#if not defined USE_TONE32
#define tone(x, y, z) ledcWriteTone(x, y)
#define noTone(x) ledcWriteTone(x, 0)
#endif
extern int analogWrite(uint8_t APin, uint16_t AValue);
#elif defined ARDUINO_ARCH_AVR || defined ARDUINO_ARCH_SAM ///// DUE
#define H_WEBSERVER <EthernetWebServer.h>
// #include H_WEBSERVER
#define A_WEBSERVER EthernetWebServer
#define tone(x, y, z)
#define noTone(x)
#include <avr/dtostrf.h> // dtostrf missing in Arduino Zero/Due
#else
#error Wrong Platform only ESP32/8266/ AVR & DUE supported
#endif

#if USE_HTTPS == 1
extern HTTPResponse *my_http;
#define HTTPSERVERResponse my_http->print
#define HTTPSERVERResponse_P my_http->print
#else
extern A_WEBSERVER *http_server;
#define HTTPSERVERResponse http_server->sendContent
#define HTTPSERVERResponse_P http_server->sendContent_P
#endif

// Multi_ADC Feuchtemessung over ATMEGA328 as i2c client
#define ADC_SLEEP 5 // seconds
#define MAX_ADCS 6  // Setting for Serial Client Atmega368, default 4 ,for Solar use 6

// XT2046 settings for some devices
#if STATIONTYP == ESP32_2432S028 // Touch über eigenen SPI
#define ETOUCH_MOSI 32
#define ETOUCH_MISO 39
#define ETOUCH_SCLK 25
#define ETOUCH_CS 33
#define ETOUCH_IRQ 36               // not used in this sketch
#elif STATIONTYP == ESP32_3248S035R // Touch über eigenen SPI
#define ETOUCH_MOSI 13
#define ETOUCH_MISO 12
#define ETOUCH_SCLK 14
#define ETOUCH_CS 33
#define ETOUCH_IRQ 36 // not used in this sketch
#endif

extern byte rel1ON[];
extern byte rel1OFF[];
extern byte rel2ON[];
extern byte rel2OFF[];
extern byte logmodus;
extern int nrf_addr;
extern int pinmap[];

#define LCTECHREL1_ON "A00101A2"
#define LCTECHREL1_OFF "A00100A1"
#define LCTECHREL2_ON "A00201A3"
#define LCTECHREL2_OFF "A00200A2"

#define COMMAND_SYMBOL '!'
#define I2C_COMMAND_SYMBOL '*'
#define HTTPPOST_SYMBOL '#'
#define CPUCHAT_SYMBOL '|'
#define MQTT_SYMBOL '~'
#define TEST_AUDIO_SYMBOL '='
#define NEW_FINGERPRINT_SYMBOL ')'

// Batterie
#define M_VBATT_MIN_ALERT 10
#define M_VBATT_MAX_ALERT 25
#define M_ABATT_MIN_ALERT 0
#define M_ABATT_MAX_ALERT 50
// Panel
#define M_VPANEL_MIN_ALERT 10
#define M_VPANEL_MAX_ALERT 45
#define M_APANEL_MIN_ALERT 0
#define M_APANEL_MAX_ALERT 40
// Verbraucher
#define M_VUSE_MIN_ALERT 10
#define M_VUSE_MAX_ALERT 25
#define M_AUSE_MIN_ALERT 0
#define M_AUSE_MAX_ALERT 30

#define ADC_NORMAL 0
#define ADC_REVERSE 1
extern int adc_sleep;
extern int time_offset;

#define CONFIG_TFT_144_BUTTON_1_TARGET ""
#define CONFIG_TFT_144_BUTTON_2_TARGET ""

#define check_window() digitalRead(switch_port)
#define check_2B1() digitalRead(buttonx2_1_port)
#define check_2B2() digitalRead(buttonx2_2_port)
#define check_3B1() digitalRead(CONFIG_3BUTTON_B1)
#define check_3B2() digitalRead(CONFIG_3BUTTON_B2)
#define check_3B3() digitalRead(CONFIG_3BUTTON_B3)
extern byte switch_inverted;
// Time functions
extern int seconds(), minutes(), hours(), days(), months(), years();

struct _feuchte
{
  int messwert;
  int offset;
  int adc_opt;
};

struct
{
  long next_run;
  int is_active = 0;
  int cur_sens;
  _feuchte sensor[MAX_ADCS];
} feuchte;

struct onewiredevice
{
  char desc[20];
  byte addr[8];
  byte type_s = 0;
  double messwert = 0.0;
  //  unsigned long wakeup;
};

class db_day;

// FOR MQTT DataBase
class werte
{
public:
  char devicename[12];
  //  char devicegruppe[12];
  char wert[12];
  int action_id;
  werte *prev = NULL, *next = NULL;
  uint16_t intern_status = 0;
  db_day *longtermmessung;
};

extern int dbdays;

class db_day // um Datensätze zusammeln ,
{
  float wert[24][12]; // 24 Stunden , 12 messungen pro Stunde;
public:
  int cnt = 0;
  int db_id;
  werte *station_link;

  void flush()
  {
    for (int x = 0; x < 24; x++)
      for (int y = 0; y < 12; y++)
        wert[x][y] = 0.0; // init with 0
  }

  db_day(werte *linki) // give link to connected werte  class
  {
    station_link = linki;
    db_id = dbdays++;
    flush();
  }

  void save()
  {
#if (HAS_SD)    
    File dbfile;
    char filename[24];

    sprintf(filename, "/data/%.2d%.2d%d%2s%d", days(), months(), years() - 2000, station_link->devicename, db_id);
    RexPrintf((char *) "Save to %s", filename);
    dbfile = SD_DUMMY.open(filename, FILE_APPEND);
    for (int x = 0; x < 24; x++)
    {
      for (int y = 0; y < 12; y++)
        dbfile.printf("%.2f;", wert[x][y]);
    }
    dbfile.close();
  #endif
  }

  void add(float newwert)
  {

    wert[hours()][cnt++] = newwert;
    RexPrintf((char *) "Add  %f ", wert[hours()][cnt - 1]);
    if (cnt == 11 && hours() == 23)
    {
      save();
      flush();
    }
    if (cnt == 12)
      cnt = 0;
  }
};

// Save to RAm and then Save to FS , NEW in VERSION 3.X
#define MAX_DB_DATA_RECS 1024 // P4 has lot of RAM, reduce if required
class db_werte                // um Datensätze zusammeln ,
{
  int db_fields = 0;
  float *wert;

public:
  int id;
  int16_t cnt = 0;

  db_werte(int field_cnt = MAX_DB_DATA_RECS)
  {
    db_fields = field_cnt;
    wert = (float *)malloc(sizeof(float) * field_cnt);
  }

  void add(float newwert)
  {
    if (cnt < db_fields)
    {
      // wert=(float *) malloc(sizeof(float));
      wert[cnt++] = newwert;
      //    RexPrintf((char *) "Add Float %f ",wert[cnt -1] );
    }
  }
};

// Status Bits
#define SQLENTRY_IS_FOUND 0
#define SQLENABLELOGGER 1
#define LANGZEITMESSUNG 2

// definition der Stationen die per MQtt ermittelt werden
class rem_stat
{
public:
  char geraetegruppe[16]; // hhmmssddmmyy
  char ort[16];
  char stname[16];
  uint64_t rem_station_config = 0;
  uint64_t rem_ext_station_config = 0;
  rem_stat *prev = NULL, *next = NULL;
  char ChipId[9];
  char IP[16];
  double lastlogin;
  long runtime;
  werte *messung = NULL;
  char Version[6];
  uint16_t intern_status = 0;

  void set_stat(int flag);
  bool get_stat(int flag);
};

extern void remstat_add_daily_value();

/*#define MAX_REMSTATION  32
class stationen {
  rem_stat *stats[MAX_REMSTATION];
  rem_stat *base,*eigene;
  int scnt=0;
  public:
  void add(rem_stat *newstat)
  {
    if(scnt < MAX_REMSTATION) stats[scnt++]=newstat;
  }
};
*/
#define TOUCH_BUTTON 0
#define TOUCH_SWITCH 1
#define TOUCH_IMAGE 2
#define TOUCH_IMAGE_BUTTON 3
#define TOUCH_VALUE_FIELD 4
//neue Klasse für Button , neu ab 3.3.32 / Ende 2026
class btn_coords {
  public:
  uint16_t ix = 1, iy = 1, iw = 20, ih = 20;
  void get_coords(uint16_t &ix1,uint16_t &iy1, uint16_t &ix2,uint16_t &iy2)
  {
    ix1=ix; iy1=iy; ix2=ix+iw; iy2=iy+ih;
  }
  void set_coords(uint16_t ix1,uint16_t iy1, uint16_t ix2,uint16_t iy2)
  {
    ix=ix1; iy=iy1; iw=ix2-ix1; ih=iy2-iy1;
  }
  uint16_t get_x() {return(ix);}
  uint16_t get_y() {return(iy);}
  uint16_t get_width(){ return(iw);}
  uint16_t get_hidth(){ return(ih);}
  void set_x(uint16_t x) {ix=x;}
  void set_y(uint16_t y) {iy=y;}
  void set_width(uint16_t w){ iw=w;}
  void set_hidth(uint16_t h){ ih=h;}
  
  void set_startandsize(uint16_t ix1,uint16_t iy1, uint16_t ix2,uint16_t iy2)
  {
    ix=ix1; iy=iy1; iw=ix2; ih=iy2;
  }
  void get_startandsize(uint16_t &ix1,uint16_t &iy1, uint16_t &ix2,uint16_t &iy2)
  {
    ix1=ix; iy1=iy; ix2=iw; iy2=ih;
  }
};

class btn_attribs {
  public:
  uint16_t icolor = 0x77ff, acolor = 0xff77, istate = 0, itsize = 1, itcolor = 0x8fff, radius = 0; 
  char itext[12] = "LEER";
  uint16_t typ = TOUCH_BUTTON;


  void set_typ(uint16_t type )
  { 
      typ=type;
  }

  uint16_t get_typ() { return(typ);}

  void set_attribs(uint16_t icolor1 , uint16_t acolor1 ,uint16_t istate1 ,uint16_t itsize1,uint16_t itcolor1 , uint16_t radius1  )
  {
    icolor=icolor1; acolor=acolor1; istate=istate1; itsize=itsize1; itcolor=itcolor1; radius=radius1;
  }
    
  void set_inactive_color(uint16_t icolor1)
  {
    icolor=icolor1; 
  }
    
  void set_active_color(uint16_t acolor1)
  {
    acolor=acolor1;
  }
    
  void set_state(uint16_t istate1 )
  {
    istate=istate1; 
  }
    
  void set_size(uint16_t itsize1)
  {
    itsize=itsize1; 
  }
    
  void set_itcolor(uint16_t itcolor1 )
  {
    itcolor=itcolor1;
  }
  
  void set_radius(uint16_t radius1  )
  {
    radius=radius1;
  }

  void set_text(char *neuertext)
  {
    strncpy(itext,neuertext,15);
  }

  uint16_t get_state()
  {
    return(istate); 
  }
   
};

class touch_btn : public btn_coords , public btn_attribs
{
  public:
  uint16_t action_id = 0; // Kommand to execute
  touch_btn *prev = NULL, *next = NULL;
  char target_IP[16] = ""; // if not empty a remote call is made
  uint16_t off_action_id = 0; // Ausschalt Action
  uint16_t get_action_id() { return action_id; }
  uint16_t get_off_action_id() { return off_action_id; }
  char *get_targetIP() { return target_IP; }
//  touch_btn *get_next(return next);
//  touch_btn *get_prev(return prev);

  void set_action_id( uint32_t id) {action_id=id;}
  void set_off_action_id( uint32_t id) {off_action_id=id;}
  void set_targetIP(char *ip) {strncpy(target_IP,ip,15);}
  void set_next( touch_btn *id) {next=id;}
  void set_prev( touch_btn *id) {prev=id;}

};

class disp_field: public btn_coords , public btn_attribs
{
  public:
  disp_field(char *text, uint16_t icolor1=0 , uint16_t acolor1=0 ,uint16_t istate1=0 ,uint16_t itsize1=1,uint16_t itcolor1=0 , uint16_t radius1=0 )
  {
    set_attribs( icolor1 ,  acolor1 , istate1 , itsize1, itcolor1 ,  radius1 );
    set_text(text);
  } 
    
  disp_field(uint16_t x, uint16_t y, uint16_t w, uint16_t h, char *text, uint16_t icolor1=0 , uint16_t acolor1=0 ,uint16_t istate1=0 ,uint16_t itsize1=1,uint16_t itcolor1=0 , uint16_t radius1=0 )
  {
    set_startandsize(x,y,w,h);
    set_attribs( icolor1 ,  acolor1 , istate1 , itsize1, itcolor1 ,  radius1 );
    set_text(text);
  } 
  
  disp_field(){};
  touch_btn *prev = NULL, *next = NULL;
};

#define MAX_UI_ITEMS 5

class ui_object: public btn_coords
{
  public:
  ui_object()
  {
    
  }  

  ui_object(disp_field *f1,disp_field *f2,disp_field *f3)
  {
    item[0]=f1;
    item[1]=f2;
    item[2]=f3;
  }
  int ui_items=0;
  disp_field *item[MAX_UI_ITEMS]; // Max 5 items

  void add_item(disp_field *newdisp_field)
  {
    if(ui_items < MAX_UI_ITEMS-1)
    {
      item[ui_items++]=newdisp_field;
    }
  }
};

class ui_touch_object: public btn_coords
{
  public:
  int ui_items;
  touch_btn *item[5]; // Max 5 items
  ui_touch_object(touch_btn *f1,touch_btn *f2,touch_btn *f3)
  {
    item[0]=f1;
    item[1]=f2;
    item[2]=f3;
  }  
  void add_item(touch_btn *newdisp_field)
  {
    if(ui_items < MAX_UI_ITEMS-1)
    {
      item[ui_items++]=newdisp_field;
    }
  }  
};


#define ENTRIES_PER_BUTTON 14 // Anzahl variablen im array touch_btn, bei Änderungen anpassen

struct ONEW1_mess
{
  int pos = 0;
  float messwert[(60 * 24) + 10];
};

#define MAXDIRFILES 32

// FilyTyp
#define REXO_FS_DIR 1
#define REXO_FS_FILE 2
// Devicetyp
#define REXO_FS_HTTP 0
#define REXO_FS_LittleFS 1
#define REXO_FS_SD 2
extern int filemode;

struct fileo
{
  String filename;
  int filetyp;
  uint32_t fsize;
};

struct pathi
{
  String pathname;
  fileo files[MAXDIRFILES];
};
extern pathi aktpath;

#define MAXFILELENGTH 32

struct fileo2
{
  char filename[MAXFILELENGTH];
  int filetyp;
  uint32_t fsize;
};

#define MAXFILESPERDIR 1024

struct dir_struct
{
  int filecnt = 0;
  uint32_t size=0;
  String pathname;
  fileo2 *files[MAXFILESPERDIR];
};
extern dir_struct filelist;
extern char html_pic_url[];

/* struct ir_entry{
  char keyname[12];
  uint32_t keycode;
};

#define MAX_IRKEYS  100
#define IR_NEC  1
#define IR_SAMSUNG  2
#define IR_PHILIPS  3
#define IR_SONY  4
#define IR_RC5  5

 struct IR_device {
     int ircode=IR_NEC;
    char irname[32];
    byte ircode_bits;
    byte keycnt;
    uint32_t len_null, len_eins, pause_null,pause_eins, pre_data_bits, pre_data,gab, len_header, pause_header;
    ir_entry keylist[MAX_IRKEYS];
};
extern IR_device myIR;
*/
#if HAS_IR == 1
#define IR_DATA_PER_SET 128
#define IR_CHANNEL_CNT 20 // pro Channel werden (IR_DATA_PER_SET * 4 (uint32_t)) +12  Bytes benötigt als ca 1/2 K

struct ir_Data
{
  uint32_t didis[IR_DATA_PER_SET];
  int didis_cnt = 0;
  char keyname[12] = "Taste";
};
extern ir_Data rem_data[];
#endif

#define TOUCH_CLK CONFIG_TFT_DEFAULT_SCLK
#define TOUCH_CS CONFIG_TOUCH_CS
#define TOUCH_DIN CONFIG_TFT_DEFAULT_MOSI
#define TOUCH_DOUT CONFIG_TFT_DEFAULT_MISO
#define TOUCH_IRQ CONFIG_TOUCH_IRQ

//
// timer driven event handling

// RUN_FLAGS   // BITS set
#define TASK_IS_IDLE 0
#define TASK_IS_ACTIVE 1
#define TASK_IS_RUNNING 2
#define TASK_IS_PAUSED 3
#define TASK_IS_INIT 4      // else DIMMER_DOWN direction flag
#define TASK_IS_INTERVALL 5 // can be combined with Timer
#define TASK_IS_MQTT 6
// Behave

// ACTION
#define TASK_ACTION_DIMM_UP 1
#define TASK_ACTION_DIMM_DOWN 2
#define TASK_ACTION_SWITCH_ON 3
#define TASK_ACTION_SWITCH_OFF 4
#define TASK_ACTION_SET_VALUE 5
#define TASK_ACTION_SWITCH_ONOFF 6

// trigger
#define TASK_TRIGGER_TIMER 0

#define TASK_TRIGGER_SWITCH 3
#define TASK_TRIGGER_TIMER_INTERVALL 4
#define TASK_TRIGGER_SUNRISE 5
#define TASK_TRIGGER_SUNSET 6
#define TASK_TRIGGER_VALUE_MAX 7
#define TASK_TRIGGER_PEREPHERIE 8
#define TASK_TRIGGER_TEMP_ON 9
#define TASK_TRIGGER_TEMP_OFF 10
#define TEMP_ON_DEG 2.0
#define TEMP_OFF_DEG 4.0
#define TASK_TRIGGER_FEUCHTE_PLUS1 11
#define TASK_TRIGGER_FEUCHTE_PLUS2 12
#define TASK_TRIGGER_FEUCHTE_PLUS3 13
#define TASK_TRIGGER_FEUCHTE_PLUS4 14
#define TASK_TRIGGER_FEUCHTE_PLUS5 15
#define TASK_TRIGGER_FEUCHTE_PLUS6 16
#define TASK_TRIGGER_FEUCHTE_PLUS7 17
#define TASK_TRIGGER_FEUCHTE_PLUS8 18
#define TASK_TRIGGER_FEUCHTE_MINUS1 19
#define TASK_TRIGGER_FEUCHTE_MINUS2 20
#define TASK_TRIGGER_FEUCHTE_MINUS3 21
#define TASK_TRIGGER_FEUCHTE_MINUS4 22
#define TASK_TRIGGER_FEUCHTE_MINUS5 23
#define TASK_TRIGGER_FEUCHTE_MINUS6 24
#define TASK_TRIGGER_FEUCHTE_MINUS7 25
#define TASK_TRIGGER_FEUCHTE_MINUS8 26
#define TASK_TRIGGER_MQTT 30
#define TASK_TRIGGER_VALUE_MIN 31
extern float temp_on, temp_off;

//

// Targets
#define TASK_TARGET_IDLE 0
#define TASK_TARGET_RELAIS1 1
#define TASK_TARGET_RELAIS2 2
#define TASK_TARGET_DIMMER 3 // IRF520
#define TASK_TARGET_SERVO 4
#define TASK_TARGET_FEUCHTE1 5
#define TASK_TARGET_FEUCHTE2 6
#define TASK_TARGET_RELAIS3 7
#define TASK_TARGET_RELAIS4 8
#define TASK_TARGET_RELAIS1_1 9
#define TASK_TARGET_RELAIS1_2 10
#define TASK_TARGET_RELAIS1_3 11
#define TASK_TARGET_RELAIS1_4 12
#define TASK_TARGET_RELAIS1_5 13
#define TASK_TARGET_RELAIS1_6 14
#define TASK_TARGET_RELAIS1_7 15
#define TASK_TARGET_RELAIS1_8 16
// Try to use normal rexevents target now

#define TASK_TARGET_THERMOSTAT 32

#define TASK_TARGET_REBOOT 255

// Messwert QUELLEN
#define TASK_SOURCE_LESS_VBAT1 0
#define TASK_SOURCE_LESS_VBAT2 1
#define TASK_SOURCE_LESS_VBAT3 2
#define TASK_SOURCE_LESS_AINV 3
#define TASK_SOURCE_MORE_VBAT1 4
#define TASK_SOURCE_MORE_VBAT2 5
#define TASK_SOURCE_MORE_VBAT3 6
#define TASK_SOURCE_MORE_AINV 7
#define TASK_SOURCE_ADC1 8
#define TASK_SOURCE_ADC2 9
#define TASK_SOURCE_ADC3 10
#define TASK_SOURCE_ADC4 11
#define TASK_SOURCE_ADC5 12
#define TASK_SOURCE_ADC6 13
#define TASK_SOURCE_ADC7 14
#define TASK_SOURCE_ADC8 15

// Perepherie
#define TASK_PEREPH_EPEVER_LESS_VBAT 0
#define TASK_PEREPH_EPEVER_LESS_ABAT 1
#define TASK_PEREPH_EPEVER_LESS_VPANEL 2
#define TASK_PEREPH_EPEVER_LESS_APANEL 3
#define TASK_PEREPH_EPEVER_MORE_VBAT 4
#define TASK_PEREPH_EPEVER_MORE_ABAT 5
#define TASK_PEREPH_EPEVER_MORE_VPANEL 6
#define TASK_PEREPH_EPEVER_MORE_APANEL 7

// I2C Atmel328 Slave I2c V2 instructions
#define I2C_CLIENT_SET_RELAIS 48 // 0
#define I2C_CLIENT_SET_SOLAR_VOLT 49
#define I2C_CLIENT_SET_BAT_VOLT 50
#define I2C_CLIENT_USE_KEYS 51 // disable local usage of keys for Relaisx8
#define I2C_CLIENT_STRING 52
#define I2C_CLIENT_EXT_F411 53 // Für Nucleo STMF411Re as I2Cclient with Display

#if USE_HWCONFIG == 1
// Pin_status used for hardware
#define PS_IN 0
#define PS_PWM 1
#define PS_I2C 2
#define PS_ADC 3
#define PS_RS232 4
#define PS_MOSI 5
#define PS_MISO 6
#define PS_RESERVED 7
#define PS_PWM2 8
#define PS_SCK 9
#define PS_SS 10
#define PS_DAC 11
#define PS_CAN 12
#define PS_STATE_IS_ON 13
#define PS_HIGH_MODE 14 // Define how connected Relais will work. When set aktiv = HIGH , otherwise ist LOW

// Pinmodes used for hardware , not really used atm but neccessary
#define P_IN 0
#define P_OUT 1
#define P_I2C 2
#define P_ADC 3
#define P_RS232 4
#define P_MOSI 5
#define P_MISO 6
#define P_RESERVED 7
#define P_PWM 8
#define P_SCK 9
#define P_SS 10
#define P_DAC 11
#define P_CAN 12

#define P_STD ((1 << P_IN) | (1 << P_OUT))
#define P_STD32 ((1 << P_IN) | (1 << P_OUT) | (1 << P_ADC) | (1 << P_I2C) | (1 << P_RS232))

#ifdef ARDUINO_ARCH_ESP8266
#define MCU_PINS 18
#elif defined ARDUINO_ARCH_ESP32
#define MCU_PINS 38
#else
#define MCU_PINS 69 // Mega & DUE
#endif
#define PIRx3_PIR1_PIN 4
#define PIRx3_PIR2_PIN 4
#define PIRx3_PIR3_PIN 4
#define PIRx3_LIGHTSENSOR 4

// Button istate flags
#define BUTTON_ISTATE 0
#define BUTTON_IS_ON 1
#define BUTTON_IS_SWITCH 2
#define BUTTON_IS_UNVISIBLE 3
#define BUTTON_IS_IMAGE 4
#define BUTTON_IS_ENEMY 5
#define BUTTON_IS_TRANSPARENT 6
#define BUTTON_IS_OBJECT 7

struct pinass
{
  long pin_mode;
  byte assigend_pin; // HW Pin GPIO
  char descr[12];
  //  String descr;
  u16_t pin_status;
  int pin_res;
};
// Caption/Description for Buttons
struct hw_config
{
  String descr;
  //  int plist[];
};
// const char P_SET1[] PROGMEM

extern pinass hw_mcu[];
#endif
// PINASS HWCONFIG
struct _rtask
{

  int16_t run_flag = 8;                                // TASK_IS_PAUSED;      //2
  int16_t action = 0, target = 0, id = 1;              // 4
  int16_t trigger = TASK_TRIGGER_TIMER;                // Timer or other device or perhaps other values
  int8_t start_hour = 0, start_min = 0, start_sec = 0; // 12
  int8_t end_hour = 0, end_min = 0, end_sec = 0;       // 18
  int16_t value = 0;
  float dim_step = 0.0; // 22
  _rtask *next = NULL, *prev = NULL;
};
// extern double stellmotor_temp_an,stellmotor_temp_aus;

struct page_member
{
  int field_typ = 0;
  int field_flags = 0;
  char field_name[24];
  char action[32];
};
#define PAGE_MAX 12
struct page
{
  int member_cnt = 1;
  page_member members[PAGE_MAX];
};
extern page seite;

#define AB_DATA_INT 0
#define AB_DATA_FLOAT 1
#define AB_DATA_STRING 2
#define AB_DATA_xx 3

class mqtt_callbacklist
{
public:
  int config_id = 0, id = 0; // Config Bit and flag for ext or normal station_config
  int data_typ = AB_DATA_INT;
  char topic[92];

  void new_topic(char *ntopic, int nid)
  {
    // topic=(char *) malloc(strlen(ntopic)+1);
    strcpy(topic, ntopic);
    id = nid;
  }
  void new_topic(char *ntopic, int nid, int dtyp)
  {
    new_topic(ntopic, nid);
    data_typ = dtyp;
  }
};

extern mqtt_callbacklist mqttliste[16];
extern int mqttmembercnt;
extern char *mqtt_id2text(int mid, char *dumsel);

#if (defined MAX_PORTEXPANDER)
#include <Adafruit_MCP23X08.h>
#include <Adafruit_MCP23X17.h>
#include "PCF8575.h"
#include <Adafruit_ADS1x15.h>
#include "PCF8574.h"

#define PORTEXPANDER_PORTDEVICETYP_PCF8575 0
#define PORTEXPANDER_PORTDEVICETYP_MCP23X17 1
#define PORTEXPANDER_PORTDEVICETYP_ADS1115 2
#define PORTEXPANDER_PORTDEVICETYP_PCF8574 3

#define PORTEXPANDER_PORTBIT_IS_INPUT 0
#define PORTEXPANDER_PORTBIT_IS_OUTPUT 1
#define PORTEXPANDER_PORTBIT_IS_ANALOG 2
struct PortExpander
{

  int device_addr = 0x20;
  int port_devicetyp = PORTEXPANDER_PORTDEVICETYP_PCF8574; //
  pinass ports[16];
};

extern PortExpander *extPorts[MAX_PORTEXPANDER], expanderports[MAX_PORTEXPANDER]; // max 8 Portexpander

#endif
extern void portexp_set(int target, int value); // Spezial for TASK

extern int volt_value, volt2_value, volt3_value, is_running_at24;
extern float voltage1, voltage2, voltage24_on, voltage24_off;
extern float voltage_calc(int adc_value);
extern int switch_over_batterie(float act_volt);

extern void ble_setup();
extern byte ds1820_discover();
// Check THIS
extern void oled_V2_setup();
extern void oled_V2_loop();
extern int kb_keycode, kb_modi;
extern float analog_values[ACTIVE_ADCS];
extern float analog_calibrate[ACTIVE_ADCS];
extern float analog_multi[ACTIVE_ADCS];
extern float analog_printables[ACTIVE_ADCS];

extern char mqtt_server[];

extern Dusk2Dawn myhome;

extern String alexa_dev1;
extern String alexa_dev2;
extern String alexa_dev3;
extern String alexa_dev4;
// extern String ChipID;
#define MAX_TASK 100

extern _rtask task_list; // Standard TASK
extern int check_bootup_task_machine();
extern void task_set_sunrise_and_dawn();
extern int get_http_file(char *target,char *myuri);
extern void webserver_start();
extern void sw_relais1_onoff(int ostate);
extern void sw_relais2_onoff(int ostate);
extern void sw_relais3_onoff(int ostate);
extern void sw_relais4_onoff(int ostate);
extern void portexp_set(int add, int port, byte value);
extern bool portexp_get(int add, int port);
extern void portexp_getall(int addr);
extern void portext_loop();
extern int sensor_has_changed;
extern int relais2_man_set;
extern int rel_timer;
// extern SimpleTimer rs485timer;
extern uint64_t Char_to_Bit64(char *fb_buffer);
extern void ventil_set(int pos);
extern void rex_http_response(int eventid, String sCmd);
extern void rex_http_response(char *sCmd);
extern int check_ccserial();
// EPEVER
extern float ctemp, bvoltage, battChargeCurrent, btemp, bremaining, lpower, lcurrent, pvvoltage, pvcurrent, pvpower;
extern float batt_type, batt_cap, batt_highdisc, batt_chargelimit, batt_overvoltrecon, batt_equalvolt, batt_boostvolt, batt_floatvolt, batt_boostrecon;
extern float batt_lowvoltrecon, batt_undervoltrecon, batt_undervoltwarn, batt_lowvoltdisc;
extern bool rs485DataReceived;
extern int pinmode[];
extern int solar_automode;
extern void rs485_setup();
extern void joysetup();
extern void joyloop();
// 
#if USE_ALEXA == 1

#include "EspalexaDevice.h"
#include "Espalexa.h"
extern void wemos_setup();
extern void wemos_loop();
extern int alexa_search;
extern Espalexa espalexa;
#endif

extern void P4_network_init();
// EMAIL
extern String sender_email, sender_pass, smtp_host, receiver_email;
void CCstart(), CCloop();
void CCsend(char *daten);
void CCsend(byte *daten, int len);
int CCread();
extern void test_Audio();
// Common
extern byte relais1_port, relais2_port, relais3_port, relais4_port, switch1_port, switch2_port, pir_port, irf520_port;

extern char raum[];
extern char time_server[];
extern int task_web_alert;
extern String webalert_str;
extern int task_anzahl;
extern int wire_is_init;
extern int cur_temp_set;
extern int station_typ;
// extern volatile long long station_config;   // 64 Bit to store the configured items bitwise
extern volatile uint64_t station_config, ext_station_config, loaded_station_config; // 64 Bit to store the configured items bitwise
extern int servopos;
extern int irfpos;
extern int http_refresh;
extern int Sunset, Sunrise;
extern void I2C_init(int sda, int scl);
extern onewiredevice onewirepool[];
extern char mqtt_extern_sensor[], mqtt_intern_sensor[];
extern float extern_temp, intern_temp;
extern void rex_web();
extern void read_ds1820();
extern void mqtt_loop(uint64_t station_config);
extern void mqtt_setup(), init_psram(), tft_diashow();
extern void mqtt_send_mess(char *target, char *mess);
extern void mqtt_send(int mess_typ);
extern void mqtt_send(int mess_typ, char *maschine);
void mqtt_send4remote(char *subscr, char *mess);
void mqtt_publish(char *subsrc, char *mess);
#define MAX_TOPIC_LEN 92
extern void rexota_setup();
extern void rexota_loop();
extern void timer_setup();
extern byte onewires_found;
extern void spiffs_setup();
extern void servo_setup();
extern void servo_pos(int pos);
extern void servo_smoothpos(int pos);
extern void setup_variables();
extern void open_window(int pos);
extern int build_typ;
extern void I2C_scan();
extern void I2C_read_client(int client_id);
extern void I2C_write_client(char *cstring);
extern void oled_setup();
extern void oled_loop();
extern bool saveConfig();
extern void turn_once(signed int turns);
extern void OLED_booting_mess(char *hum);
extern void bmp_diashow();
extern bool loadTasks();
extern bool saveTasks();
extern void task_set_starttime(_rtask *rtemp, char *istring);
extern void task_set_endtime(_rtask *rtemp, char *istring);
extern void task_set_value(_rtask *rtemp, char *istring);
extern void task_set_target(_rtask *rtemp, char *istring);
extern int new_task(_rtask *rtempo, int taskid);
extern int delete_task(int taskid);
extern _rtask *find_taskid(int taskid);
extern int task_machine();
extern void set_temp(int temp);
extern void I2C_write_specific_client(char *cstring, byte i2c_addr);
extern void switch_relaisx8(int iport, int ivalue);
extern void admin_event(int id);
extern void admin_setaction(int eventid, char *adresse);
extern bool dst;
extern void Audio_loop();
extern void es8311_lauter();
extern void es8311_leiser();
extern void audio_web_radio();
extern int active_adcs;
extern float stellmotor_temp_an, stellmotor_temp_aus;
extern float stellmotor_night_temp_an, stellmotor_night_temp_aus;
extern int fenster_change;
extern int tft_rotation;
extern int freeMemory();
extern String infotext;
extern IPAddress myIP, sqlserverIP, myGW, mySN;
extern IPAddress myDNS;
extern IPAddress myWiFiIP;
extern void https_setup();
extern void https_loop();
extern void c3loop();
extern void c3setup();
extern void rtc_setup();
extern void rtc_loop();
extern void serial_loop();
extern char *freemem(char *dumfrosch);
void tft_temp();
void tft_clock();
#if (USE_LVGL)
// LVGL Grafiklib
bool lvgl_port_lock(int timeout_ms);
void lvgl_port_unlock(void);
extern uint8_t *jpg_buffer;
extern uint32_t jpg_size;
extern void Rex_flush_Monitor();
extern "C" void lv_diashow( int x);
//#include "esp_lcd_panel_io.h"
//#include "esp_lcd_panel_ops.h"
//#include "esp_lcd_mipi_dsi.h"
#include "esp_cache.h"
#include "esp_heap_caps.h"
#include "esp_private/esp_cache_private.h"
#if (USE_ST7701)
#include "lvgl_mipi/touch/esp_lcd_touch_gt911.h"
#include "lvgl_mipi/lcd/esp_lcd_st7701.h"
#elif (USE_JC8012)
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_mipi_dsi.h"
#include "lvgl_mipi/touch/esp_lcd_touch_gsl3680.h"
#include "lvgl_mipi/lcd/esp_lcd_jd9365.h"
extern esp_lcd_panel_handle_t disp_panel;
extern esp_lcd_panel_io_handle_t my_tp_io_handle;
extern esp_lcd_touch_handle_t my_tp_handle;
#endif

extern void lvgl_set_brightness(int x);
extern void lv_example_tjpgd_12(void);
extern void rex_lvgl_temp_chart();
extern void rex_lvgl_chart_add_data();
extern void rex_lvgl_temp_chart_out(), rex_lvgl_check_charts();
extern void rex_lvgl_write_charts_data(char *filename);
extern void rex_lvgl_read_charts_data(char *filename), rex_lvgl_switch_series();
extern lv_obj_t *rex_lvgl_display_banner(char *text, int posx, int posy, int wid, int hei, lv_palette_t color, lv_palette_t bgcolor);

// #include "lvgl_port_v9.h"
extern lv_subject_t lvgl_button1;
extern lv_subject_t lvgl_button2;
extern lv_subject_t lvgl_button3;
extern lv_subject_t lvgl_button4;
extern lv_obj_t *extern_temp_obj, *innen_temp_obj, *clock_obj, *checkbox_obj;
void rex_lvgl_button_handler();
extern lv_obj_t *Monitor_obj, *windowsText_obj, *memory_obj,*psram_obj;
extern void Rex_an_Monitor(char *newtext);
extern void rex_lvgl_tempcharadd(float temp);
extern void rex_lvgl_memory();
void rex_lvgl_write_daily_data();
// extern void rex_lvgl_display_box(char *text ,int posx,int posy, int wid,int hei,lv_palette_t color,lv_palette_t bgcolor);
extern lv_obj_t *rex_lvgl_display_box(char *label, char *text, int posx, int posy, int wid, int hei, lv_palette_t color, lv_palette_t bgcolor);
void rex_lvgl_init(void);
void rex_lvgl_mainapp(void);
extern void load_image_from_sd(const char *filename, int x, int y);
extern void tft4840lvgl_setup();
extern void lvgl_loop();

extern void rex_lvgl_clock();
extern void rss_loop(), rss_setup();

#define REX_HC_STATE_UNDEFINED -1
#define REX_HC_STATE_UNCHECKED 0
#define REX_HC_STATE_CHECKED 1
#define REX_HC_STATE_INITIALIZED 2

#define MAXVARIOTEMPS 5
#define REX_LVGL_MQTT_BUTTONS 2
extern float variotemp[MAXVARIOTEMPS];
extern char mqtt_variotemp[MAXVARIOTEMPS][80];
extern lv_obj_t *variotemp_obj[MAXVARIOTEMPS];
extern lv_obj_t *cb1;
extern lv_obj_t *checkbtns[4];
extern int rex_lvgl_mqtt_aktualisiert;
extern void jd9165_setup();
void CSI_CAM_setup();
void CSI_CAM_loop();
void gfx_loop();
void rex_lvgl_touch_init();
void my_touchpad_read(lv_indev_t *indev_driver, lv_indev_data_t *data);


class hardcoded_lvgl_buttons
{
private:
  lv_subject_t *lvgl_button_subject = NULL;
  lv_obj_t *chkbox = NULL;
  char mqtt_source[80], mqtt_target[80];
  int state = REX_HC_STATE_UNDEFINED;

public:
  hardcoded_lvgl_buttons()
  {
  }

  int getstate()
  {
    return state;
  }

  char *target()
  {
    return mqtt_target;
  }

  lv_obj_t *checkbox_obj()
  {
    return (chkbox);
  }

  void setstate(int numi)
  {
    state = numi;
    //   if (lvgl_port_lock(-1))
    {
      lvgl_button_subject->value.num = numi;
      //     lvgl_port_unlock();
    }
    //  lvgl_button_subject->notify_restart_query = 0;
  }

  char *source()
  {
    return mqtt_source;
  }

  hardcoded_lvgl_buttons(lv_subject_t *butti, char *source, char *target)
  {
    lvgl_button_subject = butti;
    strncpy(mqtt_source, source, 79);
    strncpy(mqtt_target, target, 79);
    setstate(REX_HC_STATE_INITIALIZED);
  }

  void begin(lv_obj_t *obj, lv_subject_t *butti, char *source, char *target)
  {
    chkbox = obj;
    lvgl_button_subject = butti;
    strncpy(mqtt_source, source, 79);
    strncpy(mqtt_target, target, 79);
    setstate(REX_HC_STATE_INITIALIZED);
  }

  void begin(lv_subject_t *butti, char *source, char *target)
  {
    lvgl_button_subject = butti;
    strncpy(mqtt_source, source, 79);
    strncpy(mqtt_target, target, 79);
    setstate(REX_HC_STATE_INITIALIZED);
  }

  uint32_t num()
  {
    return lvgl_button_subject->value.num;
  }

  int read_num_ifchanged_andset()
  {
    if (getstate() == REX_HC_STATE_UNDEFINED)
      return -1;
    if (lvgl_button_subject->prev_value.num != lvgl_button_subject->value.num)
    {
      lvgl_button_subject->prev_value.num = lvgl_button_subject->value.num;
      setstate(num());
      return lvgl_button_subject->value.num;
    }
    else
      return -1; // not changed
  }

  int read_num_ifchanged()
  {
    if (getstate() == REX_HC_STATE_UNDEFINED)
      return -1;
    if (lvgl_button_subject->prev_value.num != lvgl_button_subject->value.num)
    {
      //           lvgl_button_subject->prev_value.num = lvgl_button_subject->value.num;
      return lvgl_button_subject->value.num;
    }
    else
      return -1; // not changed
  }
};

extern hardcoded_lvgl_buttons rex_lvgl_buttons[REX_LVGL_MQTT_BUTTONS];

extern char STDCHARTS[];
extern void rex_lvgl_init_charts(),lv_example_win();
#endif
extern void restart();

extern char subbi[];
// WEBRADIO
#define AUDIO_WEBRADIO 0
#define AUDIO_SDCARD 1
extern int audio_input_mode;
extern char last_webradio[];
extern char laststation[];
extern char ID3_TAG[];
extern int volume;
extern int audio_is_stopped;
extern int touch_inverted;
extern int selected_port;
extern String escapedMac;
extern byte mac[];
extern byte mqtt_is_off;
void i2c_ADC_read();
extern void webserial_setup();
extern void webserial_print(char data);
extern void webserial_print(char *data);
extern char webserial_address[];
extern String bueffel;
extern String machine;
extern byte buffcnt;
extern int ws_x;
extern void cam_setup();
extern void cam_loop();
extern void I2C_check_relais();
extern byte power_is_ok; // genug Spannung auf 24 Volt Leitung
extern volatile int mqttcallback_isrunning;
extern void remstat_set_chipid(rem_stat *remsi);
extern void remstat_set_IP(rem_stat *remsi);
extern rem_stat *find_rem_stat(rem_stat *remsi);
extern rem_stat *find_rem_statm(char *name);
extern rem_stat *new_rem_stat(rem_stat *remsi);
extern rem_stat *new_rem_stat(char *name);
extern rem_stat *new_rem_stat(char *machine, char *iraum);
extern void remstat_set_device(rem_stat *remsi, werte *remwert);
extern rem_stat *find_or_create_rem_stat(rem_stat *remsi);
extern rem_stat *find_or_create_rem_stat(char *name);
extern char subscribe_root[];
extern int remstat_subpage;
extern touch_btn *btn_base;
extern touch_btn *DesktopAddTouchBtn(int ix, int iy, int iw, int ih, int color_active, int color_inactive);
extern touch_btn *DesktopAddTouchBtn();
extern bool DesktopSaveTouchBtn();
extern void DesktopDelTouchBtn();
extern bool DesktopLoadTouchBtn();
extern touch_btn *desktop;
extern touch_btn *btn_base;
extern int repaint_buttons;
extern int nhour, nmin, dhour, dmin;
extern byte heizungs_check;
extern byte sd_miso, sd_mosi, sd_cs, sd_sclk;
// extern String list_of_files;
extern void listDir(fs::FS &fs, char *dirname, char *wildcard, uint8_t levels);
extern void listDir(fs::FS &fs, const char *dirname, uint8_t levels);
// extern void readIRCodes(fs::FS &fs,const char * path);
extern int file_event, ir_event;
extern char file_filter[];
extern void ir_buttons_event(int eventid);
extern byte ir_send_port, ir_recv_port;
extern void ir_programm(), ir_programm(int eventid), ir_button_rename(int eventid, char *mess);
extern byte pir1_port, pir2_port, pir3_port;
extern int htmlmessage;
extern void rex_htmlmess(String mess);
extern fs::FS ACTIVE_DISK;
extern uint32_t deepsleep_timer;
extern void tft_helligkeit(int brwert);
#define BUTTON_PIN_BITMASK 0x000000000 // 2^33 in hex
#ifdef ARDUINO_ARCH_ESP32
extern RTC_DATA_ATTR int bootCount;
#endif
extern uint32_t deepsleep_timer;
extern int tft_brightness;
extern bool gt911_getTouch(uint32_t *x, uint32_t *y); // Multitouch 5 point . 1 touch point as result
extern byte gameisrunning;
extern void games_setup();
extern bool game_loop();
extern void filemgr_loop();
extern void filelist_select(int eventid, int deviceid);
extern ONEW1_mess *onewire1, *onewire2, *externtemp;
// extern int  drawBmpSD(const char *filename, int16_t x, int16_t y);
//extern int touchi_x, touchi_y;
extern void clock_setup();
extern void tetris_setup(), starship_setup();
extern int tetris_loop(), starship_loop();
extern char *topiclist[128];
extern int mqtt_topics;
extern void html_mqtt_list(_rtask *rtemp);
#define MAXFILES 1024
extern char *filos[MAXFILES]; // Pointer for 1024 Files
extern uint16_t filecnt;
extern char *buffelbuff;
extern void add_filename(char *fname, int fsize, int typ);
extern void reset_filename(char *pathname);
extern void video_setup();
extern int touchi_x, touchi_y;
extern int redraw_watch, filemode;
extern void admin_setname(int eventid, char *adresse);
extern char ChipID[];
extern void hw_set_descr(int porti, String bes);
extern int relais1_onoff, relais2_onoff, relais3_onoff, relais4_onoff;
extern long pir_tim, pir_delay;
extern void html_InputStringField(char *Name, String preset, int retcode, int modus);
extern void scanPorts();
extern void post_data(String target, String message);
extern void html_admin();
extern void ads_setup(void);
extern int ads_initloop();
extern int ads_loop();
extern void i2c_ADC_init();
extern void i2c_ADC_read();
extern void check_notfallAUS();
extern byte admin_editmode;
extern long adc_value;
extern uint32_t fingerprint_timer;
extern volatile int ventil_stand;
extern long grenzwert;
extern int max_pow, ventil_unit;
extern int window_status, close_valve, open_valve;
extern int station_typ;
extern int extern_sensor;
extern int color;
extern int messwert[];
extern int state_2b1, state_2b2, state_3b1, state_3b2, state_3b3;
extern bool removeTaskFile();
extern void DrawDesktopBtn(int num);
extern void task_set_action(_rtask *rtemp, char *istring);
extern void task_set_value(_rtask *rtemp, char *istring);
extern void task_set_trigger(_rtask *rtemp, char *istring);
extern void task_set_target(_rtask *rtemp, char *istring);
extern void task_set_endtime(_rtask *rtemp, char *istring);
extern void turn_degrees(signed int winkel);
extern int servo_max;
extern void settimeoffset(int offi);
extern bool saveEmail();
extern int email_is_active;
extern void motor_control(char direc);
extern void send_emailconfig();
extern int servo_max, servo_min;
extern unsigned long ulReqcount, ulReconncount;
extern String new_ssid, new_pass;
extern String machine;
extern int keyIndex; // your network key Index number
extern int redbluetemp, is_beeping, alarm_isoff;
extern const int BEEPER;
extern int load_html, servopos, irfpos, cur_diff, luupi;
extern int osec, o_hour, multi_adc_is_up;
extern int station_wifi_mode; // Station 1 == AP
extern byte logmodus;
extern int solar_automode;
extern const int stepsPerRevolution;
extern long disp_switch;
extern rem_stat nrf_stats;
extern int stations_cnt;
extern long secure_millis;  // Used for Rollo Relais timeout
extern long secure_timeout; // Timeout
extern long kellertuertimer;
extern int kellertuerstatus;
extern int r_x, b_x, g_x, rgb_flow;
extern int pir1_detect, pir2_detect, pir3_detect, pir_detect;
extern int light_value;
#define LIGHT_ON_VALUE 25
extern int relais1_man_set, relais2_man_set;
extern int relais3_man_set, relais4_man_set;
extern int pir_on;
extern unsigned long mqtt_sleep, ds_1820_millis;
extern int rbytes, xx, old_ventil, o_2b1, o_2b2;
extern int o_3b1, o_3b3, o_3b2;
extern signed long rvalue;
extern long cur_control;
// extern char recv;
extern char rstring[];
extern int xc, wifi_retries;
extern long looping;
extern int httptest;
extern int oomin;
extern long ads_timer;
extern long AP_ticker;
extern void check_motor_toogle();
extern char ssid[];
extern char password[];
extern char ip_address[];
extern int sensor_has_changed, motor_toggle;
extern String HOSTNAME;
extern int alexa_search;
extern void play_httpvideo();
extern int load_html, servopos, irfpos;
extern signed long cur_ref; // ADC REF Value to determine if overloaded -> motor Control
extern int cur_diff;
extern bool DesktopReLoad();
extern void Remstat_DelStation();
extern bool removeConfig();
extern bool saveHW();
extern bool loadHW();
extern bool removeHW();
extern void stellmotor_night_time(char *scmd);
extern void stellmotor_day_time(char *scmd);
extern int smooth_close(int pos);
extern void force_close_ventil();
extern int calibrate_radiator_valve_phase2();
extern int calibrate_radiator_valve();
extern void dst_check();
extern void touchbtn_control(int eventid, String istring);
extern int avrg_sensor();
extern void pcf_2_setup();
extern void load_filelist();
void lovyan_lvgl_setup();
void lovyan_lvgl_loop();
extern void remstat_control(int eventid);
extern void reboot();
extern void Bit64_to_char(uint64_t tmp_conf, char *dumsel);
extern void remstat_set_runtime(rem_stat *remsi);
// extern lgfx::LGFX_Device tft;
extern void remstat_set_config(rem_stat *remsi);
extern void remstat_set_ext_config(rem_stat *remsi);
extern void switch_i2c_relaisx8(byte iport, byte imode, int modus);
extern bool ts_loop();
extern void pulse_up(), pulse_down(), setup(), tft_loop(), ftp_loop(), udp_loop(), ntp_run();
extern void mqtt_client_loop(), ftp_init(), udp_setup(), sd_setup(), tft_setup(), onewire_init();
extern bool loadEmail(), saveInfo();
extern void onewire_store(), check_if_exist_I2C();
extern void html_std_POST_button(String caption, String post_code, int retcode, String color);
extern bool savePages(String filename);
extern char relais_name[][16];
extern void sendmail(String Betreff, String Mailtext), ntp_setup();
extern int relais_cnt;
extern bool I2C_check_adc(), loadPorts(), savePorts();
extern void check_if_exist_I2C_www(), html_i2c(), ntp_update();
extern rem_stat *rem_station, *rem_base;
extern hw_config hw_stationconfig[];
extern void mqtt_status_mess(char *mess), pcf_setup(), pcf_loop();
extern bool loadPages(String filename);
extern void create_initial_rem_station_entry(), check_stellmotor(), secure_off(), one_rex_web();
extern void stationconfig(), newire_store_reset(), onewire_store_reset(), disp_voltage_i2c(float volt1, float volt2);
extern void html_target_list(_rtask *rtemp);
extern int dimmer(_rtask *rtemp);
extern void http_getDir(String target, String message);
void http_CAMStream(char *url);
extern uint8_t *cambuffer;
extern IPAddress cam1_ip,cam2_ip;
extern int cambufflen;
void rex_lvgl_CAM_show();
extern int initmode, print_wakeup_reason();
extern void rs485_loop(), check_switchover();
extern byte sleepmode;
extern void DesktopTouchBtn(), redraw_buttons(), ir_init(), WiFiStart();
extern bool has_psram, load_IR(), save_IR(char *dumsel), save_IR(), load_IR(char *dumsel);
extern void audio_switch_source(), audio_onoffA(), audio_onoff(), audio_PA_vol_minus(), audio_PA_vol_plus(), radio_but2(), audio_loop(), radio_setup(),audio_DEV_vol_minus(), audio_DEV_vol_plus(),audio_stop();
extern void audio_PA_setvolume(int value),audio_DEV_setvolume(int value),audio_next_song_from_sd();
extern void audio_next_audio_web_radio(), audio_last_audio_web_radio(), audio_PA_mute(), webradio_seturl(char *url),audio_pauseplay();
extern void rex_lvgl_nowplaying(char *newtext);
extern bool audio_isrunning();
extern int es_volume;
void kb1_setup(), kb_loop();
void usb_setup();
// extern touch_btn tbuttons[];  // old usage  // Old version
extern void DrawSetBtnState(int num, int state);
extern void np_setup();
extern long i2ctimer;
extern int i2ctimer_clock;
extern void set_i2c_graphic();
extern bool I2C_check_status();
extern bool I2C_client_check();
extern void I2C_write_command(byte com1, byte com2, byte i2c_selektor);
extern void DesktopStoreBtn();
extern char *name_to_ip(char *name);
extern bool portexpander_setup();
extern void lan8720_setup();
extern void I2C_init();
extern float adc_delimiter[];
extern bool eth_connected;
extern WiFiUDP Udp, REXUdp;
#if BUILD_SYS == SYS_SOLAR2
#define MAX_BTN 8 // Anzahl TFT Touchbuttons // Old version
#else
#define MAX_BTN 20 // Anzahl TFT Touchbuttons // Old version
#endif
// LTE
extern char lte_nummer[16];
extern String lte_sms_text;
extern void sms_send(char *nummer, String smstext);
extern void lte_loop(), lte_setup(), sent_sms();
// SQL
extern void sqlloop(), sqlsetup();
extern void SQL_InsertRemoteData(rem_stat *remsi, werte *remwert);
extern bool SQL_SensorData(char *stname, char *IP, char *devicename, char *wert, int updateonly = 0);
extern bool SQL_Logger(char *stname, char *devicename, char *wert);
extern bool SQL_CreateCheckNewStation(rem_stat *remsi);
extern bool SQLCreateLoggerTable();
extern char default_database[];
extern uint16_t sqlport;
extern char sqluser[];
extern char sqlpassword[];
extern void handledbRoot(const char *db_name, const char *sql);
extern int openDb(const char *filename);

extern void psram_reload_bg();
extern long prell_cntdwn;
#if OLED_CONSOLE
void OLED_console(char zch);
#endif
extern int i2c_remote_config;
extern void eyes_setup(), eyes_loop(), initEyes(), user_setup(), updateEye(), esn160_setup(), esn160_loop();
extern void split(      // Subdivides motion path into two sub-paths w/randimization
    int16_t startValue, // Iris scale value (IRIS_MIN to IRIS_MAX) at start
    int16_t endValue,   // Iris scale value at end
    uint32_t startTime, // micros() at start
    int32_t duration,   // Start-to-end time, in microseconds
    int16_t range);

#define PS_ON 0
#define PS_OUTPUT 1
#include "tft_device.h"
// ****************** BLUETOOTH  **********************
// #define HAS_BLUETOOTH_SERIAL 0
#if HAS_BLUETOOTH_SERIAL == 1
#include "BluetoothSerial.h"
extern BluetoothSerial SerialBT;
#endif
void fingerreaderloop();
void newfinger(int id);

extern void lv_example_tjpgd_1(void);

#ifdef ARDUINO_ARCH_ESP8266
#define PLATFORM "ESP8266"
#elif defined ARDUINO_ARCH_ESP32
#define PLATFORM "ESP32"
#endif
extern int esn160_humi, esn160_co2, esn160_tvoc, esn160_aqi;
extern float esn160_temp;
extern void tft_esn160();
extern void task_exec(_rtask *rtemp);
extern void switch_matched(_rtask *rtemp);
extern int rex_switchON(int number), rex_switchOFF(int number);
#if STATIONTYP == WITTYCLOUD
#define ASK_TX_PIN 0 // Dummy PIN , not functional
#else
#define ASK_TX_PIN 4
#endif
#define ASK_RX_PIN 0 // GPIO0

struct rc_switches
{
  int code_length;
  int protocol_typ;
  long pulse_length;
  bool onoff;
  unsigned long socketcode_on;
  unsigned long socketcode_off;
};

extern rc_switches rex_switches[]; /// Set to 12 on default
extern void DrawTouchBtn(int num);
extern uint8_t portArray[];
extern String portMap[];
#include "PCF8574.h"
// Set i2c address
extern PCF8574 pcf8574;
extern PCF8574 pcf8574_2;
// Achtung , nicht getestet die P?
#define P0 0
#define P1 1
#define P2 2
#define P3 3
#define P4 4
#define P5 5
#define P6 6
#define P7 7
extern TwoWire XTRAWire;

//// I2C Client communication Part , ACHTUNG : mit Client synchron halten

// I2C Atmel328/Nucleo Slave I2c V2 instructions
#define I2C_CLIENT_SET_RELAIS 48 // 0
#define I2C_CLIENT_SET_SOLAR_VOLT 49
#define I2C_CLIENT_SET_BAT_VOLT 50
#define I2C_CLIENT_USE_KEYS 51 // disable local usage of keys for Relaisx8
#define I2C_CLIENT_STRING 52
#define I2C_CLIENT_EXT_F411 53 // Für Nucleo STMF411Re as I2Cclient with Display
#define I2C_CLIENT_STATUS 54
#define EXTDATA_COMMAND 55

// Client Status , features des client
#define I2C_CLIENT_HAS_RELAISx8 1
#define I2C_CLIENT_HAS_TMC1680 2
#define I2C_CLIENT_HAS_TFT 3
#define I2C_CLIENT_HAS_ADC 4
#define I2C_CLIENT_HAS_TOUCH 5
// 1-xxx Counter EXT Typ
#define EXDATA_BUTTON 1
#define EXDATA_DISPLAY 2
#define EXDATA_TEXT 3
// #define EXTDATA_COMMAND 4       // like Clearscreen, redraw
#define EXDATA_SIM_BUTTON 5 // copy of last button

// commands
#define TFT_CLEAR 1
#define TFT_REDRAW 2

// 0-7 Bits
#define TYP_BUTTON 0
#define TYP_INFO 1
#define TYP_BLINK 2
// 0-7 Bits
#define STAT_ACTIVE 0

#define MAX_EXT 32

// Delimiter defines ADS1015
// V= Volt A=AMPERE
// B=BAT  P=PANEL U=INVERTER, Out
#define M_VB_MIN 0
#define M_VB_MAX 1
#define M_AB_MIN 2
#define M_AB_MAX 3
#define M_VP_MIN 4
#define M_VP_MAX 5
#define M_AP_MIN 6
#define M_AP_MAX 7
#define M_VU_MIN 8
#define M_VU_MAX 9
#define M_AU_MIN 10
#define M_AU_MAX 11
//

struct ext_i2c_data // Strukture sollte unter 32 bytes bleiben , I2C
{
  byte type = EXDATA_BUTTON, status = STAT_ACTIVE, window = I2C_CLIENT_EXT_F411;
  uint16_t xpos, ypos, tcolor, actionid, len, wid, bgcolor;
  byte tzize, nummer;
  char text[10];
};

void init_fingerprintreader();
bool fingerloop();
extern char *datum();
extern bool DesktopSendTextToRemote(int ix, int iy, int iw, int ih, int itsize, int itcolor, char *text);
extern bool kc868_A16_setup();
extern bool kc868_A6_setup();
extern bool save_ads_config();
extern bool load_ads_config();
extern int adc_data_mode;
extern void I2C_write_client(ext_i2c_data *cstring);
void beeper_set(unsigned long rtime, int interv);
extern void I2C_write_client_text(ext_i2c_data *cstring, char *text);
extern void i2c_rem_clear();
extern void i2c_remotedisplay_init();
extern ext_i2c_data ext_data[];
// extern unsigned char my_p_key[];
// extern unsigned char my_pr_key[];
extern unsigned char *my_p_key;
extern unsigned char *my_pr_key;
extern int p_key_len, pr_key_len;
#define P_KEY_LEN 768 // not sure
extern bool savepub(int plen, int prlen);
extern bool savepub();
extern bool loadpub();
extern bool removepub();
extern void rfsetup(), rfloop();
extern hw_config hw_ext_stationconfig[];
extern void check_for_new_station(rem_stat *remsi);
extern void html_config();
extern int nrf_ce, nrf_cs;
extern bool rf_handlemqtt(char *daten);
extern byte atohex(char *istring);
extern void tft_value_output(int x, int y, int color, int bgcolor, int bcolor, int fsize, char *text);
//Fingerprintreader

#define FingerDB_IS_UNSET 0
#define FingerDB_IS_SET 1
#define DBCNT 60
class _fingerDB {
public:
int id=0;
char name[16]="";
int status=0;

  bool setfinger(int nid,char *Name)
  {
    if(nid > DBCNT || nid < 1) return false;
    int x=strlen(Name);
    if(!x || x >= 16) return false;
    id=nid;
    strcpy(name,Name);
    status=FingerDB_IS_SET;

  }


  char *getname()
  {
    return name;
  }

  int getstate()
  {
    return status;
  }  
  
  void setstate(int stat)
  {
    status=stat;
  }
};

 extern _fingerDB FingerDB[DBCNT]; 


extern int fingerprint_state;
extern int fingerprint_id;  // Id des aktuelle Prints
bool getnewfinger(int new_id);
void fingerblink(int num,int rate);
#if (HAS_NEOPIXEL)
void MyrgbLedWrite(uint8_t pin, uint8_t red_val, uint8_t green_val, uint8_t blue_val , rgb_led_color_order_t order = RGB_BUILTIN_LED_COLOR_ORDER);
#endif
extern int rgb_r,rgb_g,rgb_b;
#define JBUFFERSIZE   100
struct _bilder {
  uint8_t * imagebuffer;
  uint32_t imagesize=0;
};

extern _bilder images[JBUFFERSIZE];

// Remote Farben für I2C Display
#define REM_BLACK 0x0000
#define REM_BLUE 0x001F
#define REM_RED 0xF800
#define REM_GREEN 0x07E0
#define REM_CYAN 0x07FF
#define REM_MAGENTA 0xF81F
#define REM_YELLOW 0xFFE0
#define REM_WHITE 0xFFFF
#define REM_DARKDARKBLUE 15 //
#define REM_DARKBLUE 400
#define REM_LIGHTBLUE 1023
#define REM_LIGHTLIGHTBLUE 2047
#define REM_OLIVE 1024
#define REM_ORANGE 63500
#define REM_LIGHTORANGE 64589

#include "http_common.h"

#endif // __REX.H
