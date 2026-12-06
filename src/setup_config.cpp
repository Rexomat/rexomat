#include <Arduino.h>
#include "rex.h"
#include "rexevents.h"

#ifdef ARDUINO_ARCH_ESP8266
#include <LittleFS.h>
#else
//  #include <LittleFS.h>
#endif
//*++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// LittleFS & Config & SETUP
volatile uint64_t station_config = 0, loaded_station_config = 0, ext_station_config = 0;
uint32_t deepsleep_timer;
int tft_brightness = 90;
byte onewire_port = CONFIG_1WIRE_DEFAULT_PORT;
byte pir_port = CONFIG_PIR_DEFAULT_PORT, pir1_port = CONFIG_PIR1_DEFAULT_PORT, pir2_port = CONFIG_PIR2_DEFAULT_PORT, pir3_port = CONFIG_PIR3_DEFAULT_PORT;
byte sd_miso = SDCARD_MISO, sd_mosi = SDCARD_MOSI, sd_cs = SDCARD_CS, sd_sclk = SDCARD_SCLK;
byte motor_port1 = CONFIG_MOTOR_DEFAULT_PORT1, motor_port2 = CONFIG_MOTOR_DEFAULT_PORT2, motor_controll;
byte tft_mosi = CONFIG_TFT_DEFAULT_MOSI, tft_miso = CONFIG_TFT_DEFAULT_MISO, tft_dc = CONFIG_TFT_DEFAULT_DC, tft_cs = CONFIG_TFT_DEFAULT_CS, tft_sclk = CONFIG_TFT_DEFAULT_SCLK, tft_rst = CONFIG_TFT_DEFAULT_RST;
byte touch_cs = TOUCH_CS, touch_irq = TOUCH_IRQ, irf520_port = CONFIG_IRF520_PIN;
int file_event;
char file_filter[32] = ".jpg";
byte relais1_port = CONFIG_RELAIS1_1_DEFAULT_PORT, relais2_port = CONFIG_RELAIS1_2_DEFAULT_PORT, relais3_port = CONFIG_RELAIS2_1_DEFAULT_PORT, relais4_port = CONFIG_RELAIS2_2_DEFAULT_PORT;
byte tx433_port, rx433_port;
byte switch_port = CONFIG_SWITCH_DEFAULT_PORT;
byte ir_send_port = IR_TRANSMITTER_LED, ir_recv_port = IR_RECEIVER_LED;
int ir_event = 0;
byte light_sensor;
byte rgbled_port1 = CONFIG_RGBLED_DEFAULT_PORT1, rgbled_port2 = CONFIG_RGBLED_DEFAULT_PORT2, rgbled_port3 = CONFIG_RGBLED_DEFAULT_PORT3;
byte servo_port = CONFIG_SERVO_DEFAULT_PORT;
byte beeper_port = CONFIG_BEEPER_DEFAULT_PORT;
byte switch1_port = CONFIG_2BUTTON_B1, switch2_port = CONFIG_2BUTTON_B2;
int oled_sda = CONFIG_OLED_I2C_SDA, oled_scl = CONFIG_OLED_I2C_SCL, oled_addr = CONFIG_OLED_ADDRESS, buttonx2_1_port = CONFIG_2BUTTON_B1, buttonx2_2_port = CONFIG_2BUTTON_B2;
byte switch_inverted = 0;
int touch_inverted = 0, tft_rotation = 0;
int adc_sleep = ADC_SLEEP;
int http_refresh = 30; // default 30 sec HTTP Refresh
int selected_port;
byte mqtt_is_off = 0;
int mqtt_speed = CONFIG_MQTT_SPEED;
int remstat_subpage;
float extern_temp, intern_temp;
int dbdays=0;
#if (USE_LVGL)
float variotemp[MAXVARIOTEMPS];
char mqtt_variotemp[MAXVARIOTEMPS][80];
#endif

int rgb_r,rgb_g,rgb_b;
int fingerprint_id=1;
float stellmotor_temp_an = 19.0, stellmotor_temp_aus = 21.0;
float stellmotor_night_temp_an = 14.0, stellmotor_night_temp_aus = 16.0;
int htmlmessage = 0;
int nrf_addr = 1, nrf_ce = NRF_CE_PIN, nrf_cs = NRF_CS_PIN;
bool eth_connected = false;
touch_btn *btn_base;
String infotext;
fs::FS ACTIVE_DISK = LittleFS;
dir_struct filelist; // Directory listing
int touchi_x, touchi_y;
int redraw_watch;
int relais1_onoff, relais2_onoff, relais3_onoff, relais4_onoff;
char ssid[16] = MYSSID;
char password[48] = MYPASS;
// redirect RexPrintf to this function for multi message system
uint32_t statusi = 0;
char html_pic_url[32] = "rexknecht.fritz.box";
int filemode = 0;
long prell_cntdwn = 0;
// touch_btn tbuttons[MAX_BTN];  // old usage  // Old version
touch_btn *desktop = NULL;
long i2ctimer;
int i2ctimer_clock = 1000; // sec
#ifdef ARDUINO_ARCH_ESP8266
TwoWire XTRAWire; /// Spezial handling for non STANDARD I2C Ports
#else
TwoWire XTRAWire = TwoWire(0); /// Spezial handling for non STANDARD I2C Ports
#endif
#if BUILD_SYS == SYS_SOLAR2
int pinmap[] = {0, 1, 2, 3, 4, 5, 6, 7};
#else
int pinmap[] = {0, 1, 7, 6, 5, 4, 3, 2};
#endif
int pinmode[16];
int initmode = 0;
int relais_cnt = 8;
char relais_name[][16] = {"12V Light", "Relais 2", "Relais 3", "Relais 4", "Luefter", "220V Switch", "NULL", "NULL", "R9", "R10", "R11", "R12", "R13", "R14", "R15", "R16"};
IPAddress cam1_ip(192,168,2,131),cam2_ip(192,168,2,79);
// Select the IP address according to your local network, just for LAN8270 etc)
// IPAddress myIP(192, 168, 2, 231);
IPAddress myIP(0, 0, 0, 0);
IPAddress sqlserverIP(192, 168, 2, 36);
IPAddress myGW(192, 168, 2, 2);
IPAddress mySN(255, 255, 255, 0);
// Google DNS eth0_server IP
IPAddress myDNS(192, 168, 2, 2);
IPAddress myWiFiIP;
#if (USE_LVGL)
_bilder images[JBUFFERSIZE];
#endif
//#include "driver/i2c_master.h"
//i2c_master_bus_handle_t i2c_handle = NULL; 

void setup_variables()
{
  task_list.id = 0;
}

char *freemem(char *dumfrosch)
{
#if !(ESP8266)  
  sprintf(dumfrosch, "Free Mem:%d Bytes  Free SPIRAM:%d KB", ESP.getFreeHeap(), ESP.getFreePsram() / 1024);
  if (logmodus)
    RexPrintf((char *) "Free Mem:%d Bytes SPIRAM:%d KB", ESP.getFreeHeap(), ESP.getFreePsram() / 1024);
#else
  sprintf(dumfrosch, "Free Mem:%d Bytes ", ESP.getFreeHeap());
  if (logmodus)
    RexPrintf((char *) "Free Mem:%d Bytes", ESP.getFreeHeap());
#endif
  return dumfrosch;

}

