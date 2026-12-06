//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>
#if 1
#include "rex.h"
#include "rexevents.h"

_rtask task_list; // Standard TASK
int task_web_alert = 0;
String webalert_str;
int task_anzahl = 0;
float temp_on = TEMP_ON_DEG, temp_off = TEMP_OFF_DEG;

#if USE_NO_LittleFS == 0
// #include "LittleFS.h"
bool removeTaskFile()
{
  _rtask *rtemp = &task_list;

  if (!LittleFS.remove("/cl_task.txt"))
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to delete cl_task.txt for writing");
    return false;
  }
  else if (logmodus)
    RexPrintfln((char *) "Task File removed");
  while (rtemp->next != NULL)
    rtemp = rtemp->next;
  while (rtemp->prev != NULL)
  {
    rtemp = rtemp->prev;
    delete rtemp->next;
    rtemp->next = NULL;
  }
  task_anzahl = 0;

  return true;
}

bool saveMqttTargetList()
{

  if (!mqttmembercnt)
    return false;

  char dumsel[20];
  int x = 0;
  if (logmodus)
    RexPrintfln((char *) "Open MQTTTARGETLIST File");
  // Open config file for writing.
  File configFile = LittleFS.open("/cl_mqtt.txt", "w");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open cl_mqtt.txt for writing");
    return false;
  }
  while (x < mqttmembercnt)
  {
    configFile.write((uint8_t *)&mqttliste[x], sizeof(mqtt_callbacklist));
    // configFile.write((uint8_t *) mqttliste[x].topic, strlen(mqttliste[x].topic));
    if (logmodus)
      RexPrintf((char *) "\r Save MQTTTask %d Len %d\n", ++x, sizeof(mqtt_callbacklist));
    x++;
  }

  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "MQTTLISTE Saved");
  return true;
}

bool loadMqttTargetList()
{

  if (!mqttmembercnt)
    return false;

  char dumsel[20];
  int x = 0;
  if (logmodus)
    RexPrintfln((char *) "Open MQTTTARGETLIST File");
  // Open config file for writing.
  File configFile = LittleFS.open("/cl_mqtt.txt", "r");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open cl_mqtt.txt for reading");
    return false;
  }

  while (x)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = configFile.readBytes((char *)&mqttliste[x], sizeof(mqtt_callbacklist));
    mqttmembercnt++;
  }
  configFile.close();

  if (logmodus)
    RexPrintfln((char *) "MQTTLISTE  read");
  return true;
}

bool loadTasks()
{
  char fb_buffer[64], recv;
  signed int x = 1;
  signed int recv_int;
  long t1, t2;
  _rtask *tasse, *rtemp;
  // open file for reading.

  task_anzahl = 0;
  File configFile = LittleFS.open("/cl_task.txt", "r");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open cl_task.txt.");
    return false;
  }
  else
    RexPrintfln((char *) "Open cl_task.txt.");
  delay(100);
  // task_list = new _rtask;
  rtemp = &task_list;
  // Read content from config file.
  while (x)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = configFile.readBytes((char *)rtemp, sizeof(_rtask));
    if (x > 1)
    {
      tasse = rtemp;
      rtemp->next = new _rtask;
      rtemp = rtemp->next;
      rtemp->prev = tasse;
      task_anzahl++;
      RexPrintf((char *) "RTemp %d Target :%d  Action: %d ", task_anzahl, tasse->target, tasse->action);
    }
  }
  configFile.close();
  if (logmodus)
    RexPrintf((char *) "\rRead %d Tasks", task_anzahl);
  loadMqttTargetList();
  return true;
}

bool saveTasks()
{
  _rtask *rtemp;

  char dumsel[80];
  int x = 0;
  mqttmembercnt = 0;
  task_set_sunrise_and_dawn();
  // dumtask();
  if (logmodus)
    RexPrintfln((char *) "Open Task File");
  // Open config file for writing.
  File configFile = LittleFS.open("/cl_task.txt", "w");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open cl_task.txt for writing");
    return false;
  }
  rtemp = &task_list;

  while (rtemp->next != NULL)
  {
    configFile.write((uint8_t *)rtemp, sizeof(_rtask));
    if (bitRead(rtemp->run_flag, TASK_IS_MQTT))
    {
      // RexPrintf((char *) "\r CNT:%d MQTT: %s \n",mqttmembercnt,mqtt_id2text(rtemp->target,&dumsel[0]));
      strcpy(mqttliste[mqttmembercnt].topic, mqtt_id2text(rtemp->target, &dumsel[0]));
      mqttliste[mqttmembercnt].id = rtemp->target;
      mqttmembercnt++;
    }
    rtemp = rtemp->next;
    if (logmodus)
      RexPrintf((char *) "\r Save Task %d Len %d\n", ++x, sizeof(_rtask));
  }
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Tasks saved");
  saveMqttTargetList();
  return true;
}

