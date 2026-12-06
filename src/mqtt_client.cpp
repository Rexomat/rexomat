//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>
#define MQTT_MAX_PACKET_SIZE 192
#include "rex.h"

// #include <EEPROM.h>
// #include <ESP8266WiFi.h>
#include H_WEBSERVER
#include <PubSubClient.h>
// #include <Wire.h>

char mqtt_server[16] = MQTTSERVERIP;
char subscribe_root[] = "REXAPPS/remote";
String rem_kellertuer = "REXAPPS/remote/Keller/TUEROEFFNER/RELAIS/RELAIS2/OUT";

// char subscribe[]="ESP010"; // Device ID
extern String machine;
char mqtt_extern_sensor[80], mqtt_intern_sensor[80];

byte mqtt_logmodus = 1;
byte disable_mqtt = 0; // set when MQTTSERVER adress ist 0 or to short

#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
WiFiClient espClient;
PubSubClient mqtt_client(espClient);
#else
EthernetClient espClient;
PubSubClient mqtt_client(espClient);
#endif

uint64_t save_station_config = 0, save_ext_station_config = 0;
char oraum[16], omachine[16];

#define DELIM '/'

/// BASIS liest externe Temperatur vom MQTT Server
#define MAX_MQTT_PART 24
char ort[16], stname[16], geraetegruppe[16], geraet[16];
werte wirt;
rem_stat remsi;
// char  *topiclist[128];
int mqtt_topics = 0;
volatile int mqttcallback_isrunning = 0;

#define AB_DATA_INT 0
#define AB_DATA_FLOAT 1
#define AB_DATA_STRING 2
#define AB_DATA_xx 3

mqtt_callbacklist mqttliste[16];
int mqttmembercnt = 0;

bool rf_handlemqtt(char *daten) // für NRF Chip
{
  // char subscr[120];
  // sprintf(subscr, "%s/%s/%s/TEMP/1W_%d/OUT", subscribe_root, raum, &machine[0], x + 1);

  rem_stat *nrf_dev;
  nrf_dev = find_rem_statm(nrf_stats.stname);
  save_station_config = station_config;
  save_ext_station_config = ext_station_config;
  strcpy(omachine, machine.c_str());
  strcpy(oraum, raum);
  machine = nrf_dev->stname;
  strcpy(raum, nrf_dev->ort);
  mqtt_client_loop();
  machine = omachine;
  strcpy(raum, oraum);
  station_config = save_station_config;
  ext_station_config = save_ext_station_config;
  return false;
}
/*
bool checknewtopic(char *ntopic)
{
    int toppis=0,notfound=1;
    if(mqtt_topics > 126) return false;
    if(strstr(ntopic,"RUNTIME") || strstr(ntopic,"CHIPID") || strstr(ntopic,"/IP") || strstr(ntopic,"EXTCONFIG") || strstr(ntopic,"REXOMATEN")|| strstr(ntopic,"CONFIG")) return false; // filter unnötige heraus
    if(mqtt_topics == 0) { topiclist[0]=(char *) malloc(strlen(ntopic)+1); strcpy(topiclist[0],ntopic); mqtt_topics=1; return true; }
    while(toppis < mqtt_topics && notfound)
    {
      if(!strcmp(topiclist[toppis],ntopic))
      {
        notfound=0;
      }
      toppis++;
    }

    if(notfound)
    {
      topiclist[mqtt_topics]=(char *) malloc(strlen(ntopic)+1);
      strcpy(topiclist[mqtt_topics],ntopic);
      //RexPrintf((char *) "       NEW Topic %s",topiclist[mqtt_topics]);
      mqtt_topics++;
    }
    return notfound;
}
    */

char *mqtt_id2text(int mid, char *dumsel) // GIbt MQTT String zurürck , ohne REXAPPS/remote, nach Liste in der TASK Seite
{

  // char dumsel[80]="";
  rem_stat *rs_begin = rem_base;
  int zaehl = 0, device_zaehl = 0, findi = 0;
  int cnts = 0;

  if (rs_begin == NULL)
    return "";
  while (rs_begin->prev != NULL)
    rs_begin = rs_begin->prev;
  // RexPrintf((char *) " \n\nMQTT check ID %d \n\n", mid);
  do
  {
    werte *messi = rs_begin->messung;
    if (messi != NULL)
    {
      int funi = 0;
      while (messi->prev != NULL)
        messi = messi->prev;
      do
      {
        if (cnts == mid)
        {
          sprintf(dumsel, "%s/%s/%s/%s/OUT", rs_begin->ort, rs_begin->stname, rs_begin->geraetegruppe, messi->devicename);
          // RexPrintf((char *) " \n\nMQTT found %s Len: %d \n\n", dumsel,strlen(dumsel));
          return dumsel;
        }
        cnts++;
        if (messi->next != NULL)
          messi = messi->next;
        else
          funi = 1;
        device_zaehl++;
      } while (!funi);
    }

    if (rs_begin->next != NULL)
    {
      rs_begin = rs_begin->next;
    }
    else
      findi = 1;
  } while (!findi);
  RexPrintf((char *) " \n\nMQTT NOT found \n\n");
  return dumsel;
}

