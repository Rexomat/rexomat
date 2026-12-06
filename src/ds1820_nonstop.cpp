//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>

#include <OneWire.h>
#include "rex.h"

// OneWire DS18S20, DS18B20, DS1822 Temperature Example
//
// http://www.pjrc.com/teensy/td_libs_OneWire.html
//
// The DallasTemperature library can do all this work for you!
// http://milesburton.com/Dallas_Temperature_Control_Library

#include "rex.h"

#define ONEWIRE_PIN CONFIG_1WIRE_DEFAULT_PORT

OneWire *ds = NULL; // on pin 2 (a 4.7K resistor from data pin to V+ is necessary)
byte onewires_found = 0;
volatile int active_1wire;

/*
if ((mqtt_extern_sensor[0] != '-') && !strcmp(topic, mqtt_extern_sensor))
  {
    if(mqtt_logmodus) RexPrintf((char *) "Extern Temp :");
    ivalue[ilength] = 0;
    if(mqtt_logmodus) RexPrintfln(ivalue);
    extern_temp = atof(ivalue);
  }
*/
#if HAS_1WIRE_STORE == 1

ONEW1_mess *onewire1 = NULL, *onewire2 = NULL, *externtemp = NULL;

bool save1W()
{
  // Open config file for writing.
  // if(!onewires_found) return 0;
  char dumsel[16];
  sprintf(dumsel, "/1W%02d%02d%02d.csv", days(), months(), years());
  File configFile = LittleFS.open(dumsel, "w");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open 1wire Messwerte file for writing");
    return false;
  }
  if (onewire1 != NULL)
    for (int x = 0; x < onewire1->pos; x++)
    {
      //     dtostrf(onewire1->messwert[x], 0, 2, dumsel);

      configFile.print(onewire1->messwert[x]); //  1
      configFile.print(';');                   //  1
    }
  configFile.println(""); //  1
  if (onewire2 != NULL)
    for (int x = 0; x < onewire2->pos; x++)
    {
      //    dtostrf(onewire2->messwert[x], 0, 2, dumsel);

      configFile.print(onewire2->messwert[x]); //  1
      configFile.print(';');                   //  1
    }
  if (externtemp != NULL)
    for (int x = 0; x < externtemp->pos; x++)
    {
      //    dtostrf(onewire2->messwert[x], 0, 2, dumsel);

      configFile.print(externtemp->messwert[x]); //  1
      configFile.print(';');                     //  1
    }
  // Save SSID and PSK. Always append new entries

  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Config EMAIL saved");
  return true;
} // save

void onewire_store()
{
  if (onewires_found && onewire1->pos < 1450)
  {
    onewire1->messwert[onewire1->pos++] = onewirepool[0].messwert;
    if (onewires_found == 2)
    {
      onewire2->messwert[onewire2->pos++] = onewirepool[1].messwert;
    }
  }
  if (externtemp != NULL)
    externtemp->messwert[externtemp->pos++] = extern_temp;
}

void onewire_store_reset()
{
  save1W();
  if (onewire1 != NULL)
    onewire1->pos = 0;
  if (onewire2 != NULL)
    onewire2->pos = 0;
  if (externtemp != NULL)
    externtemp->pos = 0;
}
#endif

onewiredevice onewirepool[MAX_1WIRE_DEVICES];

void onewire_init()
{
  pinMode(onewire_port, INPUT);
  // digitalWrite(onewire_port, 0);   //

  if (ds != NULL)
    delete ds;
  ds = new OneWire(onewire_port);
  RexPrintfln((char *) "OneWire Initialized");
  delay(1000);
}

//
// Find 1Wire Devices on the bus, store the ID
//
byte ds1820_discover()
{
  byte i, cnt = 0, x = 0;
  int matched;
  onewires_found = 0;
  while (1)
  {
    if (!ds->search(onewirepool[onewires_found].addr))
    {
      if (x++)
      {
        if (logmodus)
          RexPrintf((char *) "No more addresses. Found %d devices", cnt);
        //      if(logmodus) RexPrintfln((char *) "");
        ds->reset_search();
        delay(250);
        return cnt;
      }
    }
    if (onewirepool[onewires_found].addr[0] != 0)
    {
      if (logmodus)
        RexPrintf((char *) "1Wire found , Addr = ");
      for (i = 0; i < 8; i++)
      {
        if (logmodus)
          Serial.print(onewirepool[onewires_found].addr[i], HEX);
        if (logmodus)
          RexPrintf((char *) ":");
      }
      // the first ROM byte indicates which chip
      switch (onewirepool[onewires_found].addr[0])
      {
      case 0x10:
        RexPrintfln((char *) "  Chip = DS18S20"); // or old DS1820
        onewirepool[onewires_found].type_s = 1;
        break;
      case 0x28:
        RexPrintfln((char *) "  Chip = DS18B20");
        onewirepool[onewires_found].type_s = 0;
        break;
      case 0x22:
        RexPrintfln((char *) "  Chip = DS1822");
        onewirepool[onewires_found].type_s = 0;
        break;
      default:
        RexPrintfln((char *) "Device is not a DS18x20 family device.");
      }

      matched = 0;
      for (int xy = 0; xy < cnt; xy++)
      {
        if (!strcmp((const char *)onewirepool[onewires_found].addr, (const char *)onewirepool[xy].addr))
          matched = 1;
      }
      if (matched)
      {
        if (logmodus)
          Serial.print("\n Error , double 1Wire ID , not added\n");
      }
      else
      {
        cnt++;
#if HAS_1WIRE_STORE == 1
        if (cnt == 1)
          onewire1 = new ONEW1_mess;
        else if (cnt == 2)
          onewire2 = new ONEW1_mess;
#endif
        if (++onewires_found >= MAX_1WIRE_DEVICES)
          return cnt;
      }

      if (logmodus)
        RexPrintfln((char *) "");
    }
  }
}

