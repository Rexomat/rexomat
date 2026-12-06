/* See documentation at https://nRF24.github.io/RF24
 * See License information at root directory of this library
 * Author: Brendan Doherty (2bndy5)
 */

/**
 * A simple example of sending data from 1 nRF24L01 transceiver to another.
 *
 * This example was written to be used on 2 devices acting as "nodes".
 * Use the Serial Monitor to change each node's behavior.
 */
#include "rex.h"
#if defined HAS_NRF24
#include <SPI.h>
#include "printf.h"
#include "RF24.h"
/*rf24 pin ESP32 DEV pin
1 ground
2 3.3V Note (10uF cap across ground and 3.3V)
3 (CE) 22
4 (CSN) 21
5 (SCK) 18
6 (MOSI) 23
7 (MISO) 19

rf24 pin ESP-S3 pin
1 ground
2 3.3V Note (10uF cap across ground and 3.3V)
3 (CE) 9
4 (CSN) 10
5 (SCK) 12
6 (MOSI) 11
7 (MISO) 13

*/

// instantiate an object for the nRF24L01 transceiver
RF24 radio(NRF_CE_PIN, NRF_CS_PIN);

// Let these addresses be used for the pair

uint8_t nrf_address[] = "REX001";
// It is very helpful to think of an address as a path instead of as
// an identifying device destination

// to use different addresses on a pair of radios, we need a variable to
// uniquely identify which address this radio will use to transmit
bool radioNumber = 0; // 0 uses address[0] to transmit, 1 uses address[1] to transmit

// Used to control whether this node is sending or receiving
bool role = false; // true = TX role, false = RX role

// For this example, we'll be using a payload containing
// a single float number that will be incremented
// on every successful transmission
// float payload = 0.0;

char payload[32];
rem_stat nrf_stats;

void rfsetup()
{

  // initialize the transceiver on the SPI bus
  if (!radio.begin())
  {
    RexPrintfln(F("radio hardware is not responding!!"));
    return;
  }

  // To set the radioNumber via the Serial monitor on startup
  /*
  RexPrintfln(F("Which radio is this? Enter '0' or '1'. Defaults to '0'"));
  while (!Serial.available()) {
    // wait for user input
  }
  char input = Serial.parseInt();
  */
  radioNumber = 1;
  sprintf((char *)nrf_address, "REX%.3d", nrf_addr);
  RexPrintf(F("nrf_addr = "));
  RexPrintfln((int)nrf_addr);

  // role variable is hardcoded to RX behavior, inform the user of this
  RexPrintfln(F("*** PRESS 'T' to begin transmitting to the other node"));
  radio.setPALevel(RF24_PA_HIGH); // RF24_PA_MAX is default.
  radio.enableDynamicPayloads();
  // set the TX address of the RX node into the TX pipe
  radio.openWritingPipe(nrf_address);            // always uses pipe 0
  radio.openReadingPipe(1, (uint8_t *)"REX000"); // using pipe 1

  // additional setup specific to the node's role
  if (role)
  {
    radio.stopListening(); // put radio in TX mode
  }
  else
  {
    radio.startListening(); // put radio in RX mode
  }

  // For debugging info
  // printf_begin();             // needed only once for printing details
  // radio.printDetails();       // (smaller) function that prints raw register values
  radio.printPrettyDetails(); // (larger) function that prints human readable data

} // setup

#define NRF_MQTT 0
#define NRF_MQTT_EXT 1
#define NRF_MQTT 0
#define NRF_MQTT_EXT 1
#define NRF_STATION_NAME 2
#define NRF_STATION_CONFIG 3
#define NRF_COMMAND 4
#define NRF_COMMAND_EXT 5
#define NRF_REQUEST 6
#define NRF_REQUEST_EXT 7
#define NRF_WEBREQ 8
#define NRF_STATION_IP 9
#define NRF_STATION_RAUM 10
#define NRF_STATION_VERSION 11
#define NRF_STATION_CHIPID 12
#define NRF_VALUE 13

