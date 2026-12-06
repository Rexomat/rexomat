//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"

#define SKILL -ID "amzn1.ask.skill.61adc397-77a8-4535-84b6-1b8f0046e3ef" // not used here, test

String alexa_dev1 = CONFIG_ALEXA_DEV1;
String alexa_dev2 = CONFIG_ALEXA_DEV2;
String alexa_dev3 = "-";
String alexa_dev4 = "-";

bool isrelais1SWOn = false;
bool isrelais2SWOn = false;
bool isrelais3SWOn = false;
bool isrelais4SWOn = false;
int alexa_devs = 0;
#define MAXDEVICES 2

#if USE_ALEXA == 1
#ifdef ARDUINO_ARCH_ESP8266
// #include <ESP8266WiFi.h>
// #include <WiFi.h>

#else
#include <WiFi.h>

#endif

// Modified local Lib
#include "Espalexa.h"

// on/off callbacks
void relais1SWOn(EspalexaDevice *dev);
void relais2SWOn(EspalexaDevice *dev);
void relais3SWOn(EspalexaDevice *dev);
void relais4SWOn(EspalexaDevice *dev);

boolean wifiConnected = true;
Espalexa espalexa;

// prototypes
boolean connectWifi();

// 1 #include H_WEBSERVER
extern A_WEBSERVER *http_server;

void wemos_setup()
{
  RexPrintf((char *) "\rAlexa Setup\n");
  alexa_devs = 0;
  if (alexa_dev1.indexOf("-") < 0)
  {
    espalexa.addDevice(alexa_dev1, relais1SWOn, EspalexaDeviceType::whitespectrum); // color temperature (white spectrum) device
    RexPrintf((char *) "\rRegistriere Alexa Device %s", alexa_dev1);
    alexa_devs++;
  }
  if (alexa_dev2.indexOf("-") < 0)
  {

    espalexa.addDevice(alexa_dev2, relais2SWOn, EspalexaDeviceType::whitespectrum); //
    alexa_devs++;
  }
  if (alexa_dev3.indexOf("-") < 0)
  {
    espalexa.addDevice(alexa_dev3, relais3SWOn, EspalexaDeviceType::whitespectrum); // color temperature (white spectrum) device
    alexa_devs++;
  }
  if (alexa_dev4.indexOf("-") < 0)
  {

    espalexa.addDevice(alexa_dev4, relais4SWOn, EspalexaDeviceType::whitespectrum); //
    alexa_devs++;
  }
  if (alexa_devs)
  {
    espalexa.begin(http_server);
    //  RexPrintf((char *) "\rAdding %d Alexa devices\n",alexa_devs);
  }
  // if(logmodus) RexPrintfln((char *) "Adding switches upnp broadcast responder");
}

void wemos_loop()
{
  espalexa.loop();
}

void relais1SWOn(EspalexaDevice *dev)
{
  int ivalue = dev->getValue();
  // RexPrintf((char *) "Alexa relais1 . Value %d",ivalue);
  if (bitRead64(station_config, CONFIG_HAS_THERMY))
  {
    set_temp(ivalue);
  }
  else if (bitRead64(station_config, CONFIG_HAS_ROLLO))
  {
    if (ivalue == 129)
    {
      sw_relais1_onoff(0);
      sw_relais2_onoff(0);
      isrelais1SWOn = false;
      isrelais2SWOn = false;
    }
    else if (ivalue > 0)
    {
      sw_relais1_onoff(1);
      isrelais1SWOn = true;
      isrelais2SWOn = false;
    }
    else
    {
      sw_relais2_onoff(1);
      isrelais2SWOn = true;
      isrelais1SWOn = false;
    }
    //    sensor_has_changed = 1;
  }
  else
  {
    if (ivalue > 0)
    {
      sw_relais1_onoff(1);
      isrelais1SWOn = true;
    }
    else
    {
      sw_relais1_onoff(0);
      isrelais1SWOn = false;
    }
    //   sensor_has_changed = 1;
    //   return isrelais2SWOn;
  }
}

void relais2SWOn(EspalexaDevice *dev)
{
  int ivalue = dev->getValue();
  // RexPrintf((char *) "Alexa relais2 . Value %d",ivalue);

  if (bitRead64(station_config, CONFIG_HAS_THERMY))
  {
    set_temp(ivalue);
  }
  //  else
  {
    if (ivalue == 129)
    {
      sw_relais1_onoff(0);
      sw_relais2_onoff(0);
      isrelais1SWOn = false;
      isrelais2SWOn = false;
    }
    else if (ivalue > 0)
    {
      sw_relais2_onoff(1);
      isrelais2SWOn = true;
    }
    else
    {
      sw_relais2_onoff(0);
      isrelais2SWOn = false;
    }
    //   return isrelais1SWOn;
  }
}

void relais3SWOn(EspalexaDevice *dev)
{
  int ivalue = dev->getValue();
  // RexPrintf((char *) "Alexa relais3 . Value %d",ivalue);

  if (bitRead64(station_config, CONFIG_HAS_ROLLO))
  {
    if (ivalue == 129)
    {
      sw_relais3_onoff(0);
      sw_relais4_onoff(0);
      isrelais3SWOn = false;
      isrelais4SWOn = false;
    }
    else if (ivalue > 0)
    {
      sw_relais3_onoff(1);
      isrelais3SWOn = true;
      isrelais4SWOn = false;
    }
    else
    {
      sw_relais4_onoff(1);
      isrelais4SWOn = true;
      isrelais3SWOn = false;
    }
  }
  else
  {
    if (ivalue > 0)
    {
      sw_relais3_onoff(1);
      isrelais3SWOn = true;
    }
    else
    {
      sw_relais3_onoff(0);
      isrelais3SWOn = false;
    }
    //   return isrelais2SWOn;
  }
}

void relais4SWOn(EspalexaDevice *dev)
{
  int ivalue = dev->getValue();
  if (bitRead64(station_config, CONFIG_HAS_ROLLO))
  {
    if (ivalue == 129)
    {
      sw_relais3_onoff(0);
      sw_relais4_onoff(0);
      isrelais3SWOn = false;
      isrelais4SWOn = false;
    }
    else if (ivalue > 0)
    {
      sw_relais4_onoff(1);
      isrelais4SWOn = true;
      isrelais3SWOn = false;
    }
    else
    {
      sw_relais3_onoff(1);
      isrelais3SWOn = true;
      isrelais4SWOn = false;
    }
  }
  else
  {
    if (ivalue > 0)
    {
      sw_relais4_onoff(1);
      isrelais4SWOn = true;
    }
    else
    {
      sw_relais4_onoff(0);
      isrelais4SWOn = false;
    }
    //   return isrelais2SWOn;
  }
}

#else
void wemos_loop()
{
}
void wemos_setup()
{
}
#endif