byte atohex(char *istring)
{
  byte multi = 16;
  byte erg = 0;
  for (int x = 0; x < 2; x++)
  {
    if (x == 1)
      multi = 1;
    if (istring[x] >= 48 && istring[x] <= 57)
      erg += (istring[x] - 48) * multi;
    else if (istring[x] >= 65 && istring[x] <= 70)
      erg += (istring[x] - 55) * multi;
    else if (istring[x] >= 97 && istring[x] <= 102)
      erg += (istring[x] - 87) * multi;
  }
  return erg;
}

// Covert 64Bit to 16 byte HEX
void Bit64_to_char(uint64_t tmp_conf, char *dumsel)
{
  char hexi[5];
  int x;
  byte resi;
  for (x = 0; x < 8; x++)
  {
    resi = (tmp_conf) >> (8 * x);
    sprintf(hexi, "%.2X", resi);
    dumsel[x * 2] = hexi[0];
    dumsel[(x * 2) + 1] = hexi[1];
  }
  dumsel[x * 2] = 0;
  //  RexPrintfln(dumsel);
}

uint64_t Char_to_Bit64(char *fb_buffer)
{
  char hexi[5];
  byte resi;
  if (strlen(fb_buffer) < 7)
    return 0;
  uint64_t tmp_conf = 0;

  // read 8 Byte "long long" Hex Value
  for (int x1 = 7; x1 >= 0; x1--)
  {

    hexi[0] = fb_buffer[x1 * 2];
    hexi[1] = fb_buffer[(x1 * 2) + 1];
    hexi[2] = 0;
    resi = atohex(hexi);
    tmp_conf += resi;
    if (x1)
      tmp_conf = (tmp_conf) << (8); // Shift to next byte
  }
  return tmp_conf;
}

#if defined ARDUINO_ARCH_SAM_FLASH
#error FLASH
#include <DueFlashStorage.h>
DueFlashStorage dueFlashStorage;
void spiffs_setup()
{
  init_flash();
  if (!loadConfig())
    saveConfig();
}

bool loadConfig()
{
  int x = 1, y = 1;
  char fb_buffer[64], recv;
  init_flash();
  if (!read_flash(fb_buffer))
  {
    close_flash();
    return false;
  }
  init_flash();

  // Read content from config file.
  while (x && y < 31)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = read_flash(fb_buffer);
    RexPrintf((char *) "READ : ");
    RexPrintfln(fb_buffer);
    // if(!x) return false;
    //    if (x > 1)
    {
      switch (y)
      {
      case 1:
        sprintf(ssid, fb_buffer);
        break;
      case 2:
        sprintf(password, fb_buffer);
        break;
      case 3:
      {
        if (bitRead64(station_config, CONFIG_HAS_THERMY))
          cur_temp_set = atoi(fb_buffer);
        else
          cur_diff = atoi(fb_buffer);
      }
      break;
      case 4:
        cur_ref = atoi(fb_buffer);
        break;
      case 5:
        machine = String(fb_buffer);
        break;
        //        case 5: sprintf(&machine[0], fb_buffer); break;
      case 6:
        strcpy(raum, fb_buffer);
        break;
      case 7:
        ventil_stand = atoi(fb_buffer);
        break;
      case 8:
        ventil_unit = atoi(fb_buffer);
        break;
      case 9:
        motor_toggle = atoi(fb_buffer);
        break;
      case 10:
        strcpy(mqtt_server, fb_buffer);
        break;
      case 11:
        strcpy(mqtt_extern_sensor, fb_buffer);
        break;
      case 12:
        redbluetemp = atoi(fb_buffer);
        break;
      case 13:
        adc_sleep = atoi(fb_buffer);
        break;
      case 14:
        http_refresh = atoi(fb_buffer);
        break;
      case 15:
        sprintf(time_server, fb_buffer);
        break;
      case 16:
        time_offset = atoi(fb_buffer);
        break;
      case 17:
        alexa_dev1 = fb_buffer;
        break;
      case 18:
        alexa_dev2 = fb_buffer;
        break;
      case 19:
        solar_automode = atoi(fb_buffer);
        break;
      case 20:
        touch_inverted = atoi(fb_buffer);
        break;
      case 21:
        temp_on = atof(fb_buffer);
        break;
      case 22:
        temp_off = atof(fb_buffer);
        break;
      case 23:
        stellmotor_temp_aus = atof(fb_buffer);
        break;
      case 24:
        stellmotor_night_temp_aus = atof(fb_buffer);
        break;
      case 25:
        switch_inverted = atoi(fb_buffer);
        break;
      case 26:
        dhour = atoi(fb_buffer);
        break;
      case 27:
        nhour = atoi(fb_buffer);
        break;
      case 28:
        alexa_dev3 = fb_buffer;
        break;
      case 29:
        alexa_dev4 = fb_buffer;
        break;
      case 30:
        tft_rotation = atoi(fb_buffer);
        break;
      case 31:
        heizungs_check = atoi(fb_buffer);
        break;
      case 32:
        voltage24_on = atof(fb_buffer);
        break;
      case 33:
        voltage24_off = atof(fb_buffer);
        break;
      default:
        break;
      }
      y++;
    }
  }
  close_flash();
  return true;
} // loadConfig

bool saveConfig()
{
  char dumsel[20];
  init_flash();
  // Save SSID and PSK. Always append new entries
  write_flash(ssid);     //  1
  write_flash(password); // 2
  if (bitRead64(station_config, CONFIG_HAS_THERMY))
    sprintf(dumsel, "%d", cur_temp_set);
  else
    sprintf(dumsel, "%d", cur_diff);
  write_flash(dumsel); // 3
  sprintf(dumsel, "%d", cur_ref);
  write_flash(dumsel);              // 4
  write_flash((char *)&machine[0]); // 5
  write_flash(raum);                // 6
  sprintf(dumsel, "%d", ventil_stand);
  write_flash(dumsel); // 7
  sprintf(dumsel, "%d", ventil_unit);
  write_flash(dumsel); // 8
  sprintf(dumsel, "%d", motor_toggle);
  write_flash(dumsel);      // 9
  write_flash(mqtt_server); // 10
  if (strlen(mqtt_extern_sensor))
    write_flash(mqtt_extern_sensor); // 11   read extern sensor
  else
    write_flash("-");
  sprintf(dumsel, "%d", redbluetemp); // 12
  write_flash(dumsel);
  sprintf(dumsel, "%d", adc_sleep); // 13
  write_flash(dumsel);
  sprintf(dumsel, "%d", http_refresh); // 14
  write_flash(dumsel);
  write_flash(time_server);           //  15
  sprintf(dumsel, "%d", time_offset); // 16
  write_flash(dumsel);
  write_flash((char *)&alexa_dev1[0]);    // 17
  write_flash((char *)&alexa_dev2[0]);    // 18
  write_flash(solar_automode);            // 19
  write_flash(touch_inverted);            // 20
  write_flash(temp_on);                   // 21
  write_flash(temp_off);                  // 22
  write_flash(stellmotor_temp_aus);       // 23
  write_flash(stellmotor_night_temp_aus); // 24
  write_flash(switch_inverted);           // 25
  write_flash(dhour);                     // 26
  write_flash(nhour);                     // 27
  write_flash(alexa_dev3.c_str());        // 28
  write_flash((char *)&alexa_dev4[0]);    // 29
  sprintf(dumsel, "%d", tft_rotation);
  write_flash(dumsel); // 30
  configFile.println(heizungs_check);
  configFile.println(voltage24_on);
  configFile.println(voltage24_off);

  close_flash();
  return true;
} // saveConfig