char *rf_datenstart;
uint64_t last_rf_cmd = 0xff;

int rf_send(char modus, char *daten, int len)
{
  int start;
  char payl[33];
  payl[0] = modus;

  switch (modus)
  {
  case NRF_MQTT:
  case NRF_REQUEST:
  case NRF_COMMAND:
    start = 1;
    break;

    /*      case NRF_MQTT_EXT:
          case NRF_REQUEST_EXT:
          case NRF_COMMAND_EXT: payload[1]=len; start=2; break;*/
  default:
    start = 1;
    break;
  }
  if (len <= (32 - start))
  {
    memcpy(&payl[start], daten, len);
    int lumpi = 0;
    while (lumpi < 10 && !radio.write(payl, len + 1))
    {
      delay(5);
      lumpi++;
    }
    // for(int zz=0;zz < len; zz++)  RexPrintf((char *) "%X",daten++);
    if (lumpi < 10)
      return true;
  }
  return false;
}

int rf_sendv(char modus, char *daten, int len)
{
  int start;
  char payl[33];
  payl[0] = modus;

  switch (modus)
  {
  case NRF_MQTT:
  case NRF_REQUEST:
  case NRF_COMMAND:
    start = 1;
    break;

    /*      case NRF_MQTT_EXT:
          case NRF_REQUEST_EXT:
          case NRF_COMMAND_EXT: payload[1]=len; start=2; break;*/
  default:
    start = 1;
    break;
  }
  if (len <= (32 - start))
  {
    memcpy(&payl[start], daten, len);
    int lumpi = 0;
    while (lumpi < 10 && !radio.write(payl, len + 1))
    {
      delay(5);
      lumpi++;
    }
    RexPrintf((char *) "\r%s\n", &payl[start]);
    for (int zz = 0; zz < len; zz++)
      RexPrintf((char *) "%x:", daten[zz]);
    RexPrintf((char *) "\r");
    if (lumpi < 10)
      return true;
  }
  return false;
}

void rf_send_station_info()
{
  rf_send(NRF_STATION_NAME, (char *)machine.c_str(), machine.length());
  delay(5);
  rf_send(NRF_STATION_CONFIG, (char *)&station_config, sizeof(station_config));
  delay(5);
  rf_send(NRF_STATION_CHIPID, (char *)ChipID, strlen(ChipID));
  delay(5);
  rf_send(NRF_STATION_IP, (char *)ChipID, strlen(ChipID)); // Use Chipid as IP for NRF
  delay(5);
  rf_send(NRF_STATION_VERSION, (char *)VERSION, sizeof(VERSION));
}

char *rf_receive()
{
  rem_stat *nrf_dev;
  uint8_t bytes = radio.getDynamicPayloadSize();
  radio.read(payload, bytes);
  // RexPrintf((char *) "\rMessage %s",&payload[1]);
  rf_datenstart = (char *)&payload[1];
  if (payload[0] > 15)
    return 0;
  payload[bytes] = 0;
  switch (payload[0])
  {
  case NRF_MQTT:
    rf_handlemqtt(rf_datenstart);
    RexPrintf((char *) "\rMQTT Paket :%s", rf_datenstart);
    break;
  case NRF_STATION_NAME:
    if (!find_rem_statm(rf_datenstart))
    {
      strcpy(nrf_stats.stname, rf_datenstart);
      new_rem_stat((char *)rf_datenstart, (char *)"NRF_NET");
    }
    break; // station Name & Config
  case NRF_STATION_CONFIG:
    nrf_dev = find_rem_statm(nrf_stats.stname);
    if (nrf_dev != NULL)
    {
      RexPrintf((char *) "in Config");
      memcpy((void *)&nrf_dev->rem_station_config, (void *)rf_datenstart, sizeof(uint64_t));
    }
    break;
  case NRF_STATION_IP:
    nrf_dev = find_rem_statm(nrf_stats.stname);
    if (nrf_dev != NULL)
    {
      RexPrintf((char *) "\rin IP %s", rf_datenstart);
      memcpy((void *)&nrf_dev->IP, (void *)rf_datenstart, bytes);
    }
    break;
  case NRF_STATION_CHIPID:
    nrf_dev = find_rem_statm(nrf_stats.stname);
    if (nrf_dev != NULL)
    {
      strcpy(nrf_dev->ChipId, rf_datenstart);
    }
    break;
  case NRF_STATION_VERSION:
    nrf_dev = find_rem_statm(nrf_stats.stname);
    if (nrf_dev != NULL)
    {
      strcpy(nrf_dev->Version, rf_datenstart);
    }
    break;
  case NRF_COMMAND:
    RexPrintf((char *) "\rCommand : %s ", rf_datenstart);
    break;
  case NRF_COMMAND_EXT:
    break;
  default:
    break;
  }
  bitSet(last_rf_cmd, payload[0]);
  return (rf_datenstart);
}