void callback(char *otopic, byte *payload, unsigned int ilength)
{
  if (disable_mqtt)
    return;
  char topic[strlen(otopic) + 1];
  strcpy(topic, otopic);
  // char ivalue[MQTT_MAX_PACKET_SIZE];
  // if(mqttcallback_isrunning) return;
  char ivalue[ilength + 1];
  if (ilength >= 33)
  {
    if (mqtt_logmodus)
      RexPrintf((char *) "Max Packetsite reached");
    return;
  }
  if (ilength <= 0)
  {
    return;
  }
  strncpy(ivalue, (char *)payload, ilength);
  ivalue[ilength] = 0;
  //  if(mqtt_logmodus) RexPrintfln(ivalue);
  // if(mqtt_logmodus) RexPrintfln(payload);

  //  find_pattern(topic, ort,stname,geraetegruppe,geraet,ivalue);
  if (bitRead64(station_config, CONFIG_REXOMATEN)) // Rexomaten Remotestation , new with mysql integration
  {
    int x = 0, yy, buff_start = 0, pos = strlen(subscribe_root) + 1;
    int pat_len = strlen(topic);
    char buffel[16];

    while (topic[pos] != DELIM && x < 16 && pos < pat_len)
    {
      remsi.ort[x++] = topic[pos++];
    }
    if (x < 16)
    {
      remsi.ort[x] = 0;
      //     RexPrintf((char *) "\rOrt  %s  ", remsi.ort);
      x = 0;
      pos++;
      while (topic[pos] != DELIM && x < 16 && pos < pat_len)
      {
        remsi.stname[x++] = topic[pos++];
      }
      if (x < 16)
      {
        remsi.stname[x] = 0;
        //         RexPrintf((char *) "Stations Name  %s ", remsi.stname);
        //         RexPrintf((char *) "-- Stations Name  %s \n", stname);
        x = 0;
        pos++;
        while (topic[pos] != DELIM && x < 16 && pos < pat_len)
        {
          geraetegruppe[x++] = topic[pos++];
        }
        if (x < 16)
        {
          geraetegruppe[x] = 0;
          strcpy(remsi.geraetegruppe, geraetegruppe);
          // RexPrintf((char *) "Geraetegruppe %s ", geraetegruppe);
          x = 0;
          pos++;
          // if(!strcmp(geraetegruppe,"TEMP")) bitSet(wirt.intern_status,SQLENABLELOGGER);
          while (topic[pos] != DELIM && x < 16 && pos < pat_len)
          {
            wirt.devicename[x++] = topic[pos++];
          }
          if (x && x < 16)
          {
            wirt.devicename[x] = 0;
            x = 0;
            pos++;
            {
              //                  RexPrintf((char *) "\r Gerät %s",wirt.devicename);
              //             strcpy(wirt.devicename,geraet);
              strcpy(wirt.wert, ivalue);
              // if(wirt.devicename[0] == '1' && wirt.devicename[1] == 'W' && wirt.devicename[2] == '_') bitSet(wirt.intern_status,SQLENABLELOGGER);
              remstat_set_device(&remsi, &wirt);
            }
          }
          else
          {
            //         wirt.devicename[0]=0;
            //              RexPrintf((char *) "Untersuche Geraetegruppe %s ", geraetegruppe);

            if (!strcmp(geraetegruppe, "IP"))
            {
              strcpy(remsi.IP, ivalue);
              remstat_set_IP(&remsi);
#if (USE_SQL)              
              if (bitRead64(ext_station_config, CONFIG_HAS_SQLBASE))
                SQL_CreateCheckNewStation(find_rem_stat(&remsi));
#endif            
            }

            else if (!strcmp(geraetegruppe, "CHIPID"))
            {
              strcpy(remsi.ChipId, ivalue);
              remstat_set_chipid(&remsi);
            }
            else if (!strcmp(geraetegruppe, "CONFIG"))
            {
              remsi.rem_station_config = Char_to_Bit64(ivalue);
              remstat_set_config(&remsi);
            }
            else if (!strcmp(geraetegruppe, "EXTCONFIG"))
            {
              remsi.rem_ext_station_config = Char_to_Bit64(ivalue);
              remstat_set_ext_config(&remsi);
            }
            else if (!strcmp(geraetegruppe, "RUNTIME"))
            {
              remsi.runtime = atol(ivalue);
              remstat_set_runtime(&remsi);
            }
            else
            {
            } // Neue Untergruppe anlegen
          }
        }
      }
      //       RexPrintf((char *) "Meldung :"); RexPrintfln(ivalue );
      if (strcmp(remsi.ort, "REXOMATEN") && strcmp(remsi.ort, "IP"))
        check_for_new_station(&remsi); // Wenn keine REXOMATEN (alte Einträge)
    }
    mqttcallback_isrunning = 0;
  }
  /////////////////////////////////////
  char subscr[128];

#if (USE_LVGL)
  for (int z = 0; z < REX_LVGL_MQTT_BUTTONS; z++)
  {
    if (rex_lvgl_buttons[z].getstate() != REX_HC_STATE_UNDEFINED)
    {
      if (!strcmp(topic, rex_lvgl_buttons[z].source()))
      {
        if (!strcmp(ivalue, "ON"))
          rex_lvgl_buttons[z].setstate(LV_STATE_CHECKED);
        else
          rex_lvgl_buttons[z].setstate(0);
        rex_lvgl_mqtt_aktualisiert=1;
        //              if(!strcmp(ivalue,"ON")) lv_obj_add_state(rex_lvgl_buttons[z].checkbox_obj(), LV_STATE_CHECKED);
        //              else lv_obj_clear_state(rex_lvgl_buttons[z].checkbox_obj(), LV_STATE_CHECKED);
        RexPrintf((char *) " Ivalue %s", ivalue);
        return;
      }
    }
  }

  for (int v = 0; v < MAXVARIOTEMPS; v++)
  {
    if (!strcmp(topic, mqtt_variotemp[v]))
    {
      if (mqtt_logmodus) RexPrintf((char *) " Wert :");
      ivalue[ilength] = 0;
      if (mqtt_logmodus) RexPrintfln(ivalue);
      variotemp[v] = atof(ivalue);
      return;
    }
    yield();
  }
  
#endif

  if (bitRead64(station_config, CONFIG_HAS_433_TX))
  {
    if (!strcmp(topic, "RF433/SWITCH"))
    {
      if (mqtt_logmodus)
        RexPrintfln(topic);
    }
    return;
  }
#if (USE_LTE)  
  if (bitRead64(ext_station_config, CONFIG_HAS_LTEMODUL))
  {
    if (!strcmp(topic, rem_kellertuer.c_str()))
    {
      if (!strcmp(ivalue, "ON"))
      {
        sent_sms();
        if (mqtt_logmodus)
          RexPrintf((char *) "\rKellertuer AUF !!!!!!!!!!!!!!!!!!\n");
      }
      return;
    }
  }
#endif  
#if (USE_SERVO)
  if (bitRead64(station_config, CONFIG_HAS_SERVO))
  {
    sprintf(subscr, "%s/%s/%s/SERVO/POS/IN", subscribe_root, raum, &machine[0]);
    if (!strcmp(topic, subscr))
    {
      ivalue[ilength] = 0;
      if (mqtt_logmodus)
        RexPrintf((char *) "\rReceive via MQTT Servo POS %s\n", ivalue);
      open_window(atoi(ivalue));
    }
  }
#endif  
  if (bitRead64(station_config, CONFIG_HAS_IRF520))
  {
    sprintf(subscr, "%s/%s/%s/IRF520/SPEED/IN", subscribe_root, raum, &machine[0]);
    if (!strcmp(topic, subscr))
    {
      ivalue[ilength] = 0;
      if (mqtt_logmodus)
        RexPrintf((char *) "\rReceive via MQTT IRF520 Setting %s\n", ivalue);
      analogWrite(irf520_port, atoi(ivalue));
      sensor_has_changed = CONFIG_HAS_IRF520;
    }
  }
  if (bitRead64(station_config, CONFIG_HAS_RELAIS1_2) || bitRead64(station_config, CONFIG_HAS_RELAIS1_1))
  {
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS1/IN", subscribe_root, raum, &machine[0]);
    if (!strcmp(topic, subscr))
    {
      if (mqtt_logmodus)
        RexPrintf((char *) "\rReceive via MQTT Relais %s\n", ivalue);
      sw_relais1_onoff(atoi(ivalue));
      sensor_has_changed = CONFIG_HAS_RELAIS1_2;
    }
    else
    {
      sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS2/IN", subscribe_root, raum, &machine[0]);
      if (!strcmp(topic, subscr))
      {
        ivalue[ilength] = 0;
        sw_relais2_onoff(atoi(ivalue));
        sensor_has_changed = CONFIG_HAS_RELAIS1_1;
      }
    }
    //  if(mqtt_logmodus) RexPrintfln((char *) "has Relais ?");
  }
  if (bitRead64(station_config, CONFIG_HAS_RELAIS2_1))
  {
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS3/IN", subscribe_root, raum, &machine[0]);
    if (!strcmp(topic, subscr))
    {
      if (mqtt_logmodus)
        RexPrintf((char *) "\rReceive via MQTT Relais %s\n", ivalue);
      sw_relais3_onoff(atoi(ivalue));
      sensor_has_changed = CONFIG_HAS_RELAIS2_1;
    }
  }
  if (bitRead64(station_config, CONFIG_HAS_RELAIS2_2))
  {
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS4/IN", subscribe_root, raum, &machine[0]);
    if (!strcmp(topic, subscr))
    {
      if (mqtt_logmodus)
        RexPrintf((char *) "\rReceive via MQTT Relais %s\n", ivalue);
      sw_relais4_onoff(atoi(ivalue));
      sensor_has_changed = CONFIG_HAS_RELAIS2_2;
    }
  }

  if ((mqtt_extern_sensor[0] != '-') && !strcmp(topic, mqtt_extern_sensor))
  {
    if (mqtt_logmodus)
      RexPrintf((char *) "Extern Temp :");
    ivalue[ilength] = 0;
    if (mqtt_logmodus)
      RexPrintfln(ivalue);
    extern_temp = atof(ivalue);
    return;
  }
  if ((mqtt_intern_sensor[0] != '-') && !strcmp(topic, mqtt_intern_sensor))
  {
    if (mqtt_logmodus)
      RexPrintf((char *) "Intern Temp :");
    ivalue[ilength] = 0;
    if (mqtt_logmodus)
      RexPrintfln(ivalue);
    intern_temp = atof(ivalue);
    return;
  }
  else if (station_typ == WITTYCLOUD)
  {
    if (ivalue[0] == '-')
    {
      if (redbluetemp > 30)
        redbluetemp -= 1;
    }
    else if (ivalue[0] == '+')
      redbluetemp += 1;
    //    if(mqtt_logmodus) RexPrintf((char *) "Set redbluetemp to %d", redbluetemp);
    mqtt_loop(station_config);
  }
  else if (bitRead64(station_config, CONFIG_HAS_THERMY) || bitRead64(station_config, CONFIG_HAS_MOTOR))
  {
    if (ivalue[0] == '-')
    {
      if (bitRead64(station_config, CONFIG_HAS_THERMY))
      {
        cur_temp_set -= 1;
        set_temp(cur_temp_set);
      }
      else
      {
        if (ventil_stand > 1)
          ventil_set(ventil_stand - 1);
        else if (ventil_stand == 1)
          force_close_ventil();
      }
    }
    else if (ivalue[0] == '+')
    {
      if (bitRead64(station_config, CONFIG_HAS_THERMY))
      {
        cur_temp_set += 1;
        set_temp(cur_temp_set);
      }
      else
      {
        if (ivalue[0] == '+')
          ventil_set(ventil_stand + 1);
        else if (ivalue[0] == 'f')
          force_close_ventil();
      }
    }
    else
    {
      int waldi = atoi(ivalue);
      if (bitRead64(station_config, CONFIG_HAS_THERMY))
      {
        cur_temp_set = waldi;
        set_temp(cur_temp_set);
      }
      else if (waldi != ventil_stand)
        ventil_set(waldi);
    }
    if (mqtt_logmodus)
      RexPrintfln((char *) "");
  }
  mqttcallback_isrunning = 0;
}