bool removeConfig()
{
  erase_flash();
}

bool loadHW()
{
  return false;
} // loadHW

bool saveHW()
{
  return false;
} // saveConfig

#define PORT_FILE "/cl_port.txt"

bool loadPorts()
{

  return false;
} // loadPort

bool savePorts()
{
  return false;
} // saveConfig

bool removeHW()
{
}

#elif (USE_NO_LittleFS == 1 && HAS_SD == 1)
#include <sd.h>
// #define SDCARD_CS 4
#define W5100_CS 10

#define DIS_SD                \
  pinMode(SDCARD_CS, OUTPUT); \
  digitalWrite(SDCARD_CS, HIGH); // Deselect the SD card
#define DIS_W5100            \
  pinMode(W5100_CS, OUTPUT); \
  digitalWrite(W5100_CS, HIGH); // Deselect the SD card
#define EN_SD                 \
  pinMode(SDCARD_CS, OUTPUT); \
  digitalWrite(SDCARD_CS, LOW); // Deselect the SD card
#define EN_W5100             \
  pinMode(W5100_CS, OUTPUT); \
  digitalWrite(W5100_CS, LOW); // Deselect the SD card

#define FILE_TARGET SD

#ifdef ARDUINO_ARCH_ESP8266
// #include <SD.h>
#elif defined ARDUINO_ARCH_ESP32
#include "LittleFS.h"
#endif

bool loadPrintConfig()
{
  // open file for reading.

  DIS_W5100
  EN_SD
  File configFile = SD_DUMMY.open("/cl_conf.txt");

  if (logmodus)
    RexPrintfln((char *) "\n\n CONFIG-FILE cl_conf.txt");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open cl_conf.txt.");
    DIS_SD
    EN_W5100
    return false;
  }

  // Read content from config file.
  String content = configFile.readString();
  configFile.close();
  if (logmodus)
    RexPrintfln(content);
  DIS_SD
  EN_W5100
  return true;
}

bool loadConfig()
{
  char fb_buffer[64], recv;
  signed int x = 1, y = 1;
  signed int recv_int;
  long t1, t2;
  // open file for reading.

  //  saveTasks();
  loadTasks();
  DIS_W5100
  EN_SD
  File configFile = SD_DUMMY.open("/cl_conf.txt");

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open cl_conf.txt.");
    return false;
  }

  /* loadPrintConfig();
   if(logmodus) RexPrintfln((char *) "\n\n\n Do you want do load config  Y/n ?");
   if (build_typ == SYS_PIRx3_WOHN) t1 = millis() + 100;
   else t1 = millis() + 1000;
   // Wait 1 seconds for keypress , else load config file
   while (!Serial.available() && t1 > millis()) { yield(); delay(1); }

   recv = Serial.read();
   if (recv == 'n' || recv == 'N') return false;

 */

  // Read content from config file.
  while (x)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = configFile.readBytesUntil(10, fb_buffer, 63);
    if (x > 1)
    {
      fb_buffer[x - 1] = 0;
      // if(logmodus) RexPrintf(fb_buffer);
      switch (y)
      {
      case 1:
        sprintf(ssid, fb_buffer);
        break;
      case 2:
        sprintf(password, fb_buffer);
        break;
      case 3:
      {
        if (bitRead64(station_config, CONFIG_HAS_THERMY))
          cur_temp_set = atoi(fb_buffer);
        else
          cur_diff = atoi(fb_buffer);
      }
      break;
      case 4:
        cur_ref = atoi(fb_buffer);
        break;
      case 5:
        machine = String(fb_buffer);
        break;
        //        case 5: sprintf(&machine[0], fb_buffer); break;
      case 6:
        strcpy(raum, fb_buffer);
        break;
      case 7:
        ventil_stand = atoi(fb_buffer);
        break;
      case 8:
        ventil_unit = atoi(fb_buffer);
        break;
      case 9:
        motor_toggle = atoi(fb_buffer);
        break;
      case 10:
        strcpy(mqtt_server, fb_buffer);
        break;
      case 11:
        strcpy(mqtt_extern_sensor, fb_buffer);
        break;
      case 12:
        redbluetemp = atoi(fb_buffer);
        break;
      case 13:
        adc_sleep = atoi(fb_buffer);
        break;
      case 14:
        http_refresh = atoi(fb_buffer);
        break;
      case 15:
        sprintf(time_server, fb_buffer);
        break;
      case 16:
        time_offset = atoi(fb_buffer);
        break;
      case 17:
        alexa_dev1 = fb_buffer;
        break;
      case 18:
        alexa_dev2 = fb_buffer;
        break;
      case 19:
        solar_automode = atoi(fb_buffer);
        break;
      case 20:
        touch_inverted = atoi(fb_buffer);
        break;
      case 21:
        temp_on = atof(fb_buffer);
        break;
      case 22:
        temp_off = atof(fb_buffer);
        break;
      case 23:
        stellmotor_temp_aus = atof(fb_buffer);
        break;
      case 24:
        stellmotor_night_temp_aus = atof(fb_buffer);
        break;
      case 25:
        switch_inverted = atoi(fb_buffer);
        break;
      case 26:
        dhour = atoi(fb_buffer);
        break;
      case 27:
        nhour = atoi(fb_buffer);
        break;
      case 28:
        alexa_dev3 = fb_buffer;
        break;
      case 29:
        alexa_dev4 = fb_buffer;
        break;
      case 30:
        tft_rotation = atoi(fb_buffer);
        break;
      case 31:
        heizungs_check = atoi(fb_buffer);
        break;
      case 32:
        voltage24_on = atof(fb_buffer);
        break;
      case 33:
        voltage24_off = atof(fb_buffer);
        break;
      default:
        break;
      }
      y++;
    }
  }
  configFile.close();

  DIS_SD
  EN_W5100
  return true;
} // loadConfig

