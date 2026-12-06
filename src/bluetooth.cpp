//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"
// V1.094 only basic support , only connect/send/receive possible, no further function

#if HAS_BLUETOOTH_SERIAL == 1
#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

BluetoothSerial SerialBT;
int ble_is_on = 0;

void blue_serial_setup()
{
  if (!ble_is_on)
  {
    SerialBT.begin(&machine[0]); // Bluetooth device name
    RexPrintfln((char *) "The device started, now you can pair it with bluetooth!");
    ble_is_on = 1;
  }
}

void blue_stop()
{
  SerialBT.end(); // Bluetooth device name
  RexPrintfln((char *) "The device stopped");
  ble_is_on = 0;
}

void blue_loop()
{
  if (Serial.available())
  {
    SerialBT.write(Serial.read());
  }
  if (SerialBT.available())
  {
    Serial.write(SerialBT.read());
  }
}
#endif
