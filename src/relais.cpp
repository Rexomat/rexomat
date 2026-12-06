//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>
#include "rex.h"
#include <Arduino.h>
#include <SimpleTimer.h>
/*
byte rel1ON[] = {0xA0, 0x01, 0x01, 0xA2};
byte rel1OFF[] = {0xA0, 0x01, 0x00, 0xA1};
byte rel2ON[] = {0xA0, 0x02, 0x01, 0xA3};
byte rel2OFF[] = {0xA0, 0x02, 0x00, 0xA2};
int rel_timer=0;
*/
extern SimpleTimer rs485timer;

// int pinmode[8];
void sw_relais1_onoff(int ostate) // Active LOW
{
  if (logmodus)
    RexPrintf((char *) "Switch 1 ;%d\n", ostate);
  if (ostate >= 1)
  {
    if (bitRead64(station_config, CONFIG_HAS_ROLLO))
    {
      if (relais2_onoff)
      {
        sw_relais2_onoff(0);
        delay(500);
      }
    }
#if BUILD_SYS == SYS_LCTECHx2
    Serial.write(rel1ON, sizeof(rel1ON));
    Serial.flush();
#else
    digitalWrite(relais1_port, ACTIVE_STATE);
#endif
    relais1_onoff = 1;
    if (bitRead64(station_config, CONFIG_HAS_ROLLO))
    {
      secure_millis = millis();
    }
    else
      secure_millis = 0;
  }
  else
  {
#if BUILD_SYS == SYS_LCTECHx2
    Serial.write(rel1OFF, sizeof(rel1OFF));
    Serial.flush();
#else
    digitalWrite(relais1_port, INACTIVE_STATE);
#endif
    relais1_onoff = 0;
    //   if (bitRead64(station_config, CONFIG_HAS_ROLLO)) { secure_millis = millis();}
    secure_millis = 0;
  }
  mqtt_send(CONFIG_HAS_RELAIS1_1);
}

long kellertuertimer = 0;

void sw_relais2_onoff(int ostate)
{
  if (logmodus)
    RexPrintf((char *) "Switch 2 ;%d\n", ostate);
  if (ostate == 1)
  {
    if (bitRead64(station_config, CONFIG_HAS_ROLLO))
    {
      if (relais1_onoff)
        sw_relais1_onoff(0);
      delay(500);
    }

#if BUILD_SYS == SYS_LCTECHx2
    Serial.write(rel2ON, sizeof(rel2ON));
    Serial.flush();
#else
    digitalWrite(relais2_port, ACTIVE_STATE);
#endif
    relais2_onoff = 1;
    if (bitRead64(station_config, CONFIG_HAS_ROLLO))
    {
      secure_millis = millis();
    }
    else
      secure_millis = 0;
#if BUILD_SYS == SYS_KELLERTUER
    kellertuertimer = millis() + 1000;
#endif
  }
  else
  {
#if BUILD_SYS == SYS_LCTECHx2
    Serial.write(rel2OFF, sizeof(rel2OFF));
    Serial.flush();
#else
    digitalWrite(relais2_port, INACTIVE_STATE);
#endif
    relais2_onoff = 0;
    //     if (bitRead64(station_config, CONFIG_HAS_ROLLO)) { secure_millis = millis();}
    secure_millis = 0;
  }
  mqtt_send(CONFIG_HAS_RELAIS1_2);
}

void sw_relais3_onoff(int ostate) // Active LOW
{
  if (logmodus)
    RexPrintf((char *) "Switch 3 ;%d\n", ostate);

  if (ostate == 1)
  {
    if (bitRead64(station_config, CONFIG_HAS_ROLLO) && !bitRead64(station_config, CONFIG_HAS_STELLMOTOR))
    {
      sw_relais4_onoff(0);
      delay(500);
      secure_millis = millis();
    }
    else
      secure_millis = 0;
    digitalWrite(relais3_port, ACTIVE_STATE);
    relais3_onoff = 1;
    //    secure_millis = millis();
  }
  else
  {
    digitalWrite(relais3_port, INACTIVE_STATE);
    relais3_onoff = 0;
    secure_millis = 0;
  }
}