bool loadConfig()
{
  char fb_buffer[64], recv;
  signed int x = 1, y = 1;
  signed int recv_int;
  long t1, t2;
  // open file for reading.

  //  saveTasks();
  loadTasks();
  DIS_W5100
  EN_SD
  File configFile = SD_DUMMY.open("/cl_conf.txt");

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open cl_conf.txt.");
    return false;
  }
  /*
    loadPrintConfig();
    if(logmodus) RexPrintfln((char *) "\n\n\n Do you want do load config  Y/n ?");
    if (build_typ == SYS_PIRx3_WOHN) t1 = millis() + 100;
    else t1 = millis() + 1000;
    // Wait 1 seconds for keypress , else load config file
    while (!Serial.available() && t1 > millis()) { yield(); delay(1); }

    recv = Serial.read();
    if (recv == 'n' || recv == 'N') return false;

  */

  // Read content from config file.
  while (x)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = configFile.readBytesUntil(10, fb_buffer, 63);
    if (x > 1)
    {
      fb_buffer[x - 1] = 0;
      // if(logmodus) RexPrintf(fb_buffer);
      switch (y)
      {
      case 1:
        sprintf(ssid, fb_buffer);
        break;
      case 2:
        sprintf(password, fb_buffer);
        break;
      case 3:
      {
        if (bitRead64(station_config, CONFIG_HAS_THERMY))
          cur_temp_set = atoi(fb_buffer);
        else
          cur_diff = atoi(fb_buffer);
      }
      break;
      case 4:
        cur_ref = atoi(fb_buffer);
        break;
      case 5:
        machine = String(fb_buffer);
        break;
        //        case 5: sprintf(&machine[0], fb_buffer); break;
      case 6:
        strcpy(raum, fb_buffer);
        break;
      case 7:
        ventil_stand = atoi(fb_buffer);
        break;
      case 8:
        ventil_unit = atoi(fb_buffer);
        break;
      case 9:
        motor_toggle = atoi(fb_buffer);
        break;
      case 10:
        strcpy(mqtt_server, fb_buffer);
        break;
      case 11:
        strcpy(mqtt_extern_sensor, fb_buffer);
        break;
      case 12:
        redbluetemp = atoi(fb_buffer);
        break;
      case 13:
        adc_sleep = atoi(fb_buffer);
        break;
      case 14:
        http_refresh = atoi(fb_buffer);
        break;
      case 15:
        sprintf(time_server, fb_buffer);
        break;
      case 16:
        time_offset = atoi(fb_buffer);
        break;
      case 17:
        alexa_dev1 = fb_buffer;
        break;
      case 18:
        alexa_dev2 = fb_buffer;
        break;
      case 19:
        solar_automode = atoi(fb_buffer);
        break;
      case 20:
        touch_inverted = atoi(fb_buffer);
        break;
      case 21:
        temp_on = atof(fb_buffer);
        break;
      case 22:
        temp_off = atof(fb_buffer);
        break;
      case 23:
        stellmotor_temp_aus = atof(fb_buffer);
        break;
      case 24:
        stellmotor_night_temp_aus = atof(fb_buffer);
        break;
      case 25:
        switch_inverted = atoi(fb_buffer);
        break;
      case 26:
        dhour = atoi(fb_buffer);
        break;
      case 27:
        nhour = atoi(fb_buffer);
        break;
      case 28:
        alexa_dev3 = fb_buffer;
        break;
      case 29:
        alexa_dev4 = fb_buffer;
        break;
      case 30:
        tft_rotation = atoi(fb_buffer);
        break;
      case 31:
        heizungs_check = atoi(fb_buffer);
        break;
      case 32:
        voltage24_on = atof(fb_buffer);
        break;
      case 33:
        voltage24_off = atof(fb_buffer);
        break;

      default:
        break;
      }
      y++;
    }
  }
  configFile.close();

  DIS_SD
  EN_W5100
  return true;
} // loadConfig

bool removeConfig()
{

  if (!SD_DUMMY.remove("/cl_conf.txt"))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete cl_conf.txt for writing");
    return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "Config File removed");
}

bool saveConfig()
{
  char dumsel[20];
  // Open config file for writing.
  DIS_W5100
  EN_SD
  removeConfig();
  File configFile = SD_DUMMY.open("/cl_conf.txt", FILE_WRITE);

  if (!configFile)
  {
#if FILE_TARGET == SD
    if (logmodus)
      RexPrintfln((char *) "Failed first open , reopen write");
    File configFile = SD_DUMMY.open("/cl_conf.txt", FILE_WRITE);
#endif
    if (!configFile)
    {
      if (logmodus)
        RexPrintfln((char *) "Failed to open cl_conf.txt for writing");
      return false;
    }
  }

  // Save SSID and PSK. Always append new entries
  configFile.println(ssid);     //  1
  configFile.println(password); // 2
  if (bitRead64(station_config, CONFIG_HAS_THERMY))
    sprintf(dumsel, "%d", cur_temp_set);
  else
    sprintf(dumsel, "%d", cur_diff);
  configFile.println(dumsel); // 3
  sprintf(dumsel, "%d", cur_ref);
  configFile.println(dumsel);  // 4
  configFile.println(machine); // 5
  configFile.println(raum);    // 6
  sprintf(dumsel, "%d", ventil_stand);
  configFile.println(dumsel); // 7
  sprintf(dumsel, "%d", ventil_unit);
  configFile.println(dumsel); // 8
  sprintf(dumsel, "%d", motor_toggle);
  configFile.println(dumsel);      // 9
  configFile.println(mqtt_server); // 10
  if (strlen(mqtt_extern_sensor))
    configFile.println(mqtt_extern_sensor); // 11   read extern sensor
  else
    configFile.println("-");
  sprintf(dumsel, "%d", redbluetemp); // 12
  configFile.println(dumsel);
  sprintf(dumsel, "%d", adc_sleep); // 13
  configFile.println(dumsel);
  sprintf(dumsel, "%d", http_refresh); // 14
  configFile.println(dumsel);
  configFile.println(time_server);    //  15
  sprintf(dumsel, "%d", time_offset); // 16
  configFile.println(dumsel);
  configFile.println(alexa_dev1);                // 17
  configFile.println(alexa_dev2);                // 18
  configFile.println(solar_automode);            // 19
  configFile.println(touch_inverted);            // 20
  configFile.println(temp_on);                   // 21
  configFile.println(temp_off);                  // 22
  configFile.println(stellmotor_temp_aus);       // 23
  configFile.println(stellmotor_night_temp_aus); // 24
  configFile.println(switch_inverted);           // 25
  configFile.println(dhour);                     // 26
  configFile.println(nhour);                     // 27
  configFile.println(alexa_dev3);                // 28
  configFile.println(alexa_dev4);                // 29
  sprintf(dumsel, "%d", tft_rotation);
  configFile.println(dumsel); // 30
  configFile.println(heizungs_check);
  configFile.println(voltage24_on);
  configFile.println(voltage24_off);

  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Config saved");

  DIS_SD
  EN_W5100

  return true;
} // saveConfig

#define HARDWARECONFIG_FILE "/HW.txt"

bool loadHW()
{
  char fb_buffer[32], recv, rbuff[24];
  ;
  signed int x = 1, y = 1;
  signed int recv_int;
  long t1, t2;
  uint64_t tmp_conf = 0;
  byte resi;
  char hexi[3];
  uint64_t multi = 1;

  DIS_W5100
  EN_SD
  File configFile = SD_DUMMY.open(HARDWARECONFIG_FILE);
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open HARDWARE Config.");
    return false;
  }
  // Read content from config file.
  RexPrintf((char *) "\rRead HW Config");

  while (x)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = configFile.readBytesUntil(10, fb_buffer, 20);
    if (x > 1)
    {
      fb_buffer[x - 1] = 0;
      // if(logmodus) RexPrintf(fb_buffer);
      switch (y)
      {
      case 1:
        loaded_station_config = Char_to_Bit64(fb_buffer);
        break;

      case 2:
        build_typ = atoi(fb_buffer);
        break;
      default:
        break;
      }
      y++;
    }
  }
  configFile.close();

  DIS_SD
  EN_W5100

  return loadPorts();
} // loadHW

bool saveHW()
{
  // Open config file for writing.

  DIS_W5100
  EN_SD
  removeHW();
  File configFile = SD_DUMMY.open(HARDWARECONFIG_FILE, FILE_WRITE);

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed first open , reopen write");
    File configFile = SD_DUMMY.open("/cl_conf.txt", FILE_WRITE);
    if (!configFile)
    {
      if (logmodus)
        RexPrintfln((char *) "Failed to open HARDWARE Config file for writing");
      return false;
    }
    return false;
  }

  char dumsel[33];

  Bit64_to_char(station_config, dumsel);
  configFile.println(dumsel);    //  5
  configFile.println(build_typ); //  6
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Config HW saved");
  DIS_SD
  EN_W5100

  return savePorts();
} // saveConfig

