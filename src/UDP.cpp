//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
/****************************************************************************************************************************
  UDPSendReceive.ino

  Ethernet_Generic is a library for the W5x00 Ethernet shields trying to merge the good features of
  previous Ethernet libraries

  Built by Khoi Hoang https://github.com/khoih-prog/Ethernet_Generic
 *****************************************************************************************************************************/
/*
   The Arduino board communicates with the shield using the SPI bus. This is on digital pins 11, 12, and 13 on the Uno
   and pins 50, 51, and 52 on the Mega. On both boards, pin 10 is used as SS. On the Mega, the hardware SS pin, 53,
   is not used to select the Ethernet controller chip, but it must be kept as an output or the SPI interface won't work.
*/
#include "rex.h"
#include <arduino.h>
unsigned int localPort = 1883;  // 10002;  // local port to listen on
unsigned int REXUdpPort = 1884; // initial ,changed later
char packetBuffer[255];         // buffer to hold incoming packet
char ReplyBuffer[] = "ACK";     // a string to send back
#ifdef ARDUINO_ARCH_ESP8266
#include <ESP8266WiFi.h>
#include <WiFiUDP.h>
WiFiUDP Udp, REXUdp;
#elif defined ARDUINO_ARCH_ESP32
#include <WiFi.h>
#include <WiFiUDP.h>
WiFiUDP Udp, REXUdp;
#else
#include H_WEBSERVER
EthernetUDP Udp;
#endif

void udp_setup()
{

  // if you get a connection, report back via serial:
  Udp.begin(localPort);
  REXUdp.begin(REXUdpPort);
}

struct _udp_subdataset
{
  int data_len;
  //  char machine[32];
  //  char mac[16];
  int data_part;
  int action;
};

struct _udp_dataset
{
  char machine[32];
  char target[32];
  char mac[16];
  struct _udp_subdataset daten;
  int data_type;
  //  int data_part;
  //  byte *udata;
};

#if defined ARDUINO_ARCH_ESP32 || defined ARDUINO_ARCH_ESP8266
char target_IP[] = "192.168.2.133";
#else
char target_IP[] = "192.168.2.123";
#endif

_udp_dataset udp_data;

void myudp_write(int wert)
{
  Udp.beginPacket(target_IP, localPort);
  Udp.write(wert);
  Udp.endPacket();
  RexPrintf((char *) "Write ");
  RexPrintf(wert);
}

void myudp_write(char *buff)
{
  Udp.beginPacket(target_IP, localPort);
  Udp.write((uint8_t *)buff, strlen(buff));
  Udp.endPacket();
}

void myudp_write(byte *buff, byte len)
{
  Udp.beginPacket(target_IP, localPort);
  Udp.write(buff, len);
  Udp.endPacket();
}

void myudp_test()
{
  int xlen;
  strcpy(udp_data.machine, &machine[0]);
#if defined ARDUINO_ARCH_ESP32 || defined ARDUINO_ARCH_ESP8266
  strcpy(udp_data.mac, (char *)&escapedMac[0]);
#else
  // strcpy(udp_data.mac,(char *) &escapedMac[0]);
  strcpy(udp_data.mac, (char *)mac);
#endif
  strcpy(udp_data.target, myWiFiIP.toString().c_str());
  xlen = sizeof(struct _udp_dataset);
  myudp_write((byte *)&udp_data.machine[0], xlen);
}

void udp_loop()
{
  // if there's data available, read a packet
  int packetSize = Udp.parsePacket();
  if (!packetSize)
    return;
  if (packetSize == sizeof(struct _udp_dataset))
  {
    RexPrintf(F("Received packet of size "));
    Serial.print(packetSize);
    RexPrintf(F("From "));
    IPAddress remoteIp = Udp.remoteIP();
    Serial.print(remoteIp);
    RexPrintf(F(", port "));
    Serial.println(Udp.remotePort());

    // read the packet into packetBufffer
    int len = Udp.read((byte *)&udp_data.machine[0], sizeof(struct _udp_dataset));
    /*
    if (len > 0)
    {
      packetBuffer[len] = 0;
    }
  */
    RexPrintfln(F("Contents:"));
    RexPrintfln(udp_data.machine);
    RexPrintfln(udp_data.mac);
    RexPrintfln(udp_data.target);

    // send a reply, to the IP address and port that sent us the packet we received
    //  myudp_write("Angekommen");
    RexPrintfln((char *) "ENDE UDP");

    /*
    Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
    Udp.write(ReplyBuffer);
    Udp.endPacket();*/
  }
  else
  {
    Udp.read(packetBuffer, packetSize);
    packetBuffer[packetSize] = 0;
    String Tempel = packetBuffer;
    RexPrintf((char *) " UDP : %s", packetBuffer);
    if (Tempel.indexOf("reboot") >= 0)
    {
      RexPrintf((char *) "Reboot");

      restart();
    }
    else if (packetBuffer[0] == '@')
    {
      int eventid = atoi(&packetBuffer[1]);
      rex_http_response(eventid, "");
    }
  }

  packetSize = REXUdp.parsePacket();
  if (!packetSize)
    return;
  if (packetSize == sizeof(struct _udp_dataset))
  {
    RexPrintf(F("Received packet of size "));
    Serial.println(packetSize);
    RexPrintf(F("From "));
    IPAddress remoteIp = REXUdp.remoteIP();
    Serial.print(remoteIp);
    RexPrintf(F(", port "));
    RexPrintfln(REXUdp.remotePort());

    // read the packet into packetBufffer
    int len = REXUdp.read((byte *)&udp_data.machine[0], sizeof(struct _udp_dataset));
    /*
    if (len > 0)
    {
      packetBuffer[len] = 0;
    }
  */
    RexPrintfln(F("Contents:"));
    RexPrintfln(udp_data.machine);
    RexPrintfln(udp_data.mac);
    RexPrintfln(udp_data.target);

    // send a reply, to the IP address and port that sent us the packet we received
    //  myudp_write("Angekommen");
    RexPrintfln((char *) "ENDE UDP");

    /*
    Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
    Udp.write(ReplyBuffer);
    Udp.endPacket();*/
  }
  else
  {
    REXUdp.read(packetBuffer, packetSize);
    packetBuffer[packetSize] = 0;
    String Tempel = packetBuffer;
    RexPrintf((char *) " UDP : %s", packetBuffer);
    if (Tempel.indexOf("reboot") >= 0)
    {
      RexPrintf((char *) "Reboot");
      restart();
    }
  }
}