#else
bool saveTasks() { return false; }
bool loadTasks() { return false; }
bool removeTaskFile() { return false; }
#endif

// Handle Timer related Tasks
void task_clear_webalert()
{
  webalert_str = "<html> <h1>";
  task_web_alert = 0;
}

void task_add_webalert(String wmess)
{
  if (webalert_str.length() > 160)
    task_clear_webalert();
  webalert_str += wmess + " --- ";
  task_web_alert++;
}

// Execute TASK which are NON Timer TASKS
void task_exec(_rtask *rtemp)
{
  int xx;
#if (defined MAX_PORTEXPANDER)

  if (rtemp->target >= HW_KC868_A16_D3P0_ON && rtemp->target <= HW_KC868_A16_D4P7_OFF)
  {
    if (bitRead(rtemp->run_flag, TASK_IS_RUNNING))
    {
      // RexPrintf((char *) "Case MATCH in Switch:exec %d \n",rtemp->target);

      portexp_set(rtemp->target, rtemp->action);
      rex_http_response(rtemp->target, "");
      //         bitClear(rtemp->run_flag, TASK_IS_RUNNING);
      //        start_match = 0;
    }
  }
  else
#endif
    switch (rtemp->target)
    {

    case TASK_TARGET_DIMMER:
    {
    }
    break;

    case TASK_TARGET_RELAIS1:
      switch (rtemp->action)
      {
      case TASK_ACTION_SWITCH_ON:
        task_add_webalert("Relais1 switch ON");
        sw_relais1_onoff(1);
        break;
      case TASK_ACTION_SWITCH_OFF:
        task_add_webalert("Relais1 switch OFF");
        sw_relais1_onoff(0);
        break;
      default:
        break;
      }
      break;

    case TASK_TARGET_RELAIS2:
      switch (rtemp->action)
      {
      case TASK_ACTION_SWITCH_ON:
        task_add_webalert("Relais2 switch ON");
        sw_relais2_onoff(1);
        break;
      case TASK_ACTION_SWITCH_OFF:
        task_add_webalert("Relais2 switch OFF");
        sw_relais2_onoff(0);
        break;
      default:
        break;
      }
      break;
    case TASK_TARGET_RELAIS3:
      switch (rtemp->action)
      {
      case TASK_ACTION_SWITCH_ON:
        task_add_webalert("Relais1 switch ON");
        sw_relais3_onoff(1);
        break;
      case TASK_ACTION_SWITCH_OFF:
        task_add_webalert("Relais1 switch OFF");
        sw_relais3_onoff(0);
        break;
      default:
        break;
      }
      break;

    case TASK_TARGET_RELAIS4:
      switch (rtemp->action)
      {
      case TASK_ACTION_SWITCH_ON:
        sw_relais4_onoff(1);
        break;
      case TASK_ACTION_SWITCH_OFF:
        sw_relais4_onoff(0);
        break;
      default:
        break;
      }
      break;

    case TASK_TARGET_RELAIS1_1:
    case TASK_TARGET_RELAIS1_2:
    case TASK_TARGET_RELAIS1_3:
    case TASK_TARGET_RELAIS1_4:
    case TASK_TARGET_RELAIS1_5:
    case TASK_TARGET_RELAIS1_6:
    case TASK_TARGET_RELAIS1_7:
    case TASK_TARGET_RELAIS1_8:
    {
      int num = rtemp->target - TASK_TARGET_RELAIS1_1; // Relais number
      switch (rtemp->action)
      {
      case TASK_ACTION_SWITCH_ON:
        switch_relaisx8(num, ACTIVE_STATE);
        break;
      case TASK_ACTION_SWITCH_OFF:
        switch_relaisx8(num, INACTIVE_STATE);
        break;
      default:
        break;
      }
    }
    break;

      RexPrintf((char *) "\rTask EXEC Relaisx8");
    default:
      break;
    }
}