#define PORT_FILE "/cl_port.txt"

bool loadPorts()
{
  char fb_buffer[32];
  signed int x = 1, y = 1;

  DIS_W5100
  EN_SD
  File configFile = SD_DUMMY.open(PORT_FILE);

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open Port Config.");
    return false;
  }
  // Read content from config file.
  RexPrintf((char *) "\rRead PORT Config");

  while (x)
  {
    x = configFile.readBytesUntil(10, fb_buffer, 20);
    if (x > 1)
    {
      fb_buffer[x - 1] = 0;
      switch (y)
      {
      case 1:
        relais1_port = atoi(fb_buffer);
        break;
      case 2:
        relais2_port = atoi(fb_buffer);
        break;
      case 3:
        tft_mosi = atoi(fb_buffer);
        break;
      case 4:
        tft_miso = atoi(fb_buffer);
        break;
      case 5:
        tft_dc = atoi(fb_buffer);
        break;
      case 6:
        tft_cs = atoi(fb_buffer);
        break;
      case 7:
        tft_sclk = atoi(fb_buffer);
        break;
      case 8:
        tft_rst = atoi(fb_buffer);
        break;
      case 9:
        switch_port = atoi(fb_buffer);
        break;
      case 10:
        oled_sda = atoi(fb_buffer);
        break;
      case 11:
        oled_scl = atoi(fb_buffer);
        break;
      case 12:
        buttonx2_1_port = atoi(fb_buffer);
        break;
      case 13:
        buttonx2_2_port = atoi(fb_buffer);
        break;
      case 14:
        onewire_port = atoi(fb_buffer);
        break;
      case 15:
        motor_port1 = atoi(fb_buffer);
        break;
      case 16:
        motor_port2 = atoi(fb_buffer);
        break;
      case 17:
        oled_addr = atoi(fb_buffer);
        break;
      case 18:
        relais3_port = atoi(fb_buffer);
        break;
      case 19:
        relais4_port = atoi(fb_buffer);
        break;
      case 20:
        switch1_port = atoi(fb_buffer);
        break;
      case 21:
        switch2_port = atoi(fb_buffer);
        break;
      case 22:
        touch_cs = atoi(fb_buffer);
        break;
      case 23:
        touch_irq = atoi(fb_buffer);
        break;
      case 24:
        pir_port = atoi(fb_buffer);
        break;
      case 25:
        irf520_port = atoi(fb_buffer);
        break;
      case 26:
        sd_miso = atoi(fb_buffer);
        break;
      case 27:
        sd_mosi = atoi(fb_buffer);
        break;
      case 28:
        sd_cs = atoi(fb_buffer);
        break;
      case 29:
        sd_sclk = atoi(fb_buffer);
        break;
      default:
        break;
      }
      y++;
    }
  }
  configFile.close();

  DIS_SD
  EN_W5100

  return true;
} // loadPort

bool savePorts()
{
  // Open config file for writing.

  DIS_W5100
  EN_SD
  File configFile = SD_DUMMY.open(PORT_FILE, FILE_WRITE);

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open PORT Config file for writing");
    return false;
  }
  configFile.println(relais1_port);    //  1
  configFile.println(relais2_port);    //  2
  configFile.println(tft_mosi);        //  3
  configFile.println(tft_miso);        //  4
  configFile.println(tft_dc);          //  5
  configFile.println(tft_cs);          //  6
  configFile.println(tft_sclk);        //  7
  configFile.println(tft_rst);         //  8
  configFile.println(switch_port);     //  9
  configFile.println(oled_sda);        //  10
  configFile.println(oled_scl);        //  11
  configFile.println(buttonx2_1_port); //  12
  configFile.println(buttonx2_2_port); //  13
  configFile.println(onewire_port);    //  14
  configFile.println(motor_port1);     //  15
  configFile.println(motor_port2);     //  16
  configFile.println(oled_addr);       //  17
  configFile.println(relais3_port);    //  18
  configFile.println(relais4_port);    //  19
  configFile.println(switch1_port);    // 20
  configFile.println(switch2_port);    // 21
  configFile.println(touch_cs);        // 22
  configFile.println(touch_irq);       // 23
  configFile.println(pir_port);        // 24
  configFile.println(irf520_port);     // 25
  configFile.println(sd_miso);         // 26
  configFile.println(sd_mosi);         // 27
  configFile.println(sd_cs);           // 28
  configFile.println(sd_sclk);         // 29
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Ports saved");
  // setup_ports();
  DIS_SD
  EN_W5100

  return true;
} // saveConfig

bool removeHW()
{

  DIS_W5100
  EN_SD

  if (!SD_DUMMY.remove(HARDWARECONFIG_FILE))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete HardwareConfig");
    //    return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "Hardware Config File removed");
  if (!SD_DUMMY.remove(PORT_FILE))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete PORT Config");
    //   return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "PORT File removed");

  DIS_SD
  EN_W5100

  RexPrintfln((char *) "Remove HW ended");
  return true;
}

void spiffs_setup()
{

  DIS_W5100
  EN_SD

  if (!SD.begin())
  {
#ifndef ARDUINO_ARCH_ESP8266
    if (logmodus)
      RexPrintfln((char *) "LittleFS not initialised. Initiliasing ... ");

    if (!SD.begin(true))
    {
#endif

      if (logmodus)
        RexPrintfln((char *) "Failed to mount file system");

      return;
#ifndef ARDUINO_ARCH_ESP8266
    }
    else
      saveConfig();
#endif
  }
  if (logmodus)
    RexPrintfln((char *) "LittleFS file system mounted");
  delay(100);
  if (!loadConfig())
  {
    if (logmodus)
      RexPrintfln((char *) "No config available.");
    saveConfig();
  }
  else
  {
    if (logmodus)
      RexPrintfln((char *) "Config loaded");
  }

  if (!loadHW())
  {
    if (logmodus)
      RexPrintfln((char *) "No Hardware Config override file found");
    saveConfig();
  }
  else
  {
    if (logmodus)
      RexPrintfln((char *) "HARDWARE Config loaded from file");
  }

  DIS_SD
  EN_W5100
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////// STANDARD ESP8266 ESP32     /////////////////////////////////////////////////
/////////////////////////////////////
#elif USE_NO_LittleFS == 0 // write config to LittleFS

#define FILE_TARGET LittleFS // write to LittleFS
#define DIS_SD
#define DIS_W5100
#define EN_SD
#define EN_W5100

#if FILE_TARGET == LittleFS
// #error LittleFS
#else
#error SD
#endif

#ifdef ARDUINO_ARCH_ESP8266
// #include <LittleFS.h>
#elif defined ARDUINO_ARCH_ESP32
#include "LittleFS.h"
#endif

bool removepub()
{

  if (!LittleFS.remove("/pu.key"))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete pu.key");
    return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "pu File removed");

  if (!LittleFS.remove("/p.key"))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete p.key");
    return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "p File removed");
  return true;
}