void mqtt_task()
{
  char dumsel2[80];
  char dumsel[92];
  int x = 0;
  while (x < mqttmembercnt)
  {
    sprintf(dumsel, "REXAPPS/remote/%s", mqttliste[x].topic);
    mqtt_client.subscribe(dumsel);
    mqtt_client.loop();
  }
}

int mqtt_recon = 0;



void reconnect(uint64_t station_config)
{
  char subscr[120];
  int x = 0;
  if (disable_mqtt)
    return;
  if (station_wifi_mode || mqtt_is_off)
    return;

  //   Define subscribing only for this Chip relevant messagesmqtt_is_off

  while (!mqtt_client.connected() && x < 2)
  {
    delay(1);
    if (mqtt_logmodus)
    {
      RexPrintf((char *) "Attempting MQTT reconnection...");
    }
    // Attempt to connect
    if (mqtt_client.connect(ChipID))
    {
      // Extern sensor
      if (bitRead64(station_config, CONFIG_REXOMATEN))
      {
        sprintf(subscr, "%s/#", subscribe_root);
        if (mqtt_logmodus)
          RexPrintfln(subscr);
        mqtt_client.subscribe(subscr);
        mqtt_client.loop();
      }
      else
      {
#if (USE_LVGL)
        for (int z = 0; z < REX_LVGL_MQTT_BUTTONS; z++)
        {
          if (rex_lvgl_buttons[z].getstate() != REX_HC_STATE_UNDEFINED)
          {
            mqtt_client.subscribe(rex_lvgl_buttons[z].source());
            mqtt_client.loop();
             RexPrintf((char *) "\r\n connected. Subscribe to %s:", rex_lvgl_buttons[z].source());
          }
        }
        for (int v = 0; v < MAXVARIOTEMPS; v++)
        {
          if (mqtt_logmodus)
            RexPrintf((char *) "\r\n connected. Subscribe to %s:", mqtt_variotemp[v]);
          mqtt_client.subscribe(mqtt_variotemp[v]);
          mqtt_client.loop();
        }

#endif
        if (mqtt_extern_sensor[0] != '-')
        {
          if (mqtt_logmodus)
            RexPrintf((char *) " connected. Subscribe to %s:", mqtt_extern_sensor);
          mqtt_client.subscribe(mqtt_extern_sensor);
          mqtt_client.loop(); // important when subcribing to mutiple channels , otherwise client disconnect
        }
        if (mqtt_intern_sensor[0] != '-')
        {
          if (mqtt_logmodus)
            RexPrintf((char *) " connected. Subscribe to %s:", mqtt_intern_sensor);
          mqtt_client.subscribe(mqtt_intern_sensor);
          mqtt_client.loop(); // important when subcribing to mutiple channels , otherwise client disconnect
        }

        if (bitRead64(ext_station_config, CONFIG_HAS_LTEMODUL))
        {
          if (mqtt_logmodus)
            RexPrintfln(rem_kellertuer);
          mqtt_client.subscribe(rem_kellertuer.c_str());
          mqtt_client.loop();
        }
        if (bitRead64(station_config, CONFIG_HAS_433_TX))
        {
          sprintf(subscr, "%s/%s/%s/RF433/SWITCH/IN", subscribe_root, raum, &machine[0]);
          if (mqtt_logmodus)
            RexPrintfln(subscr);
          mqtt_client.subscribe(subscr);
          mqtt_client.loop();
        }
        if (bitRead64(station_config, CONFIG_HAS_SERVO))
        {
          sprintf(subscr, "%s/%s/%s/SERVO/POS/IN", subscribe_root, raum, &machine[0]);
          if (mqtt_logmodus)
            RexPrintfln(subscr);
          mqtt_client.subscribe(subscr);
          mqtt_client.loop();
        }

        if (bitRead64(station_config, CONFIG_HAS_IRF520))
        {
          sprintf(subscr, "%s/%s/%s/IRF520/SPEED/IN", subscribe_root, raum, &machine[0]);
          if (mqtt_logmodus)
            RexPrintfln(subscr);
          mqtt_client.subscribe(subscr);
          mqtt_client.loop();
        }

        if (bitRead64(station_config, CONFIG_HAS_RELAIS1_1) || bitRead64(station_config, CONFIG_HAS_RELAIS1_1))
        {
          sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS1/IN", subscribe_root, raum, &machine[0]);
          mqtt_client.subscribe(subscr);
          mqtt_client.loop();
        }
        if (bitRead64(station_config, CONFIG_HAS_RELAIS1_2))
        {
          sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS2/IN", subscribe_root, raum, &machine[0]);
          mqtt_client.subscribe(subscr);
          mqtt_client.loop();
        }
        if (bitRead64(station_config, CONFIG_HAS_RELAIS2_1) || bitRead64(station_config, CONFIG_HAS_RELAIS1_1))
        {
          sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS3/IN", subscribe_root, raum, &machine[0]);
          mqtt_client.subscribe(subscr);
          mqtt_client.loop();
        }
        if (bitRead64(station_config, CONFIG_HAS_RELAIS2_2))
        {
          sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS4/IN", subscribe_root, raum, &machine[0]);
          mqtt_client.subscribe(subscr);
          mqtt_client.loop();
        }
        mqtt_task();
      }
    }
    else
    {
      if (mqtt_logmodus)
        RexPrintf((char *) "failed, rc=");
      if (mqtt_logmodus)
      {
        RexPrintf(mqtt_client.state());
        x++;
      }
    }
  }
}

