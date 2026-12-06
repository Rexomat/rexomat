//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//

#include "rex.h"
#include <Wire.h>
long adc_value;

#define ADC_DELI_NUM 12        // Anzahl der Werte , adjustable
#define SWITCHOVER_DELAY 60000 // 60 Sec

float adc_delimiter[ADC_DELI_NUM] = {M_VBATT_MIN_ALERT, M_VBATT_MAX_ALERT, M_ABATT_MIN_ALERT, M_ABATT_MAX_ALERT, M_VPANEL_MIN_ALERT, M_VPANEL_MAX_ALERT, M_APANEL_MIN_ALERT, M_APANEL_MAX_ALERT, M_VUSE_MIN_ALERT, M_VUSE_MAX_ALERT, M_AUSE_MIN_ALERT, M_AUSE_MAX_ALERT};
String adc_deli_desc[] = {"Bat min V ", "Bat max V", "Bat min A", "Bat max A", "Panel min V ", "Panel max V", "Panel min A", "Panel max A", "Out min V", "Out max V", "Out min A", "Out max A"};

float analog_values[ACTIVE_ADCS];
float analog_calibrate[ACTIVE_ADCS];
float analog_multi[ACTIVE_ADCS];
float analog_printables[ACTIVE_ADCS];

#if USE_NO_LittleFS == 0
// #include "LittleFS.h"
#ifdef ARDUINO_ARCH_ESP8266
#include <LittleFS.h>
#else
// #include "ESP_LittleFS.h"
#include "LittleFS.h"
#endif
// #include <LittleFS.h>
bool save_ads_config()
{
  // open file for reading.
  File configFile = LittleFS.open("/ads.txt", "wb");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open ads.txt.");
    return false;
  }
  configFile.write((byte *)&analog_calibrate[0], (sizeof(float) * ACTIVE_ADCS));
  configFile.write((byte *)&analog_multi[0], (sizeof(float) * ACTIVE_ADCS));
  configFile.write((byte *)&adc_delimiter[0], (sizeof(float) * ADC_DELI_NUM));
  RexPrintfln((char *) "ADC Config saved");
  configFile.close();

  return true;
}

bool load_ads_config()
{
  // open file for reading.
  File configFile = LittleFS.open("/ads.txt", "r");
  if (!configFile)
  {
    //   if(logmodus) RexPrintfln((char *) "Failed to open ads.txt. I try to create it");
    save_ads_config();
    File configFile = LittleFS.open("/ads.txt", "r");
    if (!configFile)
    {
      RexPrintfln((char *) "Failed to create ads.txt. Check Flash Parameter ");
      return false;
    }
  }
  configFile.readBytes((char *)&analog_calibrate[0], (sizeof(float) * ACTIVE_ADCS));
  configFile.readBytes((char *)&analog_multi[0], (sizeof(float) * ACTIVE_ADCS));
  configFile.readBytes((char *)&adc_delimiter[0], (sizeof(float) * ADC_DELI_NUM));
  RexPrintfln((char *) "ADC Config loaded");
  configFile.close();
  return true;
}

#else
bool save_ads_config() { return false; }
bool load_ads_config() { return false; }
#endif

int active_adcs = 0;

void check_switchover() // Check if the criteria for Solar Switch to -> Inverter/220v or Back to 220V base occures
{
  static int chk_sw = 0;
  static long chk_timer = 0;
  if (analog_printables[4] <= 0 && analog_printables[6] <= 0)
    return;
  // if((analog_printables[7] < adc_delimiter[M_VP_MIN] || analog_printables[4] < adc_delimiter[M_VB_MIN]) && (pinmode[5] == LOW))  // switch Off
  //  if((analog_printables[7] < adc_delimiter[M_VP_MIN] || analog_printables[4] < adc_delimiter[M_VB_MIN]))  // switch Off
  if (analog_printables[4] < adc_delimiter[M_VB_MIN] && analog_printables[6] < adc_delimiter[M_VB_MIN]) // switch Off
  {
    chk_sw = 1;
    if (chk_timer == 0)
      chk_timer = millis();
  }
  else if (analog_printables[7] > adc_delimiter[M_VP_MAX] && ((analog_printables[4] > adc_delimiter[M_VB_MAX] || analog_printables[6] > adc_delimiter[M_VB_MAX]))) // Switch ON
                                                                                                                                                                   // else if(analog_printables[4] > adc_delimiter[M_VB_MAX])     // Switch ON
  {
    chk_sw = 2;
    if (chk_timer == 0)
      chk_timer = millis();
  }
  else
  {
    chk_sw = 0;
    chk_timer = 0;
  }
  if (chk_sw)
  {
    if ((chk_timer + SWITCHOVER_DELAY) < millis()) // In this case relais 5 triggers Schütz with 2 x opener & 2 x Closer to ensure 220V switch over
    {
      if (chk_sw == 2)
        switch_relaisx8(5, INACTIVE_STATE);
      else
        switch_relaisx8(5, ACTIVE_STATE);
      chk_timer = 0;
    }
  }
}