void sw_relais4_onoff(int ostate)
{
  if (logmodus)
    RexPrintf((char *) "Switch 4 ;%d\n", ostate);

  if (ostate == 1)
  {
    if (bitRead64(station_config, CONFIG_HAS_ROLLO) && !bitRead64(station_config, CONFIG_HAS_STELLMOTOR))
    {
      sw_relais3_onoff(0);
      delay(500);
    }
    digitalWrite(relais4_port, ACTIVE_STATE);
    relais4_onoff = 1;
    secure_millis = millis();
  }
  else
  {
    digitalWrite(relais4_port, INACTIVE_STATE);
    relais4_onoff = 0;
    secure_millis = 0;
  }
  mqtt_send(CONFIG_HAS_RELAIS2_2);
}

void secure_off()
{
  if (bitRead64(station_config, CONFIG_HAS_ROLLO))
  {
    if ((secure_millis + secure_timeout) < millis() && (secure_millis != 0))
    {
      if (logmodus)
        RexPrintf((char *) " SECUREOFF ");
      sw_relais1_onoff(0);
      sw_relais2_onoff(0);
      //   secure_millis=0xffffffffffff;
    }
  }
}

void switch_relaisx16(int iport, int ivalue)
{
#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
  if (iport <= 7)
  {
#if defined PCF_SDA
    pcf8574.digitalWrite(iport, ivalue);
#endif
    pinmode[iport] = ivalue;
  }
  else
  {
#if defined PCF_SDA
    pcf8574_2.digitalWrite(iport - 8, ivalue);
#endif
    pinmode[iport] = ivalue;
  }
  RexPrintf((char *) "\r Relais Switch  %d  ", iport);
  // sensor_has_changed = 1;
#endif
}

// int pinmap[] = {0, 1, 7, 6, 5, 4, 3, 2};
void switch_relaisx8(int iport, int ivalue)
{
  RexPrintf((char *) "\rSwitch Relais %d to %d\n", iport, ivalue);
  if (bitRead64(station_config, CONFIG_HAS_RELAISx16))
    switch_relaisx16(iport, ivalue);
  else if (bitRead64(station_config, CONFIG_HAS_I2C_RELAISx8))
    switch_i2c_relaisx8(iport, ivalue, 0); // send to Slave AVR
  else
  {
    RexPrintf((char *) "---- PCF Switch--- ");
#if defined PCF_SDA

    //    switch (pinmap[iport])  // Special Handling SOLAR
    switch (pinmap[iport]) // Special Handling SOLAR
    {
#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
    case 0:
    {
      pcf8574.digitalWrite(P0, ivalue);
      pinmode[iport] = ivalue;
    }
    break;
    case 1:
    {
      pcf8574.digitalWrite(P1, ivalue);
      pinmode[iport] = ivalue;
    }
    break;
    case 2:
    {
      pcf8574.digitalWrite(P2, ivalue);
      pinmode[iport] = ivalue;
    }
    break;
    case 3:
    {
      pcf8574.digitalWrite(P3, ivalue);
      pinmode[iport] = ivalue;
    }
    break;
    case 4:
    {
      pcf8574.digitalWrite(P4, ivalue);
      pinmode[iport] = ivalue;
    }
    break;
    case 7:
    {
      pcf8574.digitalWrite(P7, ivalue);
      pinmode[iport] = ivalue;
    }
    break;
#if (BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLAR2) && not defined USE_REGULAR_RELAIS
    case 5:
      pinmode[iport] = ivalue;

      if (initmode == 0)
      {
        pcf8574.digitalWrite(P5, ivalue);
        break;
      }
      iport++;
    /// NO BREAK !!!!!!!!!!!!!!!! , must continue if initmode != 0
    case 6:
      pinmode[iport] = ivalue;

      if (initmode == 0)
      {
        pcf8574.digitalWrite(P6, ivalue);
        break;
      }
      else
      {
        if (ivalue == ACTIVE_STATE)
        {
          pcf8574.digitalWrite(P5, ivalue); // Inverter ON
          delay(5000);
          pcf8574.digitalWrite(P6, ivalue); // Schütz an
        }
        else
        {
          pcf8574.digitalWrite(P6, ivalue); // Schütz aus
          delay(2000);
          pcf8574.digitalWrite(P5, ivalue); // Inverter OFF
        }
      }
      repaint_buttons = 1;
      DrawSetBtnState(6, ivalue);
      // DrawDesktopBtn(iport);
      // if(bitRead64(station_config, CONFIG_HAS_SCREEN)) DesktopTouchBtn();
      break;
#else
    case 5:
    {
      pcf8574.digitalWrite(P5, ivalue);
      pinmode[iport] = ivalue;
    }
    break;
    case 6:
    {
      pcf8574.digitalWrite(P6, ivalue);
      pinmode[iport] = ivalue;
    }
    break;
#
#endif
#endif
    default:
      break;
    }
#endif
    sensor_has_changed = CONFIG_HAS_RELAISx8;
  }
#if BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLAR2 // Old devices
  if (bitRead64(station_config, CONFIG_HAS_SCREEN) && bitRead64(station_config, CONFIG_HAS_TOUCH))
  {
    //   if (ivalue == 1 ) tbuttons[iport].istate = 0; else tbuttons[iport].istate = 1;
    DrawDesktopBtn(iport);
  }
#endif
}

