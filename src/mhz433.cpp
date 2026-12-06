//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"

#if USE_MHZ433 == 1

// #include <Arduino.h>

#include <RCSwitch.h>

// Codes for controling some king of remote switches
//
/*
  char* socketcodes_on[]  = {"001001011110110010101100", "001001111000001100000101", "001000101100111010001110", "001010000000000001000111"};
  char* socketcodes_off[] = {"001011010101110100101100", "001010000000000001000101", "001010010001100101101110", "001000110111101100110111"};
*/
// Vivanco Funksteckdosen, NO DIPS
int predef_socketcodes_vivanco_on[] = {2485420, 2589445, 2281102, 2621511};
int predef_socketcodes_vivanco_off[] = {2972972, 2621509, 2693486, 2325303};

// Unitec Funksteckdosen, NO DIPS
int predef_socketcodes_unitec_on[] = {2940332, 2398693, 3128366, 2113351};
int predef_socketcodes_unitec_off[] = {2624444, 2206421, 2761838, 2518535};

// DAYCOM Funkdimmer unterputz FSW131D -> Pollin , NO DIPS
int predef_socketcodes_daycom_dim_on[] = {6754559, 6754555, 6754557, 6754558};
int predef_socketcodes_daycom_dim_off[] = {6754551, 6754547, 6754549, 6754550};

// DAYCOM Funkdimmer Aufputz FSU131D -> Pollin , NO DIPS
int predef_socketcodes_daycom2_dim_on[] = {6754559, 6754555, 6754557, 6754558};
int predef_socketcodes_daycom2_dim_off[] = {6754551, 6754547, 6754549, 6754550};

// Pin conflict with button on WITTY Cloud PIN 4

rc_switches rex_switches[12]; /// Set to 12 on default
RCSwitch mySwitch = RCSwitch();
// extern RCSwitch mySwitch;

void switch_setup()
{

  mySwitch.enableTransmit(ASK_TX_PIN); // Pin 4 or 10

  for (int i = 0; i < 4; i++)
  {
    rex_switches[i].code_length = 24;
    rex_switches[i].onoff = 0;
    rex_switches[i].protocol_typ = 5;
    rex_switches[i].pulse_length = 510;
    rex_switches[i].socketcode_on = predef_socketcodes_vivanco_on[i];
    rex_switches[i].socketcode_off = predef_socketcodes_vivanco_off[i];
  }
  for (int i = 4; i < 8; i++)
  {
    rex_switches[i].code_length = 24;
    rex_switches[i].protocol_typ = 5;
    rex_switches[i].onoff = 0;
    rex_switches[i].pulse_length = 510;
    rex_switches[i].socketcode_on = predef_socketcodes_unitec_on[i - 4];
    rex_switches[i].socketcode_off = predef_socketcodes_unitec_off[i - 4];
  }
  for (int i = 8; i < 12; i++)
  {
    rex_switches[i].code_length = 24;
    rex_switches[i].protocol_typ = 5;
    rex_switches[i].onoff = 0;
    rex_switches[i].pulse_length = 510;
    rex_switches[i].socketcode_on = predef_socketcodes_daycom_dim_on[i - 8];
    rex_switches[i].socketcode_off = predef_socketcodes_daycom_dim_off[i - 8];
  }
}

int rex_switchON(int number)
{
  mySwitch.setProtocol(rex_switches[number].protocol_typ, rex_switches[number].pulse_length);
  mySwitch.send(rex_switches[number].socketcode_on, rex_switches[number].code_length);
  rex_switches[number].onoff = 1;
  if (logmodus)
    RexPrintf((char *) "Switch ON%d", number);
  return 0;
}

int rex_switchOFF(int number)
{
  mySwitch.setProtocol(rex_switches[number].protocol_typ, rex_switches[number].pulse_length);
  mySwitch.send(rex_switches[number].socketcode_off, rex_switches[number].code_length);
  rex_switches[number].onoff = 0;
  if (logmodus)
    RexPrintf((char *) "Switch OFF%d", number);
  return 0;
}
#endif