void check_notfallAUS() // Check if the criteria for Solar Switch to -> Inverter/220v or Back to 220V base occures
{
  if (analog_printables[4] <= 0 && analog_printables[6] <= 0)
    return;

  if (analog_printables[4] < adc_delimiter[M_VB_MIN] && analog_printables[6] < adc_delimiter[M_VB_MIN]) // switch Off
  {
    switch_relaisx8(5, INACTIVE_STATE); // Inverter AUS
    switch_relaisx8(1, INACTIVE_STATE); // 24 V Output Aus
    delay(50);
  }
}

void ads_init()
{
  for (int x = 0; x < ACTIVE_ADCS; x++)
  {
    analog_calibrate[x] = 0.0;
    analog_multi[x] = 1.0;
    analog_printables[x] = 0.0;
    analog_values[x] = 0.0;
  }
}

int adc_data_mode = 1; // if 0 RAW DATA is send

// #define ADC_MAX_RESOLUTION    0x0fff        // 8 Bit
#define ADC_MAX_RESOLUTION 0xffff // 16 Bit     // for 50 A Sensor

// ADC Defines
#define I2C_CLIENT_READ_ADC_ALL 53
#define I2C_CLIENT_READ_ADC_ONE 54
#define I2C_CLIENT_READ_ADC_CONTINOUS_MODE 55 // Continous read ADC as soon as possible
#define I2C_CLIENT_READ_ADC_INTERVALL_MODE 56

void i2c_ADC_init() // Initalisre Client Atmega
{
  I2C_init(oled_sda, oled_scl);
  XTRAWire.beginTransmission(I2C_ADC_DEVIVE_ID);
  delay(5);
  XTRAWire.write(I2C_CLIENT_READ_ADC_CONTINOUS_MODE);
  XTRAWire.endTransmission();
  delay(20);
  XTRAWire.beginTransmission(I2C_ADC_DEVIVE_ID);
  XTRAWire.write(I2C_CLIENT_READ_ADC_ALL);
  XTRAWire.endTransmission();
  delay(1);
  RexPrintf((char *) "\n ADC I2C Init done");
}

void i2c_ADC_read()
{
  XTRAWire.requestFrom(I2C_ADC_DEVIVE_ID, sizeof(int16_t) * 8); // request bytes from ARDUINO at Adress 10
  delay(5);
  byte recvdata;
  int recvi = 0;
  byte *bytes = (byte *)&recvi;
  int y = 0, zaehl = 0;
  if (XTRAWire.available())
  {
    //                       RexPrintf((char *) "\nADC found\n");

    do
    {

      recvdata = XTRAWire.read();
      //                         if(logmodus) RexPrintf((char *) "Readbytes Return %x :", recvdata);
      bytes[y++] = recvdata;
      if (y == 2)
      {
        //                           if(logmodus) RexPrintf((char *) "Readbytes INT : %d\n", recvi);
        analog_values[zaehl] = recvi * 1.0;
        if (logmodus)
          RexPrintf((char *) "ADC%d : %f - ", zaehl, analog_values[zaehl]);
        zaehl++;
        y = 0;
        recvi = 0;
      }
    } while (XTRAWire.available() && zaehl < 8);
    RexPrintf((char *) "\r");
    while (XTRAWire.available())
      ;
  }
}