void ds1820_prepare()
{

  ds->reset();
  ds->select(onewirepool[active_1wire].addr);
  ds->write(0x44, 1); // start conversion, with parasite power on at the end
}

void read_values()
{
  byte i;
  byte present = 0;
  byte type_s;
  byte data[12];
  static int first_run = 1;
  // byte addr[8];

  // we might do a ds->depower() here, but the reset will take care of it.

  present = ds->reset();
  ds->select(onewirepool[active_1wire].addr);
  ds->write(0xBE); // Read Scratchpad
  if (first_run)
  {
    if (logmodus)
      RexPrintf((char *) "  Data = ");
    if (logmodus)
      Serial.print(present, HEX);
    if (logmodus)
      RexPrintf((char *) " ");
  }
  for (i = 0; i < 9; i++)
  { // we need 9 bytes
    data[i] = ds->read();
    if (first_run)
    {
      if (logmodus)
        Serial.print(data[i], HEX);
      if (logmodus)
        RexPrintf((char *) " ");
    }
  }
  if (first_run)
  {
    if (logmodus)
      RexPrintf((char *) " CRC=");
    if (logmodus)
      Serial.println(OneWire::crc8(data, 8), HEX);
    if (logmodus)
      RexPrintfln((char *) "");
  }
  // Convert the data to actual temperature
  // because the result is a 16 bit signed integer, it should
  // be stored to an "int16_t" type, which is always 16 bits
  // even when compiled on a 32 bit processor.
  int16_t raw = (data[1] << 8) | data[0];
  if (onewirepool[onewires_found].type_s)
  {
    raw = raw << 3; // 9 bit resolution default
    if (data[7] == 0x10)
    {
      // "count remain" gives full 12 bit resolution
      raw = (raw & 0xFFF0) + 12 - data[6];
    }
  }
  else
  {
    byte cfg = (data[4] & 0x60);
    // at lower res, the low bits are undefined, so let's zero them
    if (cfg == 0x00)
      raw = raw & ~7; // 9 bit resolution, 93.75 ms
    else if (cfg == 0x20)
      raw = raw & ~3; // 10 bit res, 187.5 ms
    else if (cfg == 0x40)
      raw = raw & ~1; // 11 bit res, 375 ms
    //// default is 12 bit resolution, 750 ms conversion time
  }
  //  celsius = (float)raw / 16.0;
  onewirepool[active_1wire].messwert = (float)raw / 16.0;
  // fahrenheit = celsius * 1.8 + 32.0;
  // if(logmodus) RexPrintf((char *) "  Temp%d = %.1f", active_1wire,onewirepool[active_1wire].messwert);
  // if(logmodus) RexPrintfln(onewirepool[active_1wire].messwert);
  // if(logmodus) RexPrintfln((char *) " Celsius, ");
  first_run = 0;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////
//// NEW , triggers 1820 when not triggered before and exit, when already trigged check if enough time has done since trigger,
/// when yes return temperature or exit, Values are stored in global array
// call ds1820_discover() before first call off read_ds1820()
void read_ds1820(void)
{
  static long counter = 0;
  int xx = 0;
  static byte ds1820is_prepared = 0;

  //  if ( onewires_found == 0 ) return; // UnnÃ¶tig !?
  while (xx < onewires_found)
  {
    active_1wire = xx;
    if (!ds1820is_prepared)
    {
      ds1820_prepare();
      if (xx == (onewires_found - 1))
      {
        ds1820is_prepared = 1;
        counter = millis() + 700;
        continue;
      }
    }
    if (counter < millis())
    {
      read_values();
      ds1820_prepare();
      if (xx == (onewires_found - 1))
      {
        counter = millis() + 700;
      }
    }
    xx++;
  }
}
