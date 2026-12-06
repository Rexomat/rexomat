#include "rex.h"
#if HAS_IR == 1
#include "rexevents.h"
#include <IrReceiver.h>
// global constants
const uint16_t ir_pwm_frequency = 38000; // ir signal sends at 38kHz
const uint8_t ir_pwm_channel = 0;        // first pwm channel for ir signal
const uint32_t ir_read_timeout = 250000; // max duration is 0.2 sec

// global variables
// Preferences prefs;                            // access to non volatile storage (NVS)

ir_Data rem_data[IR_CHANNEL_CNT];

/* read_ir_data ---------------------------------------------------------------------------
Reads a sequence of ir data via the IR receiver. Captures the start- and stop time points
of each burst and stores them to the array ir_data[]. Data reading continues until either
the data storage is exceeded or reading timeout is reached. Flashes the corresponding led
during the reading process.
Input:    channel number
Output:   array ir_data -> ir data points
          int *ir_data_len -> number of data points stored in the array
*/

// long esp_timer_get_time() {return millis();}

void read_ir_data(ir_Data *dattel)
{
  long start_time;
  uint32_t time_stamp;
  bool edge = true; // false for falling edge, true for rising edge

  dattel->didis_cnt = 0; // reset array index
  while (digitalRead(ir_recv_port) == HIGH)
    ;                                // wait for falling edge
  start_time = esp_timer_get_time(); // capture start time
  do
  {
    time_stamp = (uint32_t)(esp_timer_get_time() - start_time); // refresh time stamp
    if (edge)
    {
      if (digitalRead(ir_recv_port) == HIGH)
      {                                                // waiting for rising edge
        dattel->didis[dattel->didis_cnt] = time_stamp; // capture time stamp
        ++dattel->didis_cnt;
        edge = false; // switch to falling edge
      };
    }
    else
    {
      if (digitalRead(ir_recv_port) == LOW)
      {                                                // waiting for falling edge
        dattel->didis[dattel->didis_cnt] = time_stamp; // capture time stamp
        ++dattel->didis_cnt;
        edge = true; // switch to rising edge
      };
    };
  } while ((time_stamp < ir_read_timeout) && (dattel->didis_cnt < IR_DATA_PER_SET));
}

/* play_ir_data ---------------------------------------------------------------------------
Plays an IR data sequence
Input:  array ir_data -> holds the start- and stop time points for the bursts
        int ir_data_len -> number of data points in the array
*/
void play_ir_data(ir_Data *dattel)
{
  long start_time;
  uint32_t time_stamp;
  bool edge = true; // true for active, false for pause
  int i = 0;

  if (dattel->didis_cnt == 0)
    return; // if data set is empty, then nothing to do

  start_time = esp_timer_get_time(); // capture start time
  ledcWrite(ir_pwm_channel, 128);    // activate IR transmitter
  do
  {
    time_stamp = esp_timer_get_time() - start_time;
    if (time_stamp >= dattel->didis[i])
    {
      if (edge)
      {
        ledcWrite(ir_pwm_channel, 0); // stop IR transmitter
        edge = false;
      }
      else
      {
        ledcWrite(ir_pwm_channel, 128); // activate IR transmitter
        edge = true;
      };
      ++i;
    }
  } while (i < dattel->didis_cnt);
  ledcWrite(ir_pwm_channel, 0); // ensure that IR transmitter is stopped
}

/* print_ir_data ---------------------------------------------------------------------------
Prints ir data to the serial monitor, for control purpose only
*/

void print_ir_data(ir_Data *dattel)
{
  int line_cnt = 0;

  RexPrintfln((char *) "");
  RexPrintf((char *) "  IR data (");
  RexPrintf(dattel->didis_cnt);
  RexPrintfln((char *) "):");
  for (int i = 0; i < dattel->didis_cnt; ++i)
  {
    RexPrintf(dattel->didis[i]);
    if (i < dattel->didis_cnt - 1)
      RexPrintf((char *) ", ");
    ++line_cnt;
    if (line_cnt > 10)
    {
      RexPrintfln((char *) "");
      line_cnt = 0;
    }
  }
  RexPrintfln((char *) "");
}