/*
void switch6delay()
{
   // Wait for Inverter full working
      I2C_write_client("610");        // 220V Schütz an

}
*/
void switch_i2c_relaisx8(byte iport, byte imode, int modus)
{
  char buff[4];
  int amode, len = 3;

  if (imode == 1)
    amode = 0;
  else
    amode = 1;
  if (iport != 6 && iport != 5)
  {
    sprintf(buff, "%c%c%c", iport + 49, amode + 48, I2C_CLIENT_SET_RELAIS);
    pinmode[iport] = amode;
    // disp_voltage_i2c(24.5,28.9);
    if (!modus)
      I2C_write_client(buff);
  }
  // Inverter, sichere Umschaltung
  else // if (iport == 5 || iport == 6)    // Inverter Schaltung
  {
    if (amode == 1)
    {
      sprintf(buff, "%c%c%c", 54, amode + 48, I2C_CLIENT_SET_RELAIS); // Relais 5 ON
      pinmode[5] = amode;
      if (!modus)
        I2C_write_client(buff);

      delay(5000);                                                    // Wait for Inverter full working
      sprintf(buff, "%c%c%c", 55, amode + 48, I2C_CLIENT_SET_RELAIS); // Relais 6 ON
      pinmode[6] = amode;
      if (!modus)
        I2C_write_client(buff); // 220V Schütz an
    }
    else
    {

      sprintf(buff, "%c%c%c", 55, amode + 48, I2C_CLIENT_SET_RELAIS); // Relais 6 OFF
      pinmode[6] = amode;
      if (!modus)
        I2C_write_client(buff); // 220V Schütz aus
      delay(2000);
      sprintf(buff, "%c%c%c", 54, amode + 48, I2C_CLIENT_SET_RELAIS); // Relais 5 OFF
      pinmode[5] = amode;
      if (!modus)
        I2C_write_client(buff);
    }
  }
}

void switch_i2c_setall(byte imode)
{
  char buff[4];
  int iport;
  for (iport = 0; iport < relais_cnt; iport++)
  {
    if (imode == 1)
      imode = 0;
    else
      imode = 1;
    sprintf(buff, "%c%c%c", iport + 49, imode + 48, I2C_CLIENT_SET_RELAIS);
    pinmode[iport] = imode;

    I2C_write_client(buff);
    if (iport == 5) // Inverter Schaltung
    {
      iport = 6;
      /*    if (imode == 1) delay(5000); else delay(2000);
          sprintf(buff, "%c%c", iport + 49, imode + 48);
          pinmode[iport] = imode;
          I2C_write_client(buff);        // 220V Schütz an */
    }
    if (iport == 6) // Inverter Schaltung
    {
      if (imode == 1)
        delay(5000);
      else
        delay(2000);
      sprintf(buff, "%c%c%c", iport + 49, imode + 48, I2C_CLIENT_SET_RELAIS);
      pinmode[iport] = imode;
      I2C_write_client(buff); // 220V Schütz an
    }
  }
}