#if BUILD_SYS == SYS_FEUCHTE_LICHT
#define INTERN_ADC1 39
#define INTERN_ADC2 35
#define INTERN_ADC3 34
#define INTERN_ADC4 36

void ads_setup(void)
{
  // Local ADC
  analogReadResolution(11); // Builtin ESP ADC to 12 Bit
  /*pinMode(INTERN_ADC1,INPUT);
  pinMode(INTERN_ADC2,INPUT);
  pinMode(INTERN_ADC3,INPUT);
  pinMode(INTERN_ADC4,INPUT);*/
  load_ads_config();
}

int ads_loop(void)
{
  static int lupo = 0;

    int x = lupo;
    switch (x)
    {
    case 0:
      analog_values[x] = analogRead(INTERN_ADC1);
      break;
    case 1:
      analog_values[x] = analogRead(INTERN_ADC2);
      break;
    case 2:
      analog_values[x] = analogRead(INTERN_ADC3);
      break;
    case 3:
      analog_values[x] = analogRead(INTERN_ADC4);
      break;
    }

    analog_printables[x] = ((analog_values[x] - analog_calibrate[x]) * analog_multi[x]);
    RexPrintf((char *) "Sensor %d %f -- %f\n",x,analog_printables[x],analog_values[x]);
    // if(analog_printables[x] > 50 ) analog_printables[x]=0.00;

    lupo++;
    if (lupo >= ACTIVE_ADCS)
      lupo = 0;

    return 0;
}

int ads_initloop(){return 0;};

int loopcnt = 0;

#elif ACTIVE_ADCS > 1 && USE_ADC_SPI == 0

// #include <Wire.h>
#include <Adafruit_ADS1x15.h>
// #include <ADS1115.h>

// #include <Arduino.h>
//  Adafruit_ADS1115 ads;  /* Use this for the 16-bit version */

#define ADS1 0x48
#define ADS2 0x49

Adafruit_ADS1X15 ads1; /* Use thi for the 12-bit version */
Adafruit_ADS1X15 ads2; /* Use thi for the 16-bit version */
/*#if not defined ACTIVE_ADCS
#define ACTIVE_ADCS  8
#endif*/

void ads_setup(void)
{
  // The ADC input range (or gain) can be changed via the following
  // functions, but be careful never to exceed VDD +0.3V max, or to
  // exceed the upper and lower limits if you adjust the input range!
  // Setting these values incorrectly may destroy your ADC!
  //                                                                ADS1015  ADS1115
  //                                                                -------  -------
  // ads.setGain(GAIN_TWOTHIRDS);  // 2/3x gain +/- 6.144V  1 bit = 3mV      0.1875mV (default)
  // ads.setGain(GAIN_ONE);        // 1x gain   +/- 4.096V  1 bit = 2mV      0.125mV
  // ads.setGain(GAIN_TWO);        // 2x gain   +/- 2.048V  1 bit = 1mV      0.0625mV
  // ads.setGain(GAIN_FOUR);       // 4x gain   +/- 1.024V  1 bit = 0.5mV    0.03125mV
  // ads.setGain(GAIN_EIGHT);      // 8x gain   +/- 0.512V  1 bit = 0.25mV   0.015625mV
  // ads.setGain(GAIN_SIXTEEN);    // 16x gain  +/- 0.256V  1 bit = 0.125mV  0.0078125mV
  if (bitRead64(station_config, CONFIG_HAS_CLIENT_ADC))
  {
    ads1.begin(ADS1);
    ads2.begin(ADS2);
    i2c_ADC_init();
  }
  else
  {
    ads_init();
    XTRAWire.begin(oled_sda, oled_scl);
    ads1.begin(ADS1, &XTRAWire);
    // ads2.begin(ADS2,&XTRAWire);

    ads1.setGain(GAIN_TWOTHIRDS); // 1x gain   +/- 4.096V  1 bit = 2mV      0.125mV
    ads2.setGain(GAIN_ONE);       // 1x gain   +/- 4.096V  1 bit = 2mV      0.125mV

    // ads1.begin(); ads2.begin();
    XTRAWire.beginTransmission(ADS1);
    int error = XTRAWire.endTransmission();
    if (error == 0)
    {
      //  ads1.begin(ADS1,&XTRAWire); ads2.begin(ADS2,&XTRAWire);
    }
    else
    {
      bitClear64(station_config, CONFIG_HAS_ADS1015); // ADS not found , disable it
      RexPrintf((char *) "ADS1115 ADC Wandler per I2C nicht gefunden, wird disabled\n");
    }
  }
  load_ads_config();
}