/* -------------------------------------------------------------------------------------*/
void learn_sequence(int keynr)
{
  char ir_len_str[10] = "ir_len_0", ir_data_str[10] = "ir_data_0";
  if (keynr < IR_CHANNEL_CNT)
  {
    read_ir_data(&rem_data[keynr]);
    print_ir_data(&rem_data[keynr]);
  };
}

bool load_IR()
{
  return load_IR("/remote.cfg");
} // loadInfo

bool load_IR(char *dumsel)
{
  char fb_buffer[64], recv;
  signed int x = 1, y = 0;
  signed int recv_int;
  File configFile = LittleFS.open(dumsel, "r");
  if (!configFile)
  {
    if (logmodus)
      RexPrintf((char *) "Failed to open %s", dumsel);
    return false;
  }
  int goon = 1, xi = 0;
  if (logmodus)
    RexPrintf((char *) "\rOpen %s", dumsel);

  while (goon && xi < IR_CHANNEL_CNT)
  {
    goon = configFile.readBytes((char *)&rem_data[xi], sizeof(ir_Data));
    if (goon)
      print_ir_data(&rem_data[xi]);
    xi++;
  }
  configFile.close();
  if (logmodus)
    RexPrintf((char *) "Open %s", dumsel);
  return true;
} // loadInfo

bool save_IR()
{
  return save_IR("/remote.cfg");
} // saveConfig

bool save_IR(char *dumsel)
{
  File configFile = LittleFS.open(dumsel, "wb");

  if (!configFile)
  {
    if (logmodus)
      RexPrintf((char *) "Failed to open %s for writing", dumsel);
    return false;
  }
  int goon = 1, xi = 0;
  while (goon && xi < IR_CHANNEL_CNT)
  {
    goon = configFile.write((const uint8_t *)&rem_data[xi], sizeof(ir_Data));
    xi++;
  }
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "IR Config saved");
  return true;
} // saveConfig

/* -------------------------------------------------------------------------------------*/
void ir_init()
{
  char ir_len_str[10] = "ir_len_0", ir_data_str[10] = "ir_data_0";

  RexPrintfln((char *) "");

  // set pin modes
  load_IR();
  pinMode(ir_recv_port, INPUT);

  // setup PWM for IR transmitter
  ledcSetup(ir_pwm_channel, ir_pwm_frequency, 8); // pwm runs with 8 bit resolution
#if defined(ESP32)
  ledcAttachPin(ir_send_port, ir_pwm_channel);
#endif
  ledcWrite(ir_pwm_channel, 0); // switch off the IR transmitter, for now
}

/* -------------------------------------------------------------------------------------*/
void ir_programm()
{
  for (int y = 0; y < IR_CHANNEL_CNT; y++)
  {
    RexPrintf((char *) "\rStarte Programmierung von Button %d", y + 1);
    rex_htmlmess("Starte Button " + String(y + 1));
    learn_sequence(y);
  }
  save_IR();
  rex_htmlmess("FInish, settings saved");
}

void ir_programm(int eventid)
{
  int btn = ir_event - IR_BUTTONS;
  if (btn >= IR_CHANNEL_CNT)
    return;
  rex_htmlmess("Starte Button " + String(btn));
  RexPrintf((char *) "\rStarte Programmierung von Button %d", btn + 1);
  //  save_IR();
  learn_sequence(btn);
  rex_htmlmess("FInish, press save to store settings");
}

void ir_buttons_event(int eventid)
{
  int btn = eventid - IR_BUTTONS;
  //    myIRsend(myIR.ircode,eventid-IR_BUTTONS);
  if (btn < IR_CHANNEL_CNT)
    play_ir_data(&rem_data[btn]);
  ir_event = eventid;
}

void ir_button_rename(int eventid, char *mess)
{
  int btn = ir_event - IR_BUTTONS;
  RexPrintf((char *) "\rUmbenenen %d = Button %d-> Name :%s", eventid, btn, mess);
  //    myIRsend(myIR.ircode,eventid-IR_BUTTONS);
  if (btn < IR_CHANNEL_CNT)
    strncpy(rem_data[btn].keyname, mess, 12);
  //    save_IR();
}

#endif
