//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>
#include "rex.h"

// all if(logmodus) RexPrintf's are using F("") to reduce SRAM Size

// Libraries ------------------------------------------------------
#include <Time.h>
#ifdef ARDUINO_ARCH_ESP8266
// #include <ESP8266WiFi.h>
#include <WiFiUDP.h>
WiFiUDP ntpUDP;
#elif defined ARDUINO_ARCH_ESP32
#include <WiFi.h>
#include <WiFiUDP.h>
WiFiUDP ntpUDP;
#else
#include H_WEBSERVER
EthernetUDP ntpUDP;
#endif

#include <NTPClient.h>

#define NTP_OFFSET 2 * 60 * 60  // In seconds
#define NTP_INTERVAL 600 * 1000 // In miliseconds
char time_server[32] = "192.168.2.200";

tm mytm;

bool FloatToTime(float seconds_since_epoch, bool local_time, struct tm *timest)
{
  struct tm *ret;
  time_t t = (time_t)seconds_since_epoch;
  if (local_time)
    ret = localtime(&t);
  else
    ret = gmtime(&t);
  if (ret == NULL)
    return false;
  memcpy(timest, ret, sizeof(struct tm));
  return true;
}

// Sommer / Winterzeit
byte sm_month = 3, sm_week = 4, sm_day = 6;
byte wt_month = 10, wt_week = 4, wt_day = 6;
uint64_t localepoch;

// WiFiUDP ntpUDP;
NTPClient *timeClient;

void settimeoffset(int offi)
{
  timeClient->setTimeOffset(offi);
}

byte check_summertime()
{
  if (months() > sm_month && months() < wt_month)
    return true; // Summer
  if (months() < sm_month || months() > wt_month)
    return false; // Winter
  if (((months() == sm_month) && (hours() + 24 * days()) >= (1 + 24 * (31 - (5 * years() / 4 + 4) % 7))) || (months() == wt_month && (hours() + 24 * days())) < ((1 + 24 * (31 - (5 * years() / 4 + 1) % 7))))
    return true;
  else
    return false;
  return false;
}

int time_offset = 3600; /// Offset Winterzeit , 7200 Sommerzeit
bool dst = false;

void dst_check()
{
  if (check_summertime())
  {
    time_offset=7200;
    timeClient->setTimeOffset(time_offset);
    // if(!dst) ntp_reload();
    dst = true;
  }
  else
  {
    time_offset=3600;
    timeClient->setTimeOffset(time_offset);

    //   if(dst) ntp_reload();
    dst = false;
  }
}

#include <WiFiClient.h>
// Setup Routine ----------------------------------------------------
void ntp_setup()
{

  if (logmodus)
    RexPrintfln((char *) "NTP started\n");
  if (timeClient != NULL)
  {
    timeClient->end();
    delete timeClient;
  }
  timeClient = new NTPClient(ntpUDP, time_server, time_offset, NTP_INTERVAL);
  timeClient->begin();
  int x = 1000;
  while (!timeClient->isTimeSet() && x--)
  {
    delay(10);
  }
  if (x)
    RexPrintf((char *) "\n Get NTP Time");
  else
    RexPrintf((char *) "\nNo NTP TIME");
}

void ntp_update()
{
  timeClient->update();
}

void ntp_reload() // do not use
{
  timeClient->end();
  delete timeClient;
  if (logmodus)
    RexPrintfln((char *) "NTP restarted\n");
  timeClient = new NTPClient(ntpUDP, time_server, time_offset, NTP_INTERVAL);
  timeClient->begin();
}

void refresh_date()
{
  FloatToTime(timeClient->getEpochTime(), true, &mytm);
}

int seconds() { return timeClient->getSeconds(); }
int minutes() { return timeClient->getMinutes(); }
int hours() { return timeClient->getHours(); }

// int days(){ return timeClient->getDate(); }
// int days(){ return timeClient->getDay(); }
/*
//int months(){ return timeClient->getMonth();}
//int years(){ return timeClient->getYear();}
int dayofweek() { return timeClient->getDay();}
unsigned long epochtime() { return timeClient->getEpochTime(); }
*/
// int seconds(){ return  mytm.tm_sec; }
// int minutes(){return mytm.tm_min; }
// int hours() {return mytm.tm_hour; }

// int days(){ return timeClient->getDate(); }
int days()
{
  refresh_date();
  return mytm.tm_mday;
}
// int months(){ return timeClient->getMonth();}
// int years(){ return timeClient->getYear();}
int dayofweek() { return timeClient->getDay(); }
unsigned long epochtime() { return timeClient->getEpochTime(); }
/*
int days(){ return 1; }
*/
int months()
{
  refresh_date();
  return mytm.tm_mon + 1;
}
int years()
{
  refresh_date();
  return mytm.tm_year + 1900;
}

char dat[16];

char *datum()
{
  sprintf(dat, "%02d%02d%02d%02d%02d%02d", hours(), minutes(), seconds(), mytm.tm_mday, mytm.tm_mon + 1, mytm.tm_year - 100);
  return dat;
}
// Loop Routine ----------------------------------------------------
void ntp_run()
{
  static int osec = 0;

  timeClient->update();
}