int is_in_time(_rtask *rtemp, int modi) // Modus 1 for skip time check, 0 normal check
{
  int ih = hours(), im = minutes(), isec = seconds();
  int start_match = 0;
  if (bitRead(rtemp->run_flag, TASK_IS_PAUSED))
    return 0;
  // if (logmodus) RexPrintf((char *) "\rCheck Time : %02d:%02d:%02d -> %02d:%02d:%02d ", ih, im, isec, rtemp->start_hour, rtemp->start_min, rtemp->start_sec);
  if ((rtemp->start_hour == ih && rtemp->start_min == im && rtemp->start_sec == isec && modi == 0) || modi == 1)
  {
    bitSet(rtemp->run_flag, TASK_IS_RUNNING);
    RexPrintf((char *) "IS In Time : Vor Switch %d\n", rtemp->target);
    if (logmodus)
      RexPrintf((char *) "\rCheck Time : %02d:%02d:%02d -> %02d:%02d:%02d ", ih, im, isec, rtemp->start_hour, rtemp->start_min, rtemp->start_sec);
    if (rtemp->target >= HW_KC868_A16_D3P0_ON && rtemp->target <= HW_KC868_A16_D4P7_OFF)
    {
      RexPrintf((char *) "Case MATCH in Switch:matched %d \n", rtemp->target);
      if (bitRead(rtemp->run_flag, TASK_IS_RUNNING))
      {
        task_exec(rtemp);
        bitClear(rtemp->run_flag, TASK_IS_RUNNING);
        //        start_match = 0;
      }
    }
    else
      switch (rtemp->target)
      {
      case TASK_TARGET_DIMMER:
        /*         if(!bitRead(rtemp->run_flag, TASK_IS_RUNNING))
                 {
                   if (rtemp->start_hour == ih && rtemp->start_min == im && rtemp->start_sec == isec) { bitSet(rtemp->run_flag, TASK_IS_RUNNING); }
                 }*/
        if (bitRead(rtemp->run_flag, TASK_IS_RUNNING))
        {
          if (rtemp->action != TASK_ACTION_SWITCH_OFF && rtemp->action != TASK_ACTION_SWITCH_ON)
          {
            if (logmodus)
              RexPrintf((char *) "\rMatch Dimmer");
            if (rtemp->action == TASK_ACTION_DIMM_UP)
              rtemp->value = IRF_OFF_V;
            else
              rtemp->value = IRF_ON_V;
            int dim_secs = ((rtemp->end_hour - rtemp->start_hour) * 3600) + ((rtemp->end_min - rtemp->start_min) * 60) + (rtemp->end_sec - rtemp->start_sec);
            if (logmodus)
              RexPrintf((char *) "\rDim_sec %d  ", dim_secs);
            rtemp->dim_step = 1024.0 / dim_secs;
            if (logmodus)
              RexPrintf((char *) "\rSet dimstep :%f   ", rtemp->dim_step);
            // task_add_webalert("Dimmer started ");
            start_match = 0;
          }
          if (rtemp->end_hour == ih && rtemp->end_min == im && rtemp->end_sec == isec)
          {
            bitClear(rtemp->run_flag, TASK_IS_RUNNING);
            if (rtemp->action == TASK_ACTION_DIMM_UP)
              rtemp->value = IRF_ON_V;
            else
              rtemp->value = IRF_OFF_V;
            // task_add_webalert("Dimmer stopped ");
          }
          dimmer(rtemp);
        }
        // if (bitRead(rtemp->run_flag, TASK_IS_RUNNING)) dimmer(rtemp);

        break;

      case TASK_TARGET_RELAIS1:
      case TASK_TARGET_RELAIS2:
      case TASK_TARGET_RELAIS3:
      case TASK_TARGET_RELAIS4:
      case TASK_TARGET_RELAIS1_1:
      case TASK_TARGET_RELAIS1_2:
      case TASK_TARGET_RELAIS1_3:
      case TASK_TARGET_RELAIS1_4:
      case TASK_TARGET_RELAIS1_5:
      case TASK_TARGET_RELAIS1_6:
      case TASK_TARGET_RELAIS1_7:
      case TASK_TARGET_RELAIS1_8:
        if (logmodus)
          RexPrintf((char *) "\rCheck Time Match Relais ");

        {
          if (bitRead(rtemp->run_flag, TASK_IS_RUNNING))
          {
            task_exec(rtemp);
            bitClear(rtemp->run_flag, TASK_IS_RUNNING);
            start_match = 0;
          }
        }
        break;
      default:
        break;
      }
  }
  return 0;
}