extern float sensor_value, middled_value;
void mqtt_setup()
{
  if (strlen(mqtt_server) < 10)
  {
    disable_mqtt = 1;
    RexPrintfln((char *) "\n\nDISABLE MQTT\n");
    return;
  }
  if (!station_wifi_mode && !mqtt_is_off)
  {
    if (mqtt_logmodus)
      RexPrintf((char *) "\rMQTT Setup zu Server %s", mqtt_server);
    mqtt_client.setServer(mqtt_server, 1883);
    mqtt_client.setCallback(callback);
    if (mqtt_logmodus)
      RexPrintf((char *) "\rMQTT Done", mqtt_server);
  }
}

extern float celsius;

void mqtt_client_loop()
{
  if (disable_mqtt)
    return;
  if (!station_wifi_mode || !mqtt_is_off)
    mqtt_client.loop(); // temporaer deaktiviert
}

void mqtt_loop(uint64_t station_config)
{
  if (disable_mqtt)
    return;
  if (station_wifi_mode || mqtt_is_off)
    return;
  char tempr[120];
  char subscr[120];
  // sprintf(subscr, "%s/%s/%s/TEMP/1W_1/OUT", subscribe_root, raum, &machine[0]);

  if (!mqtt_client.connected())
  {
    reconnect(station_config);
  }

  if (bitRead64(station_config, CONFIG_HAS_1WIRE))
  {

    for (int x = 0; x < onewires_found; x++)
    {
      sprintf(subscr, "%s/%s/%s/TEMP/1W_%d/OUT", subscribe_root, raum, &machine[0], x + 1);
      dtostrf(onewirepool[x].messwert, 0, 2, tempr);
      if (!station_wifi_mode)
        mqtt_publish(subscr, tempr);
    }
  }

  if (ACTIVE_ADCS)
  {

    for (int x = 0; x < ACTIVE_ADCS; x++)
    {
      sprintf(subscr, "%s/%s/%s/SENSOR/ADC%d/OUT", subscribe_root, raum, &machine[0], x + 1);
      dtostrf(analog_printables[x], 0, 2, tempr);
      if (!station_wifi_mode)
        mqtt_publish(subscr, tempr);
    }
  }

  if (bitRead64(station_config, CONFIG_HAS_MOTOR))
  {
    sprintf(tempr, "%d", ventil_stand);
    sprintf(subscr, "%s/%s/%s/THERMO/HEIZUNG/OUT", subscribe_root, raum, &machine[0]);
    mqtt_publish(subscr, tempr);
    sprintf(subscr, "%s/%s/%s/SWITCH/SWITCH1/OUT", subscribe_root, raum, &machine[0]);
    sprintf(tempr, "%d", window_status);
    mqtt_publish(subscr, tempr);
  }
  if (bitRead64(station_config, CONFIG_HAS_THERMY))
  {
    sprintf(tempr, "%d", cur_temp_set);
    sprintf(subscr, "%s/%s/%s/THERMO/HEIZUNG/OUT", subscribe_root, raum, &machine[0]);
    mqtt_publish(subscr, tempr);
  }
  if (bitRead64(station_config, CONFIG_HAS_I2C_CLIENT) && MAX_ADCS > 0)
  {
    for (int x = 0; x < MAX_ADCS; x++)
    {
      sprintf(subscr, "%s/%s/%s/FEUCHTE/SENSOR%d/OUT", subscribe_root, raum, &machine[0], x + 1);
      sprintf(tempr, "%d", feuchte.sensor[x].messwert);
      mqtt_publish(subscr, tempr);
    }
  }
  if (bitRead64(station_config, CONFIG_HAS_VOLTMETER))
  {
    sprintf(subscr, "%s/%s/%s/SOLAR/VOLTAGE1/OUT", subscribe_root, raum, &machine[0]);
    sprintf(tempr, "%.1f", voltage1);
    mqtt_publish(subscr, tempr);
  }

  if (bitRead64(station_config, CONFIG_HAS_VOLTMETER12))
  {
    sprintf(subscr, "%s/%s/%s/SOLAR/VOLTAGE1/OUT", subscribe_root, raum, &machine[0]);
    sprintf(tempr, "%.1f", voltage1);
    mqtt_publish(subscr, tempr);
    sprintf(subscr, "%s/%s/%s/SOLAR/VOLTAGE2/OUT", subscribe_root, raum, &machine[0]);
    sprintf(tempr, "%.1f", voltage2);
    mqtt_publish(subscr, tempr);
  }

  if (station_typ == WITTYCLOUD)
  {
    sprintf(tempr, "%d", redbluetemp);
    sprintf(subscr, "%s/%s/%s/THERMO/BOILER/OUT", subscribe_root, raum, &machine[0]);
    mqtt_publish(subscr, tempr);
  }

  if (bitRead64(station_config, CONFIG_HAS_SERVO))
  {
    sprintf(tempr, "%d", servopos);
    sprintf(subscr, "%s/%s/%s/SERVO/POS/OUT", subscribe_root, raum, &machine[0]);
    mqtt_publish(subscr, tempr);
  }

  if (bitRead64(station_config, CONFIG_HAS_IRF520))
  {
    sprintf(tempr, "%d", irfpos);
    sprintf(subscr, "%s/%s/%s/IRF520/SPEED/OUT", subscribe_root, raum, &machine[0]);
    mqtt_publish(subscr, tempr);
  }
#if USE_MHZ433 == 1
  if (bitRead64(station_config, CONFIG_HAS_433_TX))
  {
    for (int x = 0; x < 6; x++)
    {
      sprintf(subscr, "%s/%s/%s/RF433/SWITCH%d/OUT", subscribe_root, raum, &machine[0], x);
      if (rex_switches[x].onoff)
      {
        mqtt_publish(subscr, "ON");
      }
      else
        mqtt_publish(subscr, "OFF");
    }
  }
#endif
  if (bitRead64(station_config, CONFIG_HAS_LIGHTSENSOR))
  {
    sprintf(subscr, "%s/%s/%s/SENSOR/LIGHT/OUT", subscribe_root, raum, &machine[0]);
    sprintf(tempr, "%d", analogRead(WITTY_LIGHT_SENSOR));
    mqtt_publish(subscr, tempr);
  }

  if (bitRead64(station_config, CONFIG_HAS_PIR))
  {
    sprintf(subscr, "%s/%s/%s/SENSOR/PIR/OUT", subscribe_root, raum, &machine[0]);
    if (digitalRead(pir_port) == 1)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }
#if defined HAS_ESN160
  if (bitRead64(station_config, CONFIG_HAS_ENS160))
  {
    sprintf(subscr, "%s/%s/%s/SENSOR/ESN160_CO2/OUT", subscribe_root, raum, &machine[0]);
    sprintf(tempr, "%d", esn160_co2);
    mqtt_publish(subscr, tempr);
    sprintf(subscr, "%s/%s/%s/SENSOR/ESN160_HUMI/OUT", subscribe_root, raum, &machine[0]);
    sprintf(tempr, "%d", esn160_humi);
    mqtt_publish(subscr, tempr);
    sprintf(subscr, "%s/%s/%s/SENSOR/ESN160_TVOC/OUT", subscribe_root, raum, &machine[0]);
    sprintf(tempr, "%d", esn160_tvoc);
    mqtt_publish(subscr, tempr);
    sprintf(subscr, "%s/%s/%s/SENSOR/ESN160_TEMP/OUT", subscribe_root, raum, &machine[0]);
    sprintf(tempr, "%2.1f", esn160_temp);
    mqtt_publish(subscr, tempr);
  }
#endif
  if (bitRead64(station_config, CONFIG_HAS_PIRx3))
  {
    sprintf(subscr, "%s/%s/%s/SENSOR/PIR1/OUT", subscribe_root, raum, &machine[0]);
    if (digitalRead(pir1_port) == 1)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");

    sprintf(subscr, "%s/%s/%s/SENSOR/PIR2/OUT", subscribe_root, raum, &machine[0]);
    if (digitalRead(pir2_port) == 1)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
    sprintf(subscr, "%s/%s/%s/SENSOR/PIR3/OUT", subscribe_root, raum, &machine[0]);
    if (digitalRead(pir3_port) == 1)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }

  if (bitRead64(station_config, CONFIG_HAS_RELAIS1_1) || bitRead64(station_config, CONFIG_HAS_RELAIS1_1))
  {
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS1/OUT", subscribe_root, raum, &machine[0]);
    if (relais1_onoff)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }
  if (bitRead64(station_config, CONFIG_HAS_RELAIS1_2))
  {
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS2/OUT", subscribe_root, raum, &machine[0]);
    if (relais2_onoff)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
    //   if(mqtt_logmodus) RexPrintfln((char *) "Relais OUT");
  }
  if (bitRead64(station_config, CONFIG_HAS_RELAIS2_1))
  {
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS3/OUT", subscribe_root, raum, &machine[0]);
    if (relais1_onoff)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }
  if (bitRead64(station_config, CONFIG_HAS_RELAIS2_2))
  {
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS4/OUT", subscribe_root, raum, &machine[0]);
    if (relais3_onoff)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
    //   if(mqtt_logmodus) RexPrintfln((char *) "Relais OUT");
  }
  if (bitRead64(station_config, CONFIG_HAS_RELAISx8))
  {
    for (int ix = 0; ix < 8; ix++)
    {
      sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS%d/OUT", subscribe_root, raum, &machine[0], ix + 1);
      if (pinmode[ix] == LOW)
      {
        mqtt_publish(subscr, "ON");
      }
      else
        mqtt_publish(subscr, "OFF");
    }
    //   if(mqtt_logmodus) RexPrintfln((char *) "Relais OUT");
  }

  dtostrf(millis() / 1000, 0, 0, tempr); // Change to seconds in V1.42
  sprintf(subscr, "%s/%s/%s/RUNTIME", subscribe_root, raum, &machine[0]);
  mqtt_publish(subscr, tempr);
  sprintf(subscr, "%s/%s/%s/IP", subscribe_root, raum, &machine[0]);
  if (myIP[0] != 0)
    mqtt_publish(subscr, (char *)myWiFiIP.toString().c_str());
  sprintf(subscr, "%s/%s/%s/IP", subscribe_root, raum, &machine[0]);
  if (myWiFiIP[0] != 0)
    mqtt_publish(subscr, (char *)myWiFiIP.toString().c_str());
  sprintf(subscr, "%s/%s/%s/CHIPID", subscribe_root, raum, &machine[0]);
  mqtt_publish(subscr, ChipID);
  char dumstr[32];
  Bit64_to_char(station_config, dumstr);
  sprintf(subscr, "%s/%s/%s/CONFIG", subscribe_root, raum, &machine[0]);
  mqtt_publish(subscr, dumstr);
  Bit64_to_char(ext_station_config, dumstr);
  sprintf(subscr, "%s/%s/%s/EXTCONFIG", subscribe_root, raum, &machine[0]);
  mqtt_publish(subscr, dumstr);
  // Name & Config
  if (bitRead64(station_config, CONFIG_REXOMATEN))
  {
    sprintf(subscr, "%s/REXOMATEN/%s", subscribe_root, &machine[0]);

    char dumstr[32];
    Bit64_to_char(station_config, dumstr);
    mqtt_publish(subscr, dumstr);
  }
  mqtt_client.loop(); // temporaer deaktiviert
}

