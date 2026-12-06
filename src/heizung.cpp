//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>

#include "rex.h"
int cur_temp_set;
int nhour = 23, nmin = 0, dhour = 7, dmin = 0;
byte heizungs_check = 1;

// New STELLMOTOR
void check_stellmotor()
{
  float tempi, tempo;
  if (!heizungs_check || (!onewires_found && !intern_temp))
  {
    if (bitRead64(station_config, CONFIG_HAS_ROLLO)) // Relais 1 &2 Rollo
    {
      if (relais3_onoff)
        sw_relais3_onoff(0); // Aus
    }
    else
    {
      if (relais1_onoff)
        sw_relais1_onoff(0); // Aus
    }
    return;
  }
  // if(fenster_change == 0) return;
  if (hours() < dhour || hours() >= nhour)
    tempi = stellmotor_night_temp_aus; // Night
  else if (hours() == dhour && minutes() > nmin)
    tempi = stellmotor_night_temp_aus; // Night
  else
    tempi = stellmotor_temp_aus; // DAY
  if (onewires_found)
    tempo = onewirepool[0].messwert;
  else
    tempo = intern_temp;
  if (tempo < tempi)
  {
    if (bitRead64(station_config, CONFIG_HAS_ROLLO)) // Relais 1 &2 Rollo
    {
      // if(!relais3_onoff)
      sw_relais3_onoff(1); // An
    }
    else
    {
      // if(!relais1_onoff)
      sw_relais1_onoff(1); // An
    }
  }
  else
  {
    if (bitRead64(station_config, CONFIG_HAS_ROLLO))
    {
      // if(relais3_onoff)
      sw_relais3_onoff(0); // Aus
    }
    else
    {
      // if(relais1_onoff)
      sw_relais1_onoff(0); // Aus
    }
  }
}

void stellmotor_night_time(char *scmd)
{
  char party[3];
  party[0] = scmd[0];
  party[1] = scmd[1];
  party[2] = 0;
  nhour = atoi(party);
  party[0] = scmd[3];
  party[1] = scmd[4];
  party[2] = 0;
  nmin = atoi(party);
}

void stellmotor_day_time(char *scmd)
{
  char party[3];
  party[0] = scmd[0];
  party[1] = scmd[1];
  party[2] = 0;
  dhour = atoi(party);
  party[0] = scmd[3];
  party[1] = scmd[4];
  party[2] = 0;
  dmin = atoi(party);
}

// New Set Rotate-Decoder directly
// Rotarydecoder is simulated with 2 ports
// Old thermy can be used as before
void pulse_up()
{
  int z = digitalRead(CONFIG_THERMY_ROTARY_1);
  if (z == 0)
    z = 1;
  else
    z = 0;
  digitalWrite(CONFIG_THERMY_ROTARY_1, z);
  delay(10);
  digitalWrite(CONFIG_THERMY_ROTARY_2, z);
  delay(10);
}

void pulse_down()
{
  int z = digitalRead(CONFIG_THERMY_ROTARY_1);
  if (z == 0)
    z = 1;
  else
    z = 0;
  digitalWrite(CONFIG_THERMY_ROTARY_2, z);
  delay(10);
  digitalWrite(CONFIG_THERMY_ROTARY_1, z);
  delay(10);
}

// Set Temp via rotary encoder of thermy, 0.5 degrees steps
// 8 is lowest setting
void set_temp(int temp)
{
  int x;
  for (x = 0; x < 60; x++)
    pulse_down(); // Set to 0 / 5
  int asteps = (temp * 2) - 15;
  delay(50);
  for (x = 0; x < asteps; x++)
    pulse_up();
}

// Old functions
void force_close_ventil()
{
  // if (has_new_ventil) return;
  ventil_set(1);
  delay(10);
  ventil_set(0);
  ventil_stand = 1;
  delay(10);
  ventil_set(0);
  ventil_stand = 1;
  ventil_set(0);
  ventil_stand = 1;
  ventil_set(0);
  ventil_stand = 1;
  ventil_set(0);
}

// Messung Ã¼ber shunt  an ADC0
// Shunt in Zuleitung zum Motor-Modul schalten

