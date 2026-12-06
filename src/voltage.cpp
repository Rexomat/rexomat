//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>
#include "rex.h"

int volt_value, volt2_value, volt3_value, is_running_at24 = 1;
int waitmillis = 10000;
float voltage24_on = 27.0, voltage24_off = 25.0;
float voltage1, voltage2;

byte power_is_ok;

int switch_over_batterie(float act_volt)
{
  static double u_millis = 0;
  static int isnew = 0;
  if (act_volt >= voltage24_on && is_running_at24 && u_millis != 0)
    return 1;
  if (act_volt < voltage24_off && !is_running_at24 && u_millis != 0)
    return 1;

  // if (u_millis == 0) u_millis = millis();
  if (u_millis + waitmillis + 1000 < millis())
    u_millis = millis(); // Reset old millis

  if (act_volt >= voltage24_on && !is_running_at24)
  {
    if (!isnew)
    {
      isnew = 1;
      u_millis = millis();
    }
    RexPrintf((char *) "\r24 Volt Modus SwitchOver possible");
    //    digitalWrite(CONFIG_BATLED1_PORT,1);digitalWrite(CONFIG_BATLED2_PORT,0); delay(150); // Blink
    tone(beeper_port, 2000, 2000);
  }
  if (act_volt < voltage24_off && is_running_at24)
  {
    if (!isnew)
    {
      isnew = 1;
      u_millis = millis();
    }
    RexPrintf((char *) "\r12 Volt Modus SwitchOver possible");
    //    digitalWrite(CONFIG_BATLED1_PORT,0);digitalWrite(CONFIG_BATLED2_PORT,1); delay(50); // Blink
    tone(beeper_port, 2000, 2000);
  }

  if (is_running_at24 && (act_volt < voltage24_off) && ((u_millis + waitmillis) < millis()))
  {
    is_running_at24 = 0;
    isnew = 0;
    RexPrintf((char *) "\r12 Volt Modus SwitchOver DONE");
  }
  else if ((act_volt >= voltage24_on) && ((u_millis + waitmillis) < millis()))
  {
    is_running_at24 = 1;
    isnew = 0;
    RexPrintf((char *) "\r24 Volt Modus SwitchOver DONE");
  }
  // if(is_running_at24){ digitalWrite(CONFIG_BATLED1_PORT,1);digitalWrite(CONFIG_BATLED2_PORT,0);}
  // else{ digitalWrite(CONFIG_BATLED1_PORT,0);digitalWrite(CONFIG_BATLED2_PORT,1);}
  return is_running_at24;
}

float voltage_calc_alt(int adc_value)
{
  float voltage_mul;

  if (adc_value <= 100) // Lower 10V
  {
    voltage_mul = 3 / 100.0;
  }
  else if (adc_value <= 200) // Lower 10V
  {
    voltage_mul = 4 / 200.0;
  }
  else if (adc_value <= CONFIG_VU_5V) // Lower 5V
  {
    voltage_mul = 5 / 275.0;
  }
  else if (adc_value <= 625) // Lower 15V
  {
    voltage_mul = 10 / 625.0;
  }
  else if (adc_value <= 975) // Lower 20V
  {
    voltage_mul = 15 / 975.0;
  }
  else if (adc_value <= 1325) // Lower 25V
  {
    voltage_mul = 20 / 1325.0;
  }
  else if (adc_value <= 1675) // Lower 30V
  {
    voltage_mul = 25 / 1675.0;
  }
  else // Above  20V
  {
    voltage_mul = 30 / 2025.0;
  }
  if (adc_value)
    return ((adc_value * voltage_mul) + 0.5);
  else
    return 0;
}

float voltage_calc(int adc_value)
{
  int offset = 9; // Grundrauschen
  if (adc_value < (offset + 10))
    return 0;
  return float((adc_value - offset) * 0.033);
}