void mqtt_send(int mess_typ, char *maschine)
{
  char oldmachinename[24], oldraum[16];
  strcpy(oldmachinename, machine.c_str());
  strcpy(oldraum, raum);
  machine = maschine;
  mqtt_send(mess_typ);
  machine = oldmachinename;
  strcpy(raum, oldraum);
}

void mqtt_send(int mess_typ)
{
  if (disable_mqtt)
    return;
  if (station_wifi_mode || mqtt_is_off)
    return;
  char tempr[20];
  char subscr[80];
  char *maschine = (char *)machine.c_str();
  if (!mqtt_client.connected())
  {
    reconnect(station_config);
  }

  switch (mess_typ)
  {
  case CONFIG_HAS_1WIRE:
    for (int x = 0; x < onewires_found; x++)
    {
      sprintf(subscr, "%s/%s/%s/TEMP/1W_%d/OUT", subscribe_root, raum, maschine, x + 1);
      dtostrf(onewirepool[x].messwert, 0, 2, tempr);
      mqtt_publish(subscr, tempr);
    }
    break;
  case CONFIG_HAS_MOTOR:
  {
    sprintf(tempr, "%d", ventil_stand);
    sprintf(subscr, "%s/%s/%s/THERMO/HEIZUNG/OUT", subscribe_root, raum, maschine);
    mqtt_publish(subscr, tempr);
  }
  break;

  case CONFIG_HAS_SERVO:
  {
    sprintf(tempr, "%d", servopos);
    sprintf(subscr, "%s/%s/%s/SERVO/POS/OUT", subscribe_root, raum, maschine);
    mqtt_publish(subscr, tempr);
  }
  break;

  case CONFIG_HAS_SWITCH:
  {
    sprintf(subscr, "%s/%s/%s/SWITCH/SWITCH1/OUT", subscribe_root, raum, maschine);
    sprintf(tempr, "%d", window_status);
    mqtt_publish(subscr, tempr);
  }
  break;

  case CONFIG_HAS_RGBLED:
  {
    sprintf(tempr, "%d", redbluetemp);
    sprintf(subscr, "%s/%s/%s/THERMO/BOILER/OUT", subscribe_root, raum, maschine);
    mqtt_publish(subscr, tempr);
  }
  break;
#if USE_MHZ433 == 1
  case CONFIG_HAS_433_TX:
  {
    for (int x = 0; x < 6; x++)
    {
      sprintf(subscr, "%s/%s/%s/RF433/SWITCH%d/OUT", subscribe_root, raum, maschine, x);
      if (rex_switches[x].onoff)
      {
        mqtt_publish(subscr, "ON");
      }
      else
        mqtt_publish(subscr, "OFF");
    }
  }
  break;
#endif
  case CONFIG_HAS_PIRx3:
  {
    sprintf(subscr, "%s/%s/%s/SENSOR/PIR1/OUT", subscribe_root, raum, maschine);
    if (digitalRead(pir1_port) == 1)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
    sprintf(subscr, "%s/%s/%s/SENSOR/PIR2/OUT", subscribe_root, raum, maschine);
    if (digitalRead(pir2_port) == 1)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
    sprintf(subscr, "%s/%s/%s/SENSOR/PIR3/OUT", subscribe_root, raum, maschine);
    if (digitalRead(pir3_port) == 1)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }
  break;

  case CONFIG_HAS_PIR:
  {
    sprintf(subscr, "%s/%s/%s/SENSOR/PIR/OUT", subscribe_root, raum, maschine);
    if (digitalRead(pir_port) == 1)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }
  break;

  case CONFIG_HAS_VOLTMETER:
  {
    sprintf(subscr, "%s/%s/%s/SOLAR/VOLTAGE1/OUT", subscribe_root, raum, maschine);
    sprintf(tempr, "%.1f", voltage1);
    mqtt_publish(subscr, tempr);
  }
  break;

  case CONFIG_HAS_VOLTMETER12:
  {
    sprintf(subscr, "%s/%s/%s/SOLAR/VOLTAGE1/OUT", subscribe_root, raum, maschine);
    sprintf(tempr, "%.1f", voltage1);
    mqtt_publish(subscr, tempr);
    sprintf(subscr, "%s/%s/%s/SOLAR/VOLTAGE2/OUT", subscribe_root, raum, maschine);
    sprintf(tempr, "%.1f", voltage2);
    mqtt_publish(subscr, tempr);
  }
  break;

  case CONFIG_HAS_RELAIS1_1:
  {
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS1/OUT", subscribe_root, raum, maschine);
    if (relais1_onoff)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }
  break;

  case CONFIG_HAS_RELAIS1_2:
  {
    /*       sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS1/OUT", subscribe_root, raum,maschine);
           if (relais1_onoff)
           {
             mqtt_publish(subscr, "ON");
           }
           else mqtt_publish(subscr, "OFF");*/
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS2/OUT", subscribe_root, raum, maschine);
    if (relais2_onoff)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }
  break;

  case CONFIG_HAS_RELAIS2_1:
  {
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS3/OUT", subscribe_root, raum, maschine);
    if (relais3_onoff)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }
  break;

  case CONFIG_HAS_RELAIS2_2:
  {
    /*sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS4/OUT", subscribe_root, raum,maschine);
    if (relais1_onoff)
    {
      mqtt_publish(subscr, "ON");
    }
    else mqtt_publish(subscr, "OFF");*/
    sprintf(subscr, "%s/%s/%s/RELAIS/RELAIS2/OUT", subscribe_root, raum, maschine);
    if (relais4_onoff)
    {
      mqtt_publish(subscr, "ON");
    }
    else
      mqtt_publish(subscr, "OFF");
  }
  break;

  case CONFIG_REXOMATEN:
  {
    sprintf(subscr, "%s/REXOMATEN/%s", subscribe_root, maschine);
    Bit64_to_char(station_config, tempr);
    mqtt_publish(subscr, tempr);
  }
  break;

  default:
  {
    dtostrf(millis(), 0, 0, tempr);
    sprintf(subscr, "%s/%s/%s/RUNTIME", subscribe_root, raum, maschine);
    mqtt_publish(subscr, tempr);
    sprintf(subscr, "%s/%s/%s/IP", subscribe_root, raum, maschine);
    if (myIP[0] != 0)
      mqtt_publish(subscr, (char *)myWiFiIP.toString().c_str());
    sprintf(subscr, "%s/%s/%s/IP", subscribe_root, raum, maschine);
    if (myWiFiIP[0] != 0)
      mqtt_publish(subscr, (char *)myWiFiIP.toString().c_str());
  }
  break;
  }
  mqtt_client.loop(); // temporaer deaktiviert
}