void ventil_set(int pos)
{
  long t_time, rech;
  int tmp_adc;
  /*  if (has_new_ventil)
    {
      smooth_pos(pos);
      return;
    }*/
  if (!bitRead64(station_config, CONFIG_HAS_VENTIL))
    return;
  if (ventil_stand == 255)
  {
    if (logmodus)
      RexPrintfln((char *) "Ventil auf 255"); // Not calibrated
    return;
  }
  if (pos > 10)
    pos = 10;
  if (pos < 0)
    pos = 0;
  sensor_has_changed = 1;
  if (logmodus)
  {
    RexPrintf((char *) "Setze auf POS:");
    if (logmodus)
      RexPrintfln(pos);
  }
  if (pos > ventil_stand)
  {
    t_time = millis() + (ventil_unit * (pos - ventil_stand));
    //    timer_init(ventil_unit * (pos - ventil_stand));
    analogWrite(close_valve, 0);
    analogWrite(open_valve, max_pow);
  }
  else
  {
    t_time = millis() + (ventil_unit * (ventil_stand - pos));
    //   timer_init(ventil_unit *  (ventil_stand-pos));
    analogWrite(close_valve, max_pow);
    analogWrite(open_valve, 0);
  }
  ventil_stand = pos;

  while (t_time > millis())
  {
    tmp_adc = avrg_sensor();
    if (tmp_adc < grenzwert)
    {
      if (logmodus)
      {
        RexPrintfln(tmp_adc);
        delay(1);
      }
      if (logmodus)
      {
        RexPrintfln((char *) "\n\nStrom Limit erreicht!!\n");
      }
      // ventil_stand=255; // Must be calibrated
      analogWrite(close_valve, 0);
      analogWrite(open_valve, 0);

      return;
    }
    delay(1);
  }

  //  analogWrite(close_valve,0);
  /*  t_time=millis()+500;
    // force valve is closed
    if(pos == 0 )
    {
      analogWrite(close_valve,max_pow);
      while(analogRead(A0) > (cur_ref - cur_diff) && t_time > millis()) delay(1);
    }
  */
  analogWrite(close_valve, 0);
  analogWrite(open_valve, 0);
}

int calibrate_radiator_valve()
{
  long max_laufzeit = 10000;
  long t_zu = 0, t_auf, t_diff, t_dead = millis() + max_laufzeit; // Default max 8 sek
  long cur_ref_add = 0;
  int xx;
  if (station_typ)
    return 0;
  /* if (has_new_ventil)
   {
     return (new_ventile_setup());
   }*/
  // find t_zu
  if (logmodus)
    RexPrintfln((char *) "Setze Ventil auf ZU");
  analogWrite(close_valve, max_pow);
  analogWrite(open_valve, 0);
  while (t_dead > millis())
  {
    //        t_auf=analogRead(A0);
    //        if(logmodus) RexPrintf(t_auf);if(logmodus) RexPrintf((char *) " * ");
    delay(1);
  }
  // Stop All
  analogWrite(close_valve, 0);
  //     if(t_dead < millis()) return 0;   // Fehler , zulange Laufzeit
  if (logmodus)
    RexPrintfln((char *) "Ventil closed");
  delay(1000);
  if (logmodus)
    RexPrintfln((char *) "Setze auf mittlere POS");
  t_dead = millis() + 4000;
  //  analogWrite(close_valve,0);
  analogWrite(open_valve, max_pow);
  while (t_dead > millis())
  {
    //        t_auf=analogRead(A0);
    //        if(logmodus) RexPrintf(t_auf);if(logmodus) RexPrintf((char *) " * ");
    delay(1);
  }
  analogWrite(open_valve, 0);
  if (logmodus)
    RexPrintfln((char *) "POS erreicht");
  delay(2000);
  if (logmodus)
    RexPrintfln((char *) "Setze Ventil etwas zurÃ¼ck , messe Strom");
  analogWrite(close_valve, max_pow);
  analogWrite(open_valve, 0);
  delay(1); // Skip Einschaltstrom
  //      t_zu=millis();
  //      t_dead=millis() + 1000;
  xx = 0;
  cur_ref_add = 0;
  t_dead = millis() + 2500;
  while (t_dead > millis())
  {
    t_auf = avrg_sensor();
    if (logmodus)
    {
      RexPrintf((int)t_auf);
      if (logmodus)
        RexPrintf((char *) " * ");
    }
    cur_ref_add += t_auf;
    xx++;
    delay(10);
  }
  //***************** SET REF Values
  cur_ref = cur_ref_add / xx;
  if (cur_diff == 0)
    cur_diff = 10;
  //   t_diff=(millis() - t_zu);

  analogWrite(close_valve, 0);
  analogWrite(open_valve, 0);
  grenzwert = cur_ref - cur_diff;
  if (logmodus)
    RexPrintf((char *) "REF ist :");
  if (logmodus)
    Serial.println(cur_ref);
  if (logmodus)
    RexPrintf((char *) "  Grenzwert ist :");
  if (logmodus)
    Serial.println(grenzwert);
  delay(5000);
  calibrate_radiator_valve_phase2();
  delay(5000);
  sensor_has_changed = 1;
  return 1;
}

