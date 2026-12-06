//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"
/* Absolete , use hardwareinfo page
String sys_info()
{
#if BUILD_SYS != SYS_TTGO_TDISPLAY   // Mem sparen

String infostr;
 char dumsel[80];
  infostr = "<p><h0>Info to ";
  infostr += machine + " running V" + VERSION + "\n Defined Devices found :\n";

  if (bitRead64(station_config, CONFIG_HAS_1WIRE)) {sprintf(dumsel,"** 1Wire : %d **\n", CONFIG_1WIRE_DEFAULT_PORT ); infostr +=dumsel; }
  if (bitRead64(station_config, CONFIG_HAS_MOTOR)) {sprintf(dumsel,"** Motor : %d / %d / A0 **\n",CONFIG_MOTOR_DEFAULT_PORT1,CONFIG_MOTOR_DEFAULT_PORT2 ); infostr +=dumsel; }
  if (bitRead64(station_config, CONFIG_HAS_SCREEN)) infostr += "** SPI TFT 320x240 **\n";
  if (bitRead64(station_config, CONFIG_HAS_433_RX)) {sprintf(dumsel,"** IR433 RX : %d **\n",CONFIG_433_RX_DEFAULT_PORT); infostr +=dumsel; }
  if (bitRead64(station_config, CONFIG_HAS_433_TX)) {sprintf(dumsel,"** IR433 TX : %d **\n",CONFIG_433_TX_DEFAULT_PORT); infostr +=dumsel; };
  if (bitRead64(station_config, CONFIG_HAS_SWITCH)) infostr += "** Schalter **\n";
  if (bitRead64(station_config, CONFIG_HAS_PIR)) infostr += "** Bewegungsmelder **\n";
  if (bitRead64(station_config, CONFIG_HAS_RGBLED)) infostr += "** RGB LED **\n";
  if (bitRead64(station_config, CONFIG_HAS_SERVO)) infostr += "** Servo Motor **\n";
  if (bitRead64(station_config, CONFIG_HAS_BEEPER)) infostr += "** Piezo Beeper **\n";
  if (bitRead64(station_config, CONFIG_HAS_PIRx3)) infostr += "** 3fach Bewegungsmelder **\n";
  if (bitRead64(station_config, CONFIG_HAS_RELAIS1_1)) {sprintf(dumsel,"** Relais1 : %d **\n",CONFIG_RELAIS1_1_DEFAULT_PORT); infostr +=dumsel; }
  if (bitRead64(station_config, CONFIG_HAS_RELAIS1_2)) infostr += "** Relais 2 **\n";
  if (bitRead64(station_config, CONFIG_HAS_SERIAL_CLIENT)) infostr += "** Serial Client **\n";
  if (bitRead64(station_config, CONFIG_HAS_SCREEN  )) infostr += "** I2C OLED Display 0,91 Zoll **\n";
  if (bitRead64(station_config, CONFIG_HAS_IRF520  )) infostr += "** IRF520 Mosfet / Dimmer **\n";
  if (bitRead64(station_config, CONFIG_HAS_GASSENSOR  )) infostr += "** Gassensor **\n";
  if (bitRead64(station_config, CONFIG_HAS_I2C_CLIENT  )) infostr += "** Atmega328 Client **\n";
  if (bitRead64(station_config, CONFIG_HAS_STEPPER  )) infostr += "** Stepper Motor **\n";
  if (bitRead64(station_config, CONFIG_HAS_SCREEN_144)) infostr += "** SPI TFT 1,44 Zoll **\n";
  if (bitRead64(station_config, CONFIG_HAS_SCREEN_180)) infostr += "** SPI TFT 1,8 Zoll **\n";
  if (bitRead64(station_config, CONFIG_HAS_IKS01A1)) infostr += "** IKS01A1 **\n";
  if (bitRead64(station_config, CONFIG_HAS_MOTORSHIELD)) infostr += "** MotorShield/Base **\n";

  infostr += "<br>";
  if(logmodus) RexPrintf(infostr);
  return infostr;
#endif
}
*/