int zahli = 5;

void rfloop()
{
  static unsigned long rf_sleep = 0;
  char sendung[32];
  if (role)
  {
    if (rf_sleep < millis())
    {
      // This device is a TX node

      unsigned long start_timer = micros(); // start the timer

      sprintf(sendung, "%.2d:%.2d:%.2d - %.2d:%.2d:%.2d", days(), months(), years(), hours(), minutes(), seconds()); // Date / time to payload
      // RexPrintf((char *) "LOOP : Send %s\n",sendung);
      int report = rf_send(NRF_COMMAND, (char *)sendung, strlen(sendung));
      //     bool report = radio.write(&payload, strlen(payload));  // transmit & save the report
      unsigned long end_timer = micros(); // end the timer

      if (report)
      {
        RexPrintf(F("Periodic Transmission successful! ")); // payload was delivered
        RexPrintf(F("Time to transmit = "));
        RexPrintf("%d",end_timer - start_timer); // print the timer result
        RexPrintf(F(" us. Sent: "));
        RexPrintfln(sendung); // print payload sent
        // sprintf(payload,"%2d:%2d:%2d - %2d:%2d:%2d");         // increment float payload
      }
      else
      {
        RexPrintfln(F("Transmission failed or timed out")); // payload was not delivered
      }
      rf_sleep = millis() + 60000;
      // to make this example readable in the serial monitor
      //  delay(1000);  // slow transmissions down by 1 second
      zahli++;
      if (zahli > 5)
      {
        zahli = 0;
        rf_send_station_info();
      }
    }
  }
  else
  {
    // This device is a RX node

    uint8_t pipe;
    if (radio.available(&pipe))
    {
      rf_receive();
      /*         // is there a payload? get the pipe number that received it
      uint8_t bytes = radio.getDynamicPayloadSize();  // get the size of the payload
      //radio.getDynamicPayloadSize
      radio.read(&payload, bytes);             // fetch payload from FIFO
      RexPrintf(F("Received "));
      RexPrintf(bytes);  // print the size of the payload
      RexPrintf(F(" bytes on pipe "));
      RexPrintf(pipe);  // print the pipe number
      RexPrintf(F(": "));
      RexPrintfln(payload);  // print the payload's value
      */
    }
  } // role

  if (Serial.available())
  {
    // change the role via the serial monitor

    char c = toupper(Serial.read());
    if (c == 'T' && !role)
    {
      // Become the TX node

      role = true;
      RexPrintfln(F("*** CHANGING TO TRANSMIT ROLE -- PRESS 'R' TO SWITCH BACK"));
      radio.stopListening();
    }
    else if (c == 'R' && role)
    {
      // Become the RX node

      role = false;
      RexPrintfln(F("*** CHANGING TO RECEIVE ROLE -- PRESS 'T' TO SWITCH BACK"));
      radio.startListening();
    }
  }

} // loop
#endif