int ads_loop(void)
{
  static int lupo = 0;

  int x = lupo;
  if (bitRead64(station_config, CONFIG_HAS_CLIENT_ADC))
  {

    i2c_ADC_read();
    for (x = 0; x < ACTIVE_ADCS; x++)
    {
      // 50Ampere Module special handling
      if (x == 3 || x == 2) // 50 Ampere Module
      {
        analog_printables[x] = ((analog_values[x]) - (ADC_MAX_RESOLUTION)) * 5 / ADC_MAX_RESOLUTION / analog_calibrate[x] - analog_multi[x]; // aus dem WWW for 50A Sensor at 16 Bit ADC 65535
      }
      else
      {
        analog_printables[x] = ((analog_values[x] - analog_calibrate[x]) * analog_multi[x]);
        //         if(analog_printables[x] > 50 ) analog_printables[x]=0.00;
      }
    }
  }

  else
  {
    // 50Ampere Module special handling
    if (x > 3) //
    {
      analog_values[x] = ads1.readADC_SingleEnded(x - 4);
    }
    else
      analog_values[x] = ads1.readADC_SingleEnded(x);

    if (x == 3 || x == 2) // 50 Ampere Module
    {
      analog_printables[x] = ((analog_values[x]) - (ADC_MAX_RESOLUTION)) * 5 / ADC_MAX_RESOLUTION / analog_calibrate[x] - analog_multi[x]; // aus dem WWW for 50A Sensor at 16 Bit ADC 65535
    }
    else
    {
      analog_printables[x] = ((analog_values[x] - analog_calibrate[x]) * analog_multi[x]);
      if (analog_printables[x] > 50)
        analog_printables[x] = 0.00;
    }

    //   delay(1); yield();
    lupo++;
    if (lupo >= ACTIVE_ADCS)
      lupo = 0;
  }
  return 0;
}

int loopcnt = 0;

int ads_initloop()
{
  int xx = 0;
  RexPrintf((char *) "\r ADC Active : %d Loop %d", ACTIVE_ADCS, loopcnt);
  if (loopcnt == 1)
    return 0;
  while (xx < ACTIVE_ADCS)
  {
    // 50Ampere Module special handling
    if (xx > 3) //
    {
      RexPrintf((char *) "\r ADS1 %d", xx);
      analog_values[xx] = ads1.readADC_SingleEnded(xx - 4);
    }
    else
    {
      RexPrintf((char *) "\r ADS2 %d", xx);
      analog_values[xx] = ads1.readADC_SingleEnded(xx);
    }

    if (xx == 3 || xx == 2) // 50 Ampere Module
    {
      analog_printables[xx] = ((analog_values[xx]) - (ADC_MAX_RESOLUTION)) * 5 / ADC_MAX_RESOLUTION / analog_calibrate[xx] - analog_multi[xx]; // aus dem WWW for 50A Sensor at 16 Bit ADC 65535
    }
    else
    {
      analog_printables[xx] = ((analog_values[xx] - analog_calibrate[xx]) * analog_multi[xx]);
      if (analog_printables[xx] > 50)
        analog_printables[xx] = 0.00;
    }
    xx++;
    RexPrintf((char *) "XX %d", xx);
    if (xx > 7)
    {
      RexPrintf((char *) "BAD XX %d", xx);
      loopcnt++;
      return 1;
    }
    delay(1);
  }

  return 0;
}

#elif USE_ADC_SPI == 0
// long adc_value;

int ads_initloop()
{
  return 0;
}

int ads_loop(void)
{
  adc_value = analogRead(CONFIG_SINGLE_ADC_PORT);
  return 0;
}

void ads_setup(void)
{
}

/*bool save_ads_config()
{
  return true;
}
bool load_ads_config()
{
  return true;
}
*/
#warning NO ADC1015/1115 Support compiled
#endif