bool loadpub() // Lade Zertifikate
{

  File configFile = LittleFS.open("/p.key", "r");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open Public key.");
    return false;
  }
  RexPrintf((char *) "\nLoad CERT Files");
  char buf[5];
  configFile.readBytes(buf, 4);
  buf[4] = 0;
  p_key_len = atoi(buf);
  if (p_key_len < 100)
    return false;
  if (my_p_key != NULL)
    free(my_p_key);
  my_p_key = (unsigned char *)malloc(p_key_len);
  configFile.read(my_p_key, p_key_len);
  configFile.close();
  for (int u = 0; u < p_key_len; u++)
  {
    RexPrintf((char *) "%x", my_p_key[u]);
  }
  RexPrintf((char *) "\n");
  configFile = LittleFS.open("/pu.key", "r");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open Public key.");
    return false;
  }
  configFile.readBytes(buf, 4);
  buf[4] = 0;
  pr_key_len = atoi(buf);
  if (pr_key_len < 100)
    return false;
  if (my_pr_key != NULL)
    free(my_pr_key);
  my_pr_key = (unsigned char *)malloc(pr_key_len);
  configFile.read(my_pr_key, pr_key_len);
  configFile.close();
  for (int u = 0; u < pr_key_len; u++)
  {
    RexPrintf((char *) "%x", my_pr_key[u]);
  }
  RexPrintf((char *) "\n");
  return true;
} // loadInfo

bool savepub(int plen, int prlen)
{
  char dumsel[20];
  // Open config file for writing.
  removepub();
  File configFile = LittleFS.open("/p.key", "w");

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open P.key for writing");
    return false;
  }
  // Save Public Key
  configFile.println(plen);
  for (int u = 0; u < plen; u++)
  {
    configFile.write(my_p_key[u]);
    RexPrintf((char *) "%x", my_p_key[u]);
  }
  configFile.close();
  configFile = LittleFS.open("/pu.key", "w");
  configFile.println(prlen);
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open Pu.key for writing");
    return false;
  }
  // Save Public Key
  for (int u = 0; u < prlen; u++)
  {
    configFile.write(my_pr_key[u]);
    // RexPrintf()
  }
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Public Key saved");
  return true;
} // saveConfig

bool savepub()
{
  char dumsel[20];
  // Open config file for writing.
  // removepub();
  File configFile = LittleFS.open("/p.key", "w");
  RexPrintf((char *) "\nIn Save : %d - %d", p_key_len, pr_key_len);
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open P.key for writing");
    return false;
  }
  // Save Public Key
  configFile.printf("%4d", p_key_len);
  for (int u = 0; u < p_key_len; u++)
  {
    configFile.write(my_p_key[u]);
    RexPrintf((char *) "%x", my_p_key[u]);
  }
  configFile.close();
  RexPrintf((char *) "\n");
  configFile = LittleFS.open("/pu.key", "w");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open Pu.key for writing");
    return false;
  }
  // Save Public Key
  configFile.printf("%4d", pr_key_len);
  for (int u = 0; u < pr_key_len; u++)
  {
    configFile.write(my_pr_key[u]);
    RexPrintf((char *) "%x", my_pr_key[u]);
  }

  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "\nPublic Key saved");
  return true;
} // saveConfig

bool removeInfo()
{

  if (!LittleFS.remove("/info.txt"))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete info.txt for writing");
    return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "Info File removed");
  return true;
}

bool loadInfo()
{
  char fb_buffer[64], recv;
  signed int x = 1, y = 0;
  signed int recv_int;

  File configFile = LittleFS.open("/info.txt", "r");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open info.txt.");
    return false;
  }
  infotext = configFile.readString();
  // RexPrintfln(infotext.c_str());
  configFile.close();
  return true;
} // loadInfo

bool saveInfo()
{
  char dumsel[20];
  // Open config file for writing.
  removeInfo();
  File configFile = LittleFS.open("/info.txt", "w");

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open info.txt for writing");
    return false;
  }

  // Save SSID and PSK. Always append new entries
  configFile.println(infotext);
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Config saved");
  return true;
} // saveConfig

bool loadPrintConfig()
{
  // open file for reading.

  File configFile = LittleFS.open("/cl_conf.txt", "r");

  if (logmodus)
    RexPrintfln((char *) "\n\n CONFIG-FILE cl_conf.txt");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open cl_conf.txt.");
    DIS_SD
    EN_W5100
    return false;
  }

  // Read content from config file.
  String content = configFile.readString();
  configFile.close();
  if (logmodus)
    RexPrintfln(content);
  return true;
}

bool loadConfig()
{
  char fb_buffer[64], recv;
  signed int x = 1, y = 1;
  signed int recv_int;
  long t1, t2;
  // open file for reading.

  //  saveTasks();
  loadTasks();

  File configFile = LittleFS.open("/cl_conf.txt", "r");

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open cl_conf.txt.");
    return false;
  }
  /*
    loadPrintConfig();
    if(logmodus) RexPrintfln((char *) "\n\n\n Do you want do load config  Y/n ?");
    if (build_typ == SYS_PIRx3_WOHN) t1 = millis() + 100;
    else t1 = millis() + 1000;
    // Wait 1 seconds for keypress , else load config file
    while (!Serial.available() && t1 > millis()) { yield(); delay(1); }

    recv = Serial.read();
    if (recv == 'n' || recv == 'N') return false;

  */

  // Read content from config file.
  while (x)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = configFile.readBytesUntil(10, fb_buffer, 63);
    if (x > 1)
    {
      fb_buffer[x - 1] = 0;
      // if(logmodus) RexPrintf(fb_buffer);
      switch (y)
      {
      case 1:
        sprintf(ssid, fb_buffer);
        break;
      case 2:
        sprintf(password, fb_buffer);
        break;
      case 3:
      {
        if (bitRead64(station_config, CONFIG_HAS_THERMY))
          cur_temp_set = atoi(fb_buffer);
        else
          cur_diff = atoi(fb_buffer);
      }
      break;
      case 4:
        cur_ref = atoi(fb_buffer);
        break;
      case 5:
        machine = String(fb_buffer);
        break;
      case 6:
        strcpy(raum, fb_buffer);
        break;
      case 7:
        ventil_stand = atoi(fb_buffer);
        break;
      case 8:
        ventil_unit = atoi(fb_buffer);
        break;
      case 9:
        motor_toggle = atoi(fb_buffer);
        break;
      case 10:
        strcpy(mqtt_server, fb_buffer);
        break;
      case 11:
        strcpy(mqtt_extern_sensor, fb_buffer);
        break;
      case 12:
        redbluetemp = atoi(fb_buffer);
        break;
      case 13:
        adc_sleep = atoi(fb_buffer);
        break;
      case 14:
        http_refresh = atoi(fb_buffer);
        break;
      case 15:
        sprintf(time_server, fb_buffer);
        break;
      case 16:
        time_offset = atoi(fb_buffer);
        break;
      case 17:
        alexa_dev1 = fb_buffer;
        break;
      case 18:
        alexa_dev2 = fb_buffer;
        break;
      case 19:
        solar_automode = atoi(fb_buffer);
        break;
      case 20:
        touch_inverted = atoi(fb_buffer);
        break;
      case 21:
        temp_on = atof(fb_buffer);
        break;
      case 22:
        temp_off = atof(fb_buffer);
        break;
      case 23:
        stellmotor_temp_aus = atof(fb_buffer);
        break;
      case 24:
        stellmotor_night_temp_aus = atof(fb_buffer);
        break;
      case 25:
        switch_inverted = atoi(fb_buffer);
        break;
      case 26:
        dhour = atoi(fb_buffer);
        break;
      case 27:
        nhour = atoi(fb_buffer);
        break;
      case 28:
        alexa_dev3 = fb_buffer;
        break;
      case 29:
        alexa_dev4 = fb_buffer;
        break;
      case 30:
        tft_rotation = atoi(fb_buffer);
        break;
      case 31:
        heizungs_check = atoi(fb_buffer);
        break;
      case 32:
        voltage24_on = atof(fb_buffer);
        break;
      case 33:
        voltage24_off = atof(fb_buffer);
        break;
      case 34:
        mqtt_speed = atol(fb_buffer);
        break;
      case 35:
        i2ctimer_clock = atoi(fb_buffer);
        break;
      case 36:
        strcpy(mqtt_intern_sensor, fb_buffer);
        break;
      case 37:
        myIP.fromString(fb_buffer);
        break;
      case 38:
        mySN.fromString(fb_buffer);
        break;
      case 39:
        myGW.fromString(fb_buffer);
        break;
      case 40:
        myDNS.fromString(fb_buffer);
        break;
      case 41:
        pir_delay = atoi(fb_buffer) * 1000;
        break;
      case 42:
        nrf_addr = atoi(fb_buffer);
        break;
#if (USE_SQL)          
      case 43:
        strcpy(sqluser, fb_buffer);
        break;
      case 44:
        strcpy(sqlpassword, fb_buffer);
        break;
      case 45:    
        strcpy(default_database, fb_buffer);                
        break;
      case 46:
        sqlserverIP.fromString(fb_buffer);
        break;
      case 47:
        sqlport = atoi(fb_buffer);
        break;
#endif        
      case 48:
        cam1_ip.fromString(fb_buffer);
        break;
      case 49:
        cam2_ip.fromString(fb_buffer);
        break;
      default:
        break;
      }
      y++;
    }
  }
  configFile.close();
  loadInfo();