void switch_matched(_rtask *rtemp)
{
  if (bitRead(rtemp->run_flag, TASK_IS_PAUSED))
    return;
  bitSet(rtemp->run_flag, TASK_IS_RUNNING);

  if (rtemp->target >= HW_KC868_A16_D3P0_ON && rtemp->target <= HW_KC868_A16_D4P7_OFF)
  {
    //   RexPrintf((char *) "Case MATCH in Switch:matched %d \n",rtemp->target);
    if (bitRead(rtemp->run_flag, TASK_IS_RUNNING))
    {
      task_exec(rtemp);
      bitClear(rtemp->run_flag, TASK_IS_RUNNING);
      //        start_match = 0;
    }
  }
  else
    switch (rtemp->target)
    {
    case TASK_TARGET_RELAIS1:
    case TASK_TARGET_RELAIS2:
    case TASK_TARGET_RELAIS3:
    case TASK_TARGET_RELAIS4:
    case TASK_TARGET_RELAIS1_1:
    case TASK_TARGET_RELAIS1_2:
    case TASK_TARGET_RELAIS1_3:
    case TASK_TARGET_RELAIS1_4:
    case TASK_TARGET_RELAIS1_5:
    case TASK_TARGET_RELAIS1_6:
    case TASK_TARGET_RELAIS1_7:
    case TASK_TARGET_RELAIS1_8:
    {
      RexPrintf((char *) "Case MATCH in Switch:matched %d \n", rtemp->target);
      if (bitRead(rtemp->run_flag, TASK_IS_RUNNING))
      {
        task_exec(rtemp);
        bitClear(rtemp->run_flag, TASK_IS_RUNNING);
        //        start_match = 0;
      }
    }
    break;
    default:
      break;
    }
}

int dimmer(_rtask *rtemp)
{
  static float dimming = IRF_OFF_V;
  bool ismatched = false;
  int dimsel;

  if (rtemp->action == TASK_ACTION_SWITCH_OFF)
  {
    dimsel = IRF_OFF_V;
    bitClear(rtemp->run_flag, TASK_IS_RUNNING);
    ismatched = true;
  }
  else if (rtemp->action == TASK_ACTION_SWITCH_ON)
  {
    dimsel = IRF_ON_V;
    bitClear(rtemp->run_flag, TASK_IS_RUNNING);
    ismatched = true;
  }
  else if (rtemp->action == TASK_ACTION_DIMM_UP)
  {
    dimming -= rtemp->dim_step;
    dimsel = (int)dimming;
    if (dimsel <= IRF_ON_V)
    {
      dimsel = IRF_ON_V;
      bitClear(rtemp->run_flag, TASK_IS_RUNNING);
    }
    ismatched = true;
  }
  else if (rtemp->action == TASK_ACTION_DIMM_DOWN)
  {
    dimming += rtemp->dim_step;
    dimsel = (int)dimming;
    if (dimsel >= IRF_OFF_V)
    {
      dimsel = IRF_OFF_V;
      bitClear(rtemp->run_flag, TASK_IS_RUNNING);
    }
    ismatched = true;
  }
  else if (rtemp->action == TASK_ACTION_SET_VALUE)
  {
    dimsel = rtemp->value;
    bitClear(rtemp->run_flag, TASK_IS_RUNNING);
    ismatched = true;
  }
  if (ismatched)
  {
    rtemp->value = dimsel;

    if (logmodus)
      RexPrintf((char *) "\rDIM :%d - %d", rtemp->id, dimsel);
    analogWrite(CONFIG_IRF520_PIN, dimsel);
  }
  return 1;
}

_rtask *find_taskid(int taskid)
{
  _rtask *tasse, *rtemp = &task_list;

  int isfound = 0;
  if (taskid == 0)
    return rtemp;
  while (rtemp->next != NULL && !isfound)
  {
    if (rtemp->id == taskid)
      isfound = 1;
    else
      rtemp = rtemp->next;
  }
  if (isfound)
  {
    return rtemp;
  }
  if (logmodus)
    RexPrintf((char *) " TASKID not found   ");
  return NULL;
}