int avrg_sensor()
{
  int cnt = 0, x;
  for (x = 0; x < 10; x++)
  {
    cnt += analogRead(A0);
  }
  return cnt / 10;
}

int calibrate_radiator_valve_phase2()
{
  long t_zu = 0, t_auf, t_diff, t_dead = millis() + 8000; // Default max 8 sek
  long grenzwert;

  max_pow = 1024; // Set Motor Power of 1024
  //
  grenzwert = cur_ref - cur_diff;
  //    while(t_zu == 0 )
  {
    analogWrite(close_valve, max_pow);
    analogWrite(open_valve, 0);
    if (logmodus)
      RexPrintfln((char *) "Start ZU Test");
    t_diff = millis();
    t_auf = cur_ref;
    while (t_auf > grenzwert && t_dead > millis())
    {
      t_auf = avrg_sensor();
      if (logmodus)
      {
        Serial.println(t_auf);
        if (logmodus)
          RexPrintf((char *) " * ");
      }
      delay(1);
    }
    // Stop All
    analogWrite(close_valve, 0);
    if (t_dead < millis())
      return 0; // Fehler , zulange Laufzeit
    analogWrite(open_valve, 0);
    if (logmodus)
      RexPrintfln((char *) "Ventil closed");
    delay(1000);
    if (logmodus)
      RexPrintfln((char *) "Start OFFEN Test");
    analogWrite(close_valve, 0);
    analogWrite(open_valve, max_pow);
    t_zu = millis();
    t_auf = cur_ref;
    t_dead = millis() + 8000;
    while (t_auf > grenzwert && t_dead > millis())
    {
      t_auf = avrg_sensor();
      if (logmodus)
      {
        Serial.println(t_auf);
        if (logmodus)
          RexPrintf((char *) " * ");
      }
      delay(1);
    }
    t_diff = (millis() - t_zu);
    analogWrite(open_valve, 0);
    analogWrite(close_valve, 0);
    if (logmodus)
      RexPrintf((char *) "Ventil zu. Zeit vergangen :");
    if (logmodus)
    {
      Serial.println(t_diff);
      if (logmodus)
        RexPrintfln((char *) " ms");
    }
    ventil_stand = 10;
    ventil_unit = t_diff / 10;
    if (logmodus)
      RexPrintfln((char *) "Setzt Ventil wieder auf ZU");
    analogWrite(close_valve, max_pow);
    analogWrite(open_valve, 0);
    t_zu = millis();
    t_auf = cur_ref;
    t_dead = millis() + 8000;
    while (t_auf > grenzwert && t_dead > millis())
    {
      t_auf = avrg_sensor();
      if (logmodus)
      {
        Serial.println(t_auf);
        if (logmodus)
          RexPrintf((char *) " * ");
      }
      delay(1);
    }
    analogWrite(close_valve, 0);
    // Set new max Count
    if (logmodus)
      RexPrintfln((char *) "Setzt Ventil auf Position 5 10 0");
    //      ventil_unit=(t_diff/12;   // Kolbenhub begrenzen auf 5/6
    avrg_sensor(); // Dummy lesen
    delay(5000);
    ventil_set(5);

    delay(5000);
    ventil_set(10);
    delay(5000);
    ventil_set(0);
    if (logmodus)
      RexPrintfln((char *) "All Modes Set OK, Close Valve");
  }
  return 1;
}

int find_cnt(int cnt)
{
  static int ar_cnt[50], ar_pos = 0;

  int foundi = 0;
  if (ar_cnt[ar_pos++] == cnt)
  {
    ar_cnt[ar_pos] = cnt;
    if (logmodus)
      RexPrintf((char *) "%d-", ar_pos);
    if (ar_pos == 28)
    {
      for (int y = 0; y < 28; y++)
        ar_cnt[y] = 0;
      ar_pos = 0;
      return 1;
    }
  }
  else
  {
    ar_pos = 0;
    ar_cnt[ar_pos] = cnt;
    if (logmodus)
      RexPrintf((char *) "\rcnt %d :", cnt);
  }
  return (0);
}