#if USB_HOST && BUILD_SYS == SYS_ESP32_TFT4880C
  bitClear64(station_config, CONFIG_HAS_TOUCH);
#endif
  return true;
} // loadConfig

bool removeConfig()
{

  if (!LittleFS.remove("/cl_conf.txt"))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete cl_conf.txt for writing");
    return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "Config File removed");
  return true;
}

bool saveConfig()
{
  char dumsel[20];
  // Open config file for writing.

  File configFile = LittleFS.open("/cl_conf.txt", "w");

  if (!configFile)
  {
// #if FILE_TARGET == SD
#if 1
    if (logmodus)
      RexPrintfln((char *) "Failed first open , reopen write");
    File configFile = FILE_TARGET.open("/cl_conf.txt", "w");
#endif
    if (!configFile)
    {
      if (logmodus)
        RexPrintfln((char *) "Failed to open cl_conf.txt for writing");
      return false;
    }
  }

  // Save SSID and PSK. Always append new entries
  configFile.println(ssid);     //  1
  configFile.println(password); // 2
  if (bitRead64(station_config, CONFIG_HAS_THERMY))
    sprintf(dumsel, "%d", cur_temp_set);
  else
    sprintf(dumsel, "%d", cur_diff);
  configFile.println(dumsel); // 3
  sprintf(dumsel, "%d", cur_ref);
  configFile.println(dumsel);  // 4
  configFile.println(machine); // 5
  configFile.println(raum);    // 6
  sprintf(dumsel, "%d", ventil_stand);
  configFile.println(dumsel); // 7
  sprintf(dumsel, "%d", ventil_unit);
  configFile.println(dumsel); // 8
  sprintf(dumsel, "%d", motor_toggle);
  configFile.println(dumsel);      // 9
  configFile.println(mqtt_server); // 10
  if (strlen(mqtt_extern_sensor))
    configFile.println(mqtt_extern_sensor); // 11   read extern sensor
  else
    configFile.println("-");
  sprintf(dumsel, "%d", redbluetemp); // 12
  configFile.println(dumsel);
  sprintf(dumsel, "%d", adc_sleep); // 13
  configFile.println(dumsel);
  sprintf(dumsel, "%d", http_refresh); // 14
  configFile.println(dumsel);
  configFile.println(time_server);    //  15
  sprintf(dumsel, "%d", time_offset); // 16
  configFile.println(dumsel);
  configFile.println(alexa_dev1);                // 17
  configFile.println(alexa_dev2);                // 18
  configFile.println(solar_automode);            // 19
  configFile.println(touch_inverted);            // 20
  configFile.println(temp_on);                   // 21
  configFile.println(temp_off);                  // 22
  configFile.println(stellmotor_temp_aus);       // 23
  configFile.println(stellmotor_night_temp_aus); // 24
  configFile.println(switch_inverted);           // 25
  configFile.println(dhour);                     // 26
  configFile.println(nhour);                     // 27
  configFile.println(alexa_dev3);                // 28
  configFile.println(alexa_dev4);                // 29
  sprintf(dumsel, "%d", tft_rotation);
  configFile.println(dumsel);         // 30
  configFile.println(heizungs_check); // 31
  configFile.println(voltage24_on);   // 32
  configFile.println(voltage24_off);  // 33
  configFile.println(mqtt_speed);     // 34
  configFile.println(i2ctimer_clock); // 35
  if (strlen(mqtt_intern_sensor))
    configFile.println(mqtt_intern_sensor); // 36   intern sensor
  else
    configFile.println("-");
  configFile.println(myIP.toString());        // 37
  configFile.println(mySN.toString());        // 38
  configFile.println(myGW.toString());        // 39
  configFile.println(myDNS.toString());       // 40
  configFile.println(pir_delay / 1000);       // 41
  configFile.println(nrf_addr);               // 42
#if (USE_SQL)   
  configFile.println(sqluser);                // 43
  configFile.println(sqlpassword);            // 44 
    configFile.println(default_database);       // 45
     configFile.println(sqlserverIP.toString()); // 46
    configFile.println(sqlport);  
#else 
  configFile.println("sqluser");                // 43
  configFile.println("sqlpassword");            // 44 
  configFile.println("NoSQL");       // 45
  configFile.println(""); // 46
  configFile.println(80);                // 47
#endif
  configFile.println(cam1_ip.toString()); // 48
  configFile.println(cam2_ip.toString()); // 49
  
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Config saved");
  saveInfo();
  return true;
} // saveConfig

#define HARDWARECONFIG_FILE "/HW.txt"

bool loadHW()
{
  char fb_buffer[32], recv, rbuff[24];
  ;
  signed int x = 1, y = 1;
  signed int recv_int;
  long t1, t2;
  uint64_t tmp_conf = 0;
  byte resi;
  char hexi[3];
  uint64_t multi = 1;

  // open file for reading.

  File configFile = LittleFS.open(HARDWARECONFIG_FILE, "r");

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open HARDWARE Config.");
    return false;
  }
  // Read content from config file.
  RexPrintf((char *) "\rRead HW Config");

  while (x)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = configFile.readBytesUntil(10, fb_buffer, 20);
    if (x > 1)
    {
      fb_buffer[x - 1] = 0;
      // if(logmodus) RexPrintf(fb_buffer);
      switch (y)
      {
      case 1:

        loaded_station_config = Char_to_Bit64(fb_buffer);

        break;

      case 2:
        build_typ = atoi(fb_buffer);
        break;

      case 3:

        ext_station_config = Char_to_Bit64(fb_buffer);

      default:
        break;
      }
      y++;
    }
  }
  configFile.close();
  loadPorts();
  return true;
} // loadHW