// Handle Timer related Tasks
int check_after_boot(_rtask *rtemp)
{
  int ih = hours(), im = minutes(), isec = seconds();
  int ihl = -1, iml = -1, mto;
  int start_match = 0;

  if (logmodus)
    RexPrintf((char *) "\rCheck TASKS after boot\n");
  /*  if(rtemp->trigger == TASK_TRIGGER_TIMER_INTERVALL)
    {
        if(rtemp->start_hour + rtemp->end_hour == ih && rtemp->start_min + rtemp->end_min== im && rtemp->start_sec + rtemp->end_sec == isec){ bitSet(rtemp->run_flag,TASK_IS_RUNNING); start_match=1; }

    }*/
  while (++ihl <= ih)
  {
    if (logmodus)
      RexPrintf((char *) "\rCheck hour :%d ", ihl);
    if (rtemp->start_hour == ihl)
    {
      if (ihl != ih)
        mto = 59;
      else
        mto = im;
      while (++iml <= mto)
      {
        if (rtemp->start_min == iml)
        {
          bitSet(rtemp->run_flag, TASK_IS_RUNNING);
          if (logmodus)
            RexPrintf((char *) "\nMatch found");
          switch_matched(rtemp);
          if (logmodus)
            RexPrintf((char *) "in Minute %d ", iml);
          return 1;
        }
      }
      delay(0);
    }
    iml = -1;
  }
  return 0;
}

int new_task(_rtask *rtempo, int taskid)
{
  _rtask *rtemp = new _rtask;
  rtemp->next = rtempo->next;
  rtemp->prev = rtempo;
  rtempo->next = rtemp;
  rtemp->id = task_anzahl++;
  bitSet(rtemp->run_flag, TASK_IS_PAUSED);
  return rtemp->id;
}

void task_set_runflags(_rtask *rtempo, byte tflag)
{
  bitSet(rtempo->run_flag, tflag);
}

int delete_task(int taskid)
{
  _rtask *tasse, *rtemp;

  int isfound = 0;
  if (logmodus)
    RexPrintf((char *) "\r Delete Task %d \n", taskid);
  if (taskid <= 0)
    return 0;
  tasse = find_taskid(taskid);
  rtemp = tasse;
  if (rtemp == NULL)
  {
    if (logmodus)
      RexPrintf((char *) "\nTASk  NULL");
    return 0;
  }
  else
  {
    if (rtemp->id == 0)
    {
      //     if(logmodus) RexPrintf((char *) "\nTask_list MActh");
      return 0;
    }
    if (rtemp->next == NULL)
    {
      if (rtemp->prev != NULL)
        rtemp->prev->next = NULL;
      //      if(logmodus) RexPrintf((char *) "\n No Next");
    }
    else
    {
      if (rtemp->prev != NULL)
        rtemp->prev->next = rtemp->next;
      rtemp->next->prev = rtemp->prev;
      //      if(logmodus) RexPrintf((char *) "\n Middle");
    }
    if (logmodus)
      RexPrintf((char *) "\r Deleted Task %d \n", taskid);
    if (task_anzahl)
      task_anzahl--;
    delete (tasse);
  }
  return 1;
}

void check_mqtt_task(_rtask *rtemp)
{
  char dumsel2[80];
  char dumsel[92];

  if (mqttmembercnt)
  {
    sprintf(dumsel, "REXAPPS/remote/%s", mqtt_id2text(rtemp->target, dumsel2));
  }
}

