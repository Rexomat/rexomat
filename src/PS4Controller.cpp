#include "rex.h"
#if jklsdjdj == 1
#include "esp_bt_defs.h"
#define CONFIG_CLASSIC_BT_ENABLED 1
#define CONFIG_BT_SPP_ENABLED 1
#include <PS4Controller.h>
#include "esp_err.h"
#include "esp_blufi_api.h"
#include "esp_log.h"
#include "esp_blufi.h"
#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_bt_device.h"
#include "esp_gap_bt_api.h"
#include "esp_err.h"

unsigned long lastTimeStamp = 0;
#define EVENTS 1
#define BUTTONS 1
#define JOYSTICKS 1
#define SENSORS 1

void removePairedDevices()
{
  uint8_t pairedDeviceBtAddr[20][6];
  int count = esp_bt_gap_get_bond_device_num();
  esp_bt_gap_get_bond_device_list(&count, pairedDeviceBtAddr);
  for (int i = 0; i < count; i++)
  {
    esp_bt_gap_remove_bond_device(pairedDeviceBtAddr[i]);
  }
}

void printDeviceAddress()
{
  const uint8_t *point = esp_bt_dev_get_address();
  for (int i = 0; i < 6; i++)
  {
    char str[3];
    sprintf(str, "%02x", (int)point[i]);
    RexPrintf(str);
    if (i < 5)
    {
      RexPrintf((char *) ":");
    }
  }
}

void onConnect()
{
  RexPrintfln((char *) "PS4 Controller Connected!");
}

void notify()
{
#if EVENTS
  boolean sqd = PS4.event.button_down.square,
          squ = PS4.event.button_up.square,
          trd = PS4.event.button_down.triangle,
          tru = PS4.event.button_up.triangle;
  if (sqd)
    RexPrintfln((char *) "SQUARE down");
  else if (squ)
    RexPrintfln((char *) "SQUARE up");
  else if (trd)
    RexPrintfln((char *) "TRIANGLE down");
  else if (tru)
    RexPrintfln((char *) "TRIANGLE up");
#endif

#if BUTTONS
  boolean sq = PS4.Square(),
          tr = PS4.Triangle();
  if (sq)
    RexPrintf((char *) " SQUARE pressed");
  if (tr)
    RexPrintf((char *) " TRIANGLE pressed");
  if (sq | tr)
    RexPrintfln((char *) "");
#endif

  // Only needed to print the message properly on serial monitor. Else we dont need it.
  if (millis() - lastTimeStamp > 50)
  {
#if JOYSTICKS
    RexPrintf((char *) "lx:%4d,ly:%4d,rx:%4d,ry:%4d\n",
              PS4.LStickX(),
              PS4.LStickY(),
              PS4.RStickX(),
              PS4.RStickY());
#endif
#if SENSORS
    RexPrintf((char *) "gx:%5d,gy:%5d,gz:%5d,ax:%5d,ay:%5d,az:%5d\n",
              PS4.GyrX(),
              PS4.GyrY(),
              PS4.GyrZ(),
              PS4.AccX(),
              PS4.AccY(),
              PS4.AccZ());
#endif
    lastTimeStamp = millis();
  }
}

void onDisConnect()
{
  RexPrintfln((char *) "Disconnected!");
}

void ble_setup()
{
  Serial.begin(115200);
  PS4.attach(notify);
  PS4.attachOnConnect(onConnect);
  PS4.attachOnDisconnect(onDisConnect);
  PS4.begin();
  removePairedDevices(); // This helps to solve connection issues
  RexPrintf((char *) "This device MAC is: ");
  printDeviceAddress();
  RexPrintfln((char *) "");
}

/*
 * Test receiving Output Report
 * Here is a C# testing program for sending OutputReport from the host to the device
 * https://github.com/Sab1e-GitHub/HIDOutputDemo_CSharp
 */
#endif
void ble_setup() {};
void ble_loop() {};