bool saveHW()
{
  // Open config file for writing.

  File configFile = LittleFS.open(HARDWARECONFIG_FILE, "w");

  if (!configFile)
  {

    if (logmodus)
      RexPrintfln((char *) "Failed to open HARDWARE Config file for writing");

    return false;
  }

  char dumsel[33];

  Bit64_to_char(station_config, dumsel);
  configFile.println(dumsel);    //  1
  configFile.println(build_typ); //  2
  Bit64_to_char(ext_station_config, dumsel);
  configFile.println(dumsel); //  1
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Config HW saved");
  savePorts();
  return true;
} // saveConfig

#define PORT_FILE "/cl_port.txt"

bool loadPorts()
{
  char fb_buffer[32];
  signed int x = 1, y = 1;

  File configFile = LittleFS.open(PORT_FILE, "r");

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open Port Config.");
    return false;
  }
  // Read content from config file.
  RexPrintf((char *) "\rRead PORT Config");

  while (x)
  {
    x = configFile.readBytesUntil(10, fb_buffer, 20);
    if (x > 1)
    {
      fb_buffer[x - 1] = 0;
      switch (y)
      {
      case 1:
        relais1_port = atoi(fb_buffer);
        break;
      case 2:
        relais2_port = atoi(fb_buffer);
        break;
      case 3:
        tft_mosi = atoi(fb_buffer);
        break;
      case 4:
        tft_miso = atoi(fb_buffer);
        break;
      case 5:
        tft_dc = atoi(fb_buffer);
        break;
      case 6:
        tft_cs = atoi(fb_buffer);
        break;
      case 7:
        tft_sclk = atoi(fb_buffer);
        break;
      case 8:
        tft_rst = atoi(fb_buffer);
        break;
      case 9:
        switch_port = atoi(fb_buffer);
        break;
      case 10:
        oled_sda = atoi(fb_buffer);
        break;
      case 11:
        oled_scl = atoi(fb_buffer);
        break;
      case 12:
        buttonx2_1_port = atoi(fb_buffer);
        break;
      case 13:
        buttonx2_2_port = atoi(fb_buffer);
        break;
      case 14:
        onewire_port = atoi(fb_buffer);
        break;
      case 15:
        motor_port1 = atoi(fb_buffer);
        break;
      case 16:
        motor_port2 = atoi(fb_buffer);
        break;
      case 17:
        oled_addr = atoi(fb_buffer);
        break;
      case 18:
        relais3_port = atoi(fb_buffer);
        break;
      case 19:
        relais4_port = atoi(fb_buffer);
        break;
      case 20:
        switch1_port = atoi(fb_buffer);
        break;
      case 21:
        switch2_port = atoi(fb_buffer);
        break;
      case 22:
        touch_cs = atoi(fb_buffer);
        break;
      case 23:
        touch_irq = atoi(fb_buffer);
        break;
      case 24:
        pir_port = atoi(fb_buffer);
        break;
      case 25:
        irf520_port = atoi(fb_buffer);
        break;
      case 26:
        sd_miso = atoi(fb_buffer);
        break;
      case 27:
        sd_mosi = atoi(fb_buffer);
        break;
      case 28:
        sd_cs = atoi(fb_buffer);
        break;
      case 29:
        sd_sclk = atoi(fb_buffer);
        break;
      case 30:
        beeper_port = atoi(fb_buffer);
        break;
      case 31:
        nrf_ce = atoi(fb_buffer);
        break;
      case 32:
        nrf_cs = atoi(fb_buffer);
        break;
      default:
        break;
      }
      y++;
    }
  }
  configFile.close();
  return true;
} // loadPort

bool savePorts()
{
  // Open config file for writing.

  File configFile = LittleFS.open(PORT_FILE, "w");

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open PORT Config file for writing");
    return false;
  }
  configFile.println(relais1_port);    //  1
  configFile.println(relais2_port);    //  2
  configFile.println(tft_mosi);        //  3
  configFile.println(tft_miso);        //  4
  configFile.println(tft_dc);          //  5
  configFile.println(tft_cs);          //  6
  configFile.println(tft_sclk);        //  7
  configFile.println(tft_rst);         //  8
  configFile.println(switch_port);     //  9
  configFile.println(oled_sda);        //  10
  configFile.println(oled_scl);        //  11
  configFile.println(buttonx2_1_port); //  12
  configFile.println(buttonx2_2_port); //  13
  configFile.println(onewire_port);    //  14
  configFile.println(motor_port1);     //  15
  configFile.println(motor_port2);     //  16
  configFile.println(oled_addr);       //  17
  configFile.println(relais3_port);    //  18
  configFile.println(relais4_port);    //  19
  configFile.println(switch1_port);    // 20
  configFile.println(switch2_port);    // 21
  configFile.println(touch_cs);        // 22
  configFile.println(touch_irq);       // 23
  configFile.println(pir_port);        // 24
  configFile.println(irf520_port);     // 25
  configFile.println(sd_miso);         // 26
  configFile.println(sd_mosi);         // 27
  configFile.println(sd_cs);           // 28
  configFile.println(sd_sclk);         // 29
  configFile.println(beeper_port);     // 30
  configFile.println(nrf_ce);          // 31
  configFile.println(nrf_cs);          // 32

  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "\nPorts saved");
  // setup_ports();
  return true;
} // saveConfig

bool removeHW()
{
  if (!LittleFS.remove(HARDWARECONFIG_FILE))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete HardwareConfig");
    //    return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "Hardware Config File removed");
  if (LittleFS.remove(PORT_FILE))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete PORT Config");
    //   return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "PORT File removed");

  RexPrintfln((char *) "Remove HW ended");
  return true;
}

void spiffs_setup()
{
  if (!LittleFS.begin())
  {
#ifndef ARDUINO_ARCH_ESP8266
    if (logmodus)
      RexPrintfln((char *) "LittleFS not initialised. Initiliasing ... ");
    LittleFS.format();
    delay(1000);
    if (!LittleFS.begin(true))
    {
#endif

      if (logmodus)
        RexPrintfln((char *) "Failed to mount file system");

      return;
#ifndef ARDUINO_ARCH_ESP8266
    }
    else
      saveConfig();
#endif
  }
  if (logmodus)
    RexPrintfln((char *) "LittleFS file system mounted");
#ifndef ARDUINO_ARCH_ESP8266
  RexPrintf((char *) "\n\nTotal space: %10u\n", LittleFS.totalBytes());
  RexPrintf((char *) "Used space: %10u   Free Space in KB:\n", (LittleFS.totalBytes() - LittleFS.usedBytes() / 1024));
#endif
  listDir(LittleFS, "/", 0);

  delay(100);
  if (!loadConfig())
  {
    if (logmodus)
      RexPrintfln((char *) "No config available.");
    saveConfig();
  }
  else
  {
    if (logmodus)
      RexPrintfln((char *) "Config loaded");
  }

  if (!loadHW())
  {
    if (logmodus)
      RexPrintfln((char *) "No Hardware Config override file found");
    saveConfig();
  }
  else
  {
    if (logmodus)
      RexPrintfln((char *) "HARDWARE Config loaded from file");
  }
}

#else

bool removeConfig()
{
}
bool saveConfig()
{
  return false;
} // saveConfig

bool loadHW()
{
  return false;
} // loadHW

bool saveHW()
{
  return false;
} // saveConfig

bool loadPorts()
{

  return false;
} // loadPort

bool savePorts()
{
  return false;
} // saveConfig

bool removeHW()
{
}

void spiffs_setup()
{
}
#warning Compiling WITHOUT LittleFS support

#endif