int task_machine()
{
  _rtask *rtemp = &task_list;

  int xx = 1, xx1, yy1;
  while (xx)
  {
    //   if(logmodus) RexPrintf((char *) "\r Check %d Trigger %d",rtemp->id,rtemp->trigger);
    if (!bitRead(rtemp->run_flag, TASK_IS_PAUSED))
    {
#if (defined MAX_PORTEXPANDER)
      if (rtemp->trigger >= HW_KC868_A16_D1P0_ON && rtemp->trigger <= HW_KC868_A16_D2P7_ON)
      {
        yy1 = (rtemp->trigger - HW_KC868_A16_D1P0_ON);
        if (yy1)
          yy1 = yy1 / 8;
        xx1 = (rtemp->trigger - HW_KC868_A16_D1P0_ON) - (yy1 * 8);
        // RexPrintf((char *) "Read Data  from PCF %d Port %d\n",yy1,xx1);

        if (bitRead(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON)) // ON
        {
          switch_matched(rtemp);
        }
      }
      else if (rtemp->trigger >= HW_KC868_A16_D1P0_OFF && rtemp->trigger <= HW_KC868_A16_D2P7_OFF)
      {
        //  RexPrintf((char *) "PCT TASK ");
        yy1 = (rtemp->trigger - HW_KC868_A16_D1P0_OFF);
        if (yy1)
          yy1 = yy1 / 8;
        xx1 = (rtemp->trigger - HW_KC868_A16_D1P0_OFF) - (yy1 * 8);
        // RexPrintf((char *) "Read Data from PCF %d Port %d\n",yy1,xx1);

        if (!bitRead(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON)) // OFF
        {
          switch_matched(rtemp);
        }
      }
      else
#endif
      if (rtemp->trigger >= TASK_TRIGGER_FEUCHTE_PLUS1 && rtemp->trigger <= TASK_TRIGGER_FEUCHTE_PLUS8)
      {
        int k = rtemp->trigger - TASK_TRIGGER_FEUCHTE_PLUS1;
        if (analog_printables[k] <= rtemp->value)
        {
          task_exec(rtemp);
        }
      }
     else if (rtemp->trigger >= TASK_TRIGGER_FEUCHTE_MINUS1 && rtemp->trigger <= TASK_TRIGGER_FEUCHTE_MINUS8)
      {
        int k = rtemp->trigger - TASK_TRIGGER_FEUCHTE_MINUS1;
        if (analog_printables[k] >= rtemp->value)
        {
          task_exec(rtemp);
        }
      }
      else
        switch (rtemp->trigger)
        {

        case TASK_TRIGGER_TIMER_INTERVALL:
          break;

        case TASK_TRIGGER_TIMER:
          is_in_time(rtemp, 0);
          break;
        case TASK_TRIGGER_SUNRISE:
          is_in_time(rtemp, 0);
          break;
        case TASK_TRIGGER_SUNSET:
          is_in_time(rtemp, 0);
          break;
        case TASK_TRIGGER_TEMP_ON:
          if (temp_on > onewirepool[1].messwert)
          {
            if (power_is_ok)
              is_in_time(rtemp, 1);
          }
          break;
        case TASK_TRIGGER_TEMP_OFF:
          if (temp_off <= onewirepool[1].messwert || !power_is_ok)
            is_in_time(rtemp, 1);
          break;
        case TASK_TRIGGER_MQTT:
          check_mqtt_task(rtemp);
          break;
        case TASK_TRIGGER_VALUE_MAX:
          if (rtemp->value > rtemp->dim_step)
            break;
        case TASK_TRIGGER_VALUE_MIN:
          break;

        case TASK_TRIGGER_FEUCHTE_PLUS1:
        {
          I2C_read_client(TARGET_I2C_RELAISx8);
          if (feuchte.sensor[0].messwert <= rtemp->value)
          {
            if (logmodus)
              RexPrintf((char *) "\r MESSWERT erreicht oder unterschritten");
            task_exec(rtemp);
          }
        }
        break;

        default:
          break;
        }
    }
    if (rtemp->next != NULL)
      rtemp = rtemp->next;
    else
      xx = 0;
  }
  return rtemp->id;
}

void task_set_sunrise_and_dawn() // Run once at 0 oclock
{
  _rtask *rtemp = &task_list;

  int xx = 1;
  while (xx)
  {
    //  if(logmodus) RexPrintf((char *) "\r Check %d Trigger %d",rtemp->id,rtemp->trigger);
    switch (rtemp->trigger)
    {
    case TASK_TRIGGER_SUNRISE:
      rtemp->start_hour = myhome.bhour(Sunrise) - 1;
      rtemp->start_min = myhome.bmin(Sunrise);
      break;
    case TASK_TRIGGER_SUNSET:
      rtemp->start_hour = myhome.bhour(Sunset);
      rtemp->start_min = myhome.bmin(Sunset);
      break;
    default:
      break;
    }
    if (rtemp->next != NULL)
      rtemp = rtemp->next;
    else
      xx = 0;
  }
}