void mqtt_send4remote(char *subscr, char *mess)
{
  char maxi[strlen(subscr) + 1], mini[strlen(mess) + 1];
  strcpy(maxi, subscr);
  strcpy(mini, mess);
  // if(disable_mqtt || mqtt_is_off || strlen(subscr) > MAX_TOPIC_LEN) return;

  if (!mqtt_client.connected())
  {
    reconnect(station_config);
  }
  mqtt_client.publish(maxi, mini);
  //  RexPrintf((char *) "\n Sende per MQTT %s : %s\r",maxi,mini);
}

void mqtt_status_mess(char *mess)
{
  if (disable_mqtt)
    return;
  if (station_wifi_mode || mqtt_is_off)
    return;
  char subscr[64];
  sprintf(subscr, "%s/%s/%s/STATUS", subscribe_root, raum, &machine[0]);

  if (!mqtt_client.connected())
  {
    reconnect(station_config);
  }
  mqtt_publish(subscr, mess);
}

void mqtt_send_mess(char *target, char *mess)
{
  if (disable_mqtt)
    return;
  if (station_wifi_mode || mqtt_is_off)
    return;
  if (!mqtt_client.connected())
  {
    reconnect(station_config);
  }
  mqtt_publish(target, mess);
}

void mqtt_publish(char *subsrc, char *mess)
{
#if BUILD_SYS == SYS_P4_DEV 
  if (bitRead64(ext_station_config, CONFIG_HAS_EXTERN_MQTT))
  {
    char dumsel[(MAX_TOPIC_LEN * 2) + 3];
    //   RexPrintf((char *) "MQTT Publish request to remote station %s  %s\r", subsrc,mess);
    sprintf(dumsel, "%c%s\n %s\n", MQTT_SYMBOL, subsrc, mess);
    CCsend(dumsel);
    // sprintf(dumsel, "%c%s\n",MQTT_SYMBOL,mess);
    // CCsend(dumsel);
    return;
  }
#endif
  if (!disable_mqtt || !mqtt_is_off)
  {
    if (!mqtt_client.connected())
      reconnect(station_config);
    mqtt_client.publish(subsrc, mess);
  }
}