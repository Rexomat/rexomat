/*
  WebSerial Demo
  ------
  This example code works for both ESP8266 & ESP32 Microcontrollers
  WebSerial is accessible at your ESP's <IPAddress>/webserial URL.

  Author: Ayush Sharma
  Checkout WebSerial Pro: https://webserial.pro
*/
#include "rex.h"
#if HAS_WEBSERIAL == 1
#include <Arduino.h>
#if defined(ESP8266)
#include <ESP8266WiFi.h>
#include <ESPAsyncTCP.h>
#elif defined(ESP32)
#include <WiFi.h>
#include <AsyncTCP.h>
#endif
#include <ESPAsyncWebServer.h>
#include <WebSerial.h>

AsyncWebServer webserial_server(81);
char webserial_address[36];

String bueffel;
byte buffcnt = 0;
int ws_x;
/* Message callback of WebSerial */
void recvMsg(uint8_t *data, size_t len)
{
  // WebRexPrintfln((char *) "Received Data...");
  buffcnt = len;
  bueffel = "";
  for (int i = 0; i < len; i++)
  {
    bueffel += char(data[i]);
  }
  WebRexPrintfln(bueffel);
  // RexPrintfln(bueffel);
  // WebRexPrintfln((char *) "Data Send\n");
}

void webserial_print(char data)
{
  WebRexPrintf(data);
}

void webserial_print(char *data)
{
  WebRexPrintfln(data);
}

void webserial_setup()
{
  WebSerial.begin(&webserial_server);
  /* Attach Message Callback */
  WebSerial.msgCallback(recvMsg);
  webserial_server.begin();
}
int rexi = 0;
void webserial_loop()
{

  /*   WebRexPrintf(F("IP address: "));
     WebRexPrintfln(WiFi.localIP());*/
  /* WebRexPrintf((char *) "Millis=%f\n", millis());
   */
}
#endif