int check_bootup_task_machine()
{
  _rtask *rtemp = &task_list;
  int xx = 1;
  while (xx)
  {
    if (logmodus)
      RexPrintf((char *) "\r Check %d Trigger %d", rtemp->id, rtemp->trigger);
    if (!bitRead(rtemp->run_flag, TASK_IS_PAUSED))
      switch (rtemp->trigger)
      {

      case TASK_TRIGGER_TIMER:
        check_after_boot(rtemp);
        RexPrintf((char *) "Timer Trigger");
        break;
      case TASK_TRIGGER_SUNRISE:
        check_after_boot(rtemp);
        break;
      case TASK_TRIGGER_SUNSET:
        check_after_boot(rtemp);
        break;

      default:
        break;
      }
    if (rtemp->next != NULL)
      rtemp = rtemp->next;
    else
      xx = 0;
  }
  return rtemp->id;
}

uint16_t atoiext(char *istring)
{
  char buff[8];
  int goon = 1, x = 0;
  while (goon)
  {
    if (istring[x] >= 48 && istring[x] <= 57)
    {
      buff[x] = istring[x];
      x++;
      buff[x] = 0;
    }
    else
      goon = 0;
    if (x == 7)
      goon = 0;
  }
  return atoi(buff);
}

void task_set_action(_rtask *rtemp, char *istring)
{
  rtemp->action = atoi(istring);
  if (logmodus)
    RexPrintf((char *) "\rSet Action %d\n", rtemp->action);
}

void task_set_value(_rtask *rtemp, char *istring)
{
  rtemp->value = atoi(istring);
  if (logmodus)
    RexPrintf((char *) "\rSet Value %d\n", rtemp->value);
}

void task_set_trigger(_rtask *rtemp, char *istring)
{
  rtemp->trigger = atoi(istring);
  if (logmodus)
    RexPrintf((char *) "\rSet String: %s to Trigger %05d\n", istring, rtemp->trigger);
}

void task_set_target(_rtask *rtemp, char *istring)
{
  rtemp->target = atoi(istring);
  if (logmodus)
    RexPrintf((char *) "\rSet String: %s to Target %05d\n", istring, rtemp->target);
}

void task_set_endtime(_rtask *rtemp, char *istring) // No syntax check
{
  char ch1[3], ch2[3], ch3[3];
  ch1[0] = istring[0];
  ch1[1] = istring[1];
  ch1[2] = 0;
  ch2[0] = istring[3];
  ch2[1] = istring[4];
  ch2[2] = 0;
  ch3[0] = istring[6];
  ch3[1] = istring[7];
  ch3[2] = 0;
  rtemp->end_hour = atoi(ch1);
  rtemp->end_min = atoi(ch2);
  rtemp->end_sec = atoi(ch3);
  if (logmodus)
    RexPrintf((char *) "\rSet End Tasktime %02d:%02d:%02d\n", rtemp->end_hour, rtemp->end_min, rtemp->end_sec);
}

void task_set_starttime(_rtask *rtemp, char *istring) // No syntax check
{
  char ch1[3], ch2[3], ch3[3];
  int x = 0;
  ch1[0] = istring[x + 0];
  ch1[1] = istring[x + 1];
  ch1[2] = 0;
  ch2[0] = istring[x + 3];
  ch2[1] = istring[x + 4];
  ch2[2] = 0;
  ch3[0] = istring[x + 6];
  ch3[1] = istring[x + 7];
  ch3[2] = 0;
  rtemp->start_hour = atoi(ch1);
  rtemp->start_min = atoi(ch2);
  rtemp->start_sec = atoi(ch3);
  if (logmodus)
    RexPrintf((char *) "\rSet Start Tasktime %02d:%02d:%02d\n", rtemp->start_hour, rtemp->start_min, rtemp->start_sec);
  if (logmodus)
    RexPrintf((char *) "\rSet Start Tasktime IString %s", istring);
}

void dumtask()
{
  _rtask *rtemp;
  rtemp = &task_list;
  rtemp->next = new _rtask;
  rtemp->start_hour = 0;
  rtemp->start_min = 0;
  rtemp->start_sec = 0;
  rtemp->end_hour = 23;
  rtemp->end_min = 59;
  rtemp->end_sec = 59;
}
#endif
