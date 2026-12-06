
#include "rex.h"

#if FTP_SERVER == 1

#if defined(ESP32)
#include <LittleFS.h>
#include <SD.h>
#include <WiFi.h>
#include "FS.h"
#include "SD_MMC.h"

#elif defined(ESP8266)
#include <LittleFS.h>
// #include <ESP8266WiFi.h>
#endif

#include "ESP-FTP-Server-Lib.h"
#include "FTPFilesystem.h"

#define FTP_USER "rexkramer"
#define FTP_PASSWORD "dinr41"

#ifndef UNIT_TEST
FTPServer ftp;

void ftp_init()
{
#if defined(ESP32)
  //&& BUILD_SYS == SYS_ESP32_TFT && HAS_SD == 1
  //  LittleFS.begin(true);
  /*
   * GPIO 3V3 18  23  19  5 GND 3V3
.
   */
/*  SPI.begin(18, 19, 23);
  if(!SD.begin(5))
  {
    RexPrintfln((char *) "SD Card Mount Failed");
  }*/
#elif defined(ESP8266)
  LittleFS.begin();
#endif

  ftp.addUser(FTP_USER, FTP_PASSWORD);
#if defined(ESP32) // && HAS_SD == 1
#if BUILD_SYS == SYS_P4_DEV  || BUILD_SYS == SYS_ESP32p4MipiLCD
  ftp.addFilesystem("SD", &SD_MMC);
#else
  ftp.addFilesystem("SD", &SD);
#endif
#endif
  ftp.addFilesystem("LittleFS", &LittleFS);

  ftp.begin();

  RexPrintfln((char *) "\n\n       -          FTP started\n\n");
}

void ftp_loop()
{
  ftp.handle();
}
#endif

#endif