int smooth_open(int pos)
{
  int xx = 500, pos_time;
  long t_dead;
  analogWrite(open_valve, max_pow);
  delay(10);
  pos_time = pos * ventil_unit;
  t_dead = millis() + pos_time;
  // Kein Durchfluss bei stufe 1 +2 ohne nächste Zeile
  if (ventil_stand == 0)
    t_dead += 1000; // add 1000 ms at beginning
  while (t_dead > millis() && !find_cnt(analogRead(A0)))
  {
    delay(10);
  }
  analogWrite(close_valve, 0);
  analogWrite(open_valve, 0);
  if (logmodus)
    RexPrintf((char *) "\rVentil set open to %d", pos);

  if (t_dead < millis())
  {
    return 1;
  }
  if (logmodus)
    RexPrintf((char *) "\nVENTIL MAX OPENED\n");
  return 2;
}

int smooth_pos(int pos)
{
  if (pos == 0)
  {
    smooth_close(pos);
  }
  else if (pos > ventil_stand)
  {
    smooth_open(pos - ventil_stand);
  }
  else if (pos < ventil_stand)
  {
    smooth_close(ventil_stand - pos);
  }
  else
    return 0;
  ventil_stand = pos;
  return 0;
}

int smooth_close(int pos)
{
  int xx = 500, pos_time;
  long t_dead;
  if (pos == 0)
  {
    pos_time = 15000;
  }
  else
  {
    pos_time = pos * ventil_unit;
  }
  //
  analogWrite(close_valve, max_pow);
  delay(10);
  t_dead = millis() + pos_time;
  while (t_dead > millis() && !find_cnt(analogRead(A0)))
  {
    delay(10);
  }
  analogWrite(close_valve, 0);
  analogWrite(open_valve, 0);
  if (logmodus)
    RexPrintf((char *) "\rVentil set closed to %d", pos);
  if (t_dead < millis())
  {
    return 1;
  }
  if (logmodus)
    RexPrintf((char *) "\nVENTIL CLOSED\n");
  return 2;
}

int new_ventile_setup()
{
  ventil_unit = 700; // ms motor on per unit
  max_pow = 1024;    // Set Motor Power of 1024
  smooth_close(0);
  ventil_stand = 0;
  smooth_open(10);
  ventil_stand = 10;
  smooth_close(0);
  ventil_stand = 0;
  return 1;
}

int ventile_test()
{
  long t_zu = 0, t_auf, t_diff, t_dead = millis() + 15000; // Default max 8 sek
  long grenzwert, cur_ref_add = 0;
  int xx;

  max_pow = 1000; // Set Motor Power of 1024
  //
  grenzwert = cur_ref - cur_diff;
  //    while(1)
  {
    analogWrite(close_valve, max_pow);
    analogWrite(open_valve, 0);
    if (logmodus)
      RexPrintfln((char *) "Start ZU Test");
    t_diff = millis();
    t_auf = cur_ref;
    //     find_cnt(0);
    while (t_dead > millis() && !find_cnt(analogRead(A0)))
    {
      /*      t_auf=analogRead(A0);
            find_cnt(t_auf);
            if(logmodus) RexPrintf(t_auf);if(logmodus) RexPrintf((char *) " * ");
      */
      delay(1);
    }
    // Stop All
    analogWrite(close_valve, 0);
    analogWrite(open_valve, 0);
    if (logmodus)
      RexPrintfln((char *) "Ventil closed");
    delay(1000);
    if (logmodus)
      RexPrintfln((char *) "Start OFFEN Test");
    analogWrite(close_valve, 0);
    analogWrite(open_valve, max_pow);
    t_zu = millis();
    t_auf = cur_ref;
    t_dead = millis() + 15000;
    //     find_cnt(0);
    while (t_dead > millis() && !find_cnt(analogRead(A0)))
    {
      /*        t_auf=analogRead(A0);
             find_cnt(t_auf);
               if(logmodus) RexPrintf(t_auf);if(logmodus) RexPrintf((char *) " * ");*/
      delay(1);
    }
    t_diff = (millis() - t_zu);
    analogWrite(open_valve, 0);
    analogWrite(close_valve, 0);
    if (logmodus)
      RexPrintf((char *) "Ventil zu. Zeit vergangen :");
    if (logmodus)
    {
      Serial.println(t_diff);
      if (logmodus)
        RexPrintfln((char *) " ms");
    }
    delay(5000);
    ventil_set(0);
    if (logmodus)
      RexPrintfln((char *) "All Modes Set OK, Close Valve");
    //      while(!if(logmodus) Serial.available());
  }
  return 1;
}
