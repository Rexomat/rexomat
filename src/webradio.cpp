

#include "rex.h"

#if BUILD_SYS == SYS_WEBRADIO || BUILD_SYS == SYS_P4_DEV || BUILD_SYS == SYS_ESP32p4MipiLCD

#if BUILD_SYS == SYS_P4_DEV || BUILD_SYS == SYS_ESP32p4MipiLCD 
#define BSP_I2S_SCLK (GPIO_NUM_12)
#define BSP_I2S_MCLK (GPIO_NUM_13)
#define BSP_I2S_LCLK (GPIO_NUM_10)
#define BSP_I2S_DOUT (GPIO_NUM_9)
#define BSP_I2S_DSIN (GPIO_NUM_11)
#define BSP_I2C_SCL (GPIO_NUM_8)
#define BSP_I2C_SDA (GPIO_NUM_7)

#include "Arduino.h"
#include "Audio.h"
#include "WiFi.h"
#include "es8311.h"
#include "Wire.h"
#if BUILD_SYS == SYS_P4_DEV  
// Pins: Waveshare ESP32-P4-Module-DEV-KIT and ESP32-P4-NANO High-performance Development Board
#define I2S_DOUT BSP_I2S_DOUT // DSDIN pin(es8311)
#define I2S_BCLK BSP_I2S_SCLK // SCLK
#define I2S_MCLK BSP_I2S_MCLK
#define I2S_LRC BSP_I2S_LCLK // LRCK
#define I2C_SCL BSP_I2C_SCL
#define I2C_SDA BSP_I2C_SDA
#define PA_ENABLE 53
#elif BUILD_SYS == SYS_ESP32p4MipiLCD 
#define I2S_DOUT BSP_I2S_DOUT // DSDIN pin(es8311)
#define I2S_BCLK BSP_I2S_SCLK // SCLK
#define I2S_MCLK BSP_I2S_MCLK
#define I2S_LRC BSP_I2S_LCLK // LRCK
#define I2C_SCL BSP_I2C_SCL
#define I2C_SDA BSP_I2C_SDA
#define PA_ENABLE 20

#endif
#define BSP_POWER_AMP_IO PA_ENABLE




ES8311 es;
#define AUDIO_DEVICE es
#if BUILD_SYS == SYS_WEBRADIO || BUILD_SYS == SYS_P4_DEV 
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels
#define OLED_RESET -1    // Reset pin # (or -1 if sharing Arduino reset pin)

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
#endif
#else

#include "Audio.h"
#include "AC101/AC101V2.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels
#define OLED_RESET -1    // Reset pin # (or -1 if sharing Arduino reset pin)

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// SPI GPIOs
#define SD_CS 13
#define SPI_MOSI 15
#define SPI_MISO 2
#define SPI_SCK 14

// I2S GPIOs          die Pinnamen beziehen sich auf den AC101
#define I2S_DSIN 25
#define I2S_BCLK 27
#define I2S_LRC 26
#define I2S_MCLK 0
#define I2S_DOUT 35

// I2C GPIOs
#define IIC_CLK 32
#define IIC_DATA 33

// Tasten
// #define BUTTON_2_PIN 13                        // shared mit SPI_CS
#define BUTTON_1_PIN 36
#define BUTTON_2_PIN 13
#define BUTTON_3_PIN 19
#define BUTTON_4_PIN 23
#define BUTTON_5_PIN 18 // Stop
#define BUTTON_6_PIN 5  // Play
// Verstärker enable
#define GPIO_PA_EN 21
// DIP-Schalter: 1-OFF, 2-ON, 3-ON, 4-OFF, 5-OFF  für ESP32 AudioKit A1S
static AC101 ac;
#define AUDIO_DEVICE ac
#endif

int volume = 7;
int es_volume = 55;
Audio audio(I2S_NUM_0);
int audio_input_mode = AUDIO_WEBRADIO;
char last_webradio[80];
File root_fs;
int sdcard_exist = 1;
char laststation[64];

char ID3_TAG[64];
// #####################################################################

void audio_next_song_from_sd();

void radio_setup()
{
  // Serial.begin(115200);
  RexPrintfln((char *) "\r\nReset");
  RexPrintf((char *) "Free mem=%d\n", ESP.getFreeHeap());

  RexPrintf((char *) "Connect to Audio codec... ");
#if BUILD_SYS == SYS_P4_DEV  || BUILD_SYS == SYS_ESP32p4MipiLCD  || BUILD_SYS == SYS_WT99P4C5_C5

  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT, I2S_MCLK);
  audio.setVolume(volume); // default 0...21
  pinMode(PA_ENABLE, OUTPUT);
  digitalWrite(PA_ENABLE, HIGH);

  if (!es.begin(I2C_SDA, I2C_SCL, 400000,I2C_NUM_0))
    log_e("ES8311 begin failed");
  es.setVolume(es_volume);
  
#else
  while (!ac.begin(IIC_DATA, IIC_CLK))
  {
    RexPrintf((char *) "AC101 Failed!\n");
    delay(1000);
  }
  RexPrintfln((char *) "done!");
  ac.SetVolumeSpeaker(volume);
  ac.SetVolumeHeadphone(volume);
  volume = 8;
  // Buttons
  pinMode(BUTTON_1_PIN, INPUT_PULLUP);
  // pinMode(BUTTON_2_PIN, INPUT);
  pinMode(BUTTON_3_PIN, INPUT_PULLUP);
  pinMode(BUTTON_4_PIN, INPUT_PULLUP);
  pinMode(BUTTON_5_PIN, INPUT_PULLUP);
  pinMode(BUTTON_6_PIN, INPUT_PULLUP);

  //   digitalWrite(GPIO_PA_EN, HIGH); // Wird nicht gebraucht , PIN 21 für I2C frei
  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DSIN);
#endif
  RexPrintf((char *) "Audio OK\n");
  audio.setVolume(volume); // 0...21
#if eTFT_DEVICE == eSSD1306

  Wire.begin(oled_sda, oled_scl); // Set SDA/SCL PORTS exclusive

  if (!display.begin(0x3C))
  { // Address 0x3C for 128x32
    RexPrintfln(F("SSD1306 allocation failed"));
    // for(;;); // Don't proceed, loop forever
  }
  display.clearDisplay();
  display.display();
  // delay(2000); // Pause for 2 seconds

  // Clear the buffer
  display.setTextSize(0); // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
#endif
  // audio.connecttospeech("Press Start button","de");
  audio_next_song_from_sd();
  // audio.connecttoSD("/11-RED~1.MP3");
  //  audio.connecttohost("http://mp3channels.webradio.antenne.de:80/oldies-but-goldies");
  //   audio.connecttohost("http://dg-rbb-http-dus-dtag-cdn.cast.addradio.de/rbb/antennebrandenburg/live/mp3/128/stream.mp3");
  //   audio.connecttospeech("Wenn die Hunde schlafen, kann der Wolf gut Schafe stehlen.", "de");
}

//-----------------------------------------------------------------------
int id3_updt = 0;
int audio_is_stopped = 0;

void tft_loopo()
{
  char dumsel[12];
  static long steppi = 0;

#if eTFT_DEVICE == eSSD1306
  if (millis() > (steppi + 1000)) // 1 Sec
  {
    // display.startscrollleft(1, 2);
    if (id3_updt >= 1)
    {

      if (audio_is_stopped == 0)
      {
        display.clearDisplay();
        display.stopscroll();
        display.setCursor(0, 0);
        display.print(laststation);
        display.setCursor(0, 8);
        display.print(ID3_TAG);
        display.setCursor(0, 24);
        sprintf(dumsel, "Out:%.2f", intern_temp);
        display.print(dumsel);
        ;
        display.display();
        delay(10);
        display.startscrollleft(0, 0);
      }
      else
      {
        display.stopscroll();
        display.clearDisplay();
        display.setCursor(0, 24);
        sprintf(dumsel, "Out:%.2f", extern_temp);
        display.print(dumsel);
        ;

        display.display();
      }
    }
    if (audio_is_stopped == 1)
    {
      display.stopscroll();
      display.clearDisplay();
      display.setCursor(0, 24);
      sprintf(dumsel, "Out:%.2f", extern_temp);
      display.print(dumsel);
      ;

      display.display();
    }
    steppi = millis();
    id3_updt = 0;
  }
#endif
}
int last_played = 0;
long buttondelay = 0;

#define WEBRADIOS 40
const char Radiolist[][100] PROGMEM = {"http://wdr-1live-live.icecast.wdr.de/wdr/1live/live/mp3/128/stream.mp3",
                                       "http://stream.antenne.de/antenne",
                                       "http://swr-swr3-live.cast.addradio.de/swr/swr3/live/mp3/128/stream.mp3",
                                       "http://st01.dlf.de/dlf/01/128/mp3/stream.mp3",
                                       "http://ndr-ndr2-live.cast.addradio.de/ndr/ndr2/live/mp3/128/stream.mp3",
                                       "http://streams.br.de/bayern3_2.m3u",
                                       "http://hr-hr3-live.cast.addradio.de/hr/hr3/live/mp3/128/stream.mp3",
                                       "http://streams.ffh.de/ffh/mp3/hqlivestream.m3u",
                                       "http://mdr-284320-0.cast.addradio.de/mdr/284320/0/mp3/high/stream.mp3",
                                       "http://streams.radiobob.de/bob-live/mp3-192/stream.mp3",
                                       "http://stream.sunshine-live.de/live/mp3-192/stream.mp3",
                                       "http://stream.rockantenne.de/rockantenne-live/mp3-192/stream.mp3",
                                       "http://stream.klassikradio.de/live/mp3-192/stream.mp3",
                                       "http://streams.planetradio.de/planetradio/mp3/hqlivestream.m3u",
                                       "http://streams.bigfm.de/bigfm/mp3/hqlivestream.m3u",
                                       "http://stream.jam.fm/jamfm-live/mp3-192/stream.mp3",
                                       "http://stream.kissfm.de/kissfm-live/mp3-192/stream.mp3",
                                       "http://stream.radiopaloma.de/paloma/mp3-192/stream.mp3",
                                       "http://listen.technobase.fm/dsl.mp3",
                                       "http://streams.egofm.de/egoFM/mp3-192/stream.mp3",
                                       "http://mp3.topfm.c.nmdn.net/ps-topfm/livestream.mp3",
                                       "http://channels.webradio.antenne.de/top-40",
                                       "http://mp3channels.webradio.antenne.de:80/oldies-but-goldies",
                                       "http://mp3channels.webradio.antenne.de/90er-hits",
                                       "http://mp3channels.webradio.antenne.de/black-beatz",
                                       "http://mp3channels.webradio.antenne.de/rockantenne",
                                       "https://stream.antenne.de/2010er-hits/stream/mp3",
                                       "https://stream.antenne.de/antenne-bayern-80er-disco-hits/stream/mp3",
                                       "https://stream.antenne.de/80er-kulthits/stream/mp3",
                                       "https://stream.antenne.de/antenne-bayern-80er-rock/stream/mp3",
                                       "https://stream.antenne.de/antenne-nrw/stream/mp3",
                                       "https://stream.antenne.de/classic-rock-live/stream/mp3",
                                       "https://stream.antenne.de/greatest-hits/stream/mp3",
                                       "http://streams.bigfm.de/bigfm-dance-128-aac?usid=0-0-H-A-D-30",
                                       "https://stream.antenne.de/antenne/stream/mp3",
                                       "http://blackbeats.fm/listen.m3u",
                                       "http://sunshinelive.hoerradar.de/sunshinelive-90er-mp3-hq",
                                       "http://wdr-wdr2-live.icecast.wdr.de/wdr/wdr2/live/mp3/128/stream.mp3",
                                       "http://wdr-wdr4-live.icecast.wdr.de/wdr/wdr4/live/mp3/128/stream.mp3",
                                       "http://wdr-wdr5-live.icecast.wdr.de/wdr/wdr5/live/mp3/128/stream.mp3"};

int active_webradio_station = 0;

void audio_web_radio()
{
#if eTFT_DEVICE == eSSD1306
  display.clearDisplay();
  display.display();
#endif
  delay(100);

  sprintf_P(last_webradio, "%S", Radiolist[active_webradio_station]);
  audio.connecttohost(last_webradio);
  id3_updt++;
}

void audio_next_audio_web_radio()
{
  if (active_webradio_station >= (WEBRADIOS - 1))
    active_webradio_station = 0;
  else
    active_webradio_station++;
  audio.stopSong();
  sprintf_P(last_webradio, "%S", Radiolist[active_webradio_station]);
  //audio.connecttospeech("Now playing ", "de");
  //audio.connecttospeech(last_webradio, "de");
  audio.connecttohost(last_webradio);
#if (USE_LVGL)  
  rex_lvgl_nowplaying(last_webradio);
#endif
  id3_updt++;
}

void audio_last_audio_web_radio()
{
  if (active_webradio_station < 1)
    active_webradio_station = WEBRADIOS - 1;
  else
    active_webradio_station--;
  audio.stopSong();
  sprintf_P(last_webradio, "%S", Radiolist[active_webradio_station]);
  audio.connecttohost(last_webradio);
#if (USE_LVGL)    
  rex_lvgl_nowplaying(last_webradio);  
#endif
  id3_updt++;
}

void webradio_seturl(char *url)
{
  audio.stopSong();
  sprintf_P(last_webradio, "%S", url);
  audio.connecttohost(last_webradio);
  id3_updt++;
}

int resume_flag = 0;

void audio_stop()
{
  audio.stopSong();
#if (USE_LVGL)    
  rex_lvgl_nowplaying("");
#endif  
  audio_is_stopped=1;
}

void audio_DEV_setvolume(int value)
{
  es.setVolume(value);
}

void audio_PA_setvolume(int value)
{
  audio.setVolume(value);
}

void audio_next_song_from_sd()
{
  // static int last_played=0;
  int suchme = 1;
  int sucher = 0;

  root_fs = SD_DUMMY.open("/");
  while (suchme)
  {
    File entry = root_fs.openNextFile();
    if (!entry)
    {
      // no more files
      last_played = 0;
      break;
    }
    sucher++;
    if (strstr(entry.name(), ".MP3") || strstr(entry.name(), ".mp3"))
    {
      if ((sucher == last_played && resume_flag == 1) || sucher > last_played)
      {
        resume_flag = 0;
        RexPrintf((char *) "\r Now Playing : %s", entry.name());
        // audio.connecttospeech("Now playing ","de"); audio.connecttospeech(entry.name(),"de"); delay(1000);
        strncpy(laststation, entry.path(), 63);
        RexPrintf((char *) "\r Now Playing : %s", laststation);
#if (USE_LVGL)          
          rex_lvgl_nowplaying(laststation);
#endif          
        // DesktopSendTextToRemote(10,10,380,20,1,REM_YELLOW,laststation);
        entry.close();
        audio.connecttoFS(SD_DUMMY, laststation);
#if eTFT_DEVICE == eSSD1306
        //    display.stopscroll();
        // delay(1000);
        /*display.clearDisplay();
        display.setCursor(10, 0);
        display.println(entry.name());
        display.display();
        delay(100);*/
#endif
        id3_updt++;
        strcpy(ID3_TAG, "");
        last_played = sucher;
        suchme = 0;
      }
      entry.close();
    }
    /* if (entry.isDirectory()) {
     RexPrintfln((char *) "/");
     printDirectory(entry, numTabs + 1);
    } else {
     // files have sizes, directories do not
     RexPrintf((char *) "\t\t");
     RexPrintfln(entry.size(), DEC);
    }
  */
    entry.close();
  }
  // SD.end();
}

void audio_PA_mute()
{
  static int oldvol = 0;
  if (oldvol == 0)
  {
    oldvol = volume;
    audio.setVolume(0);
  }
  else
  {
    audio.setVolume(oldvol);
    oldvol = 0;
  }
  id3_updt++;
}

void audio_pauseplay()
{
  if(audio_is_stopped) { audio.pauseResume(); audio_is_stopped=0; rex_lvgl_nowplaying(laststation);}
  else { audio.stopSong(); audio_is_stopped=1; rex_lvgl_nowplaying("PAUSE");}

}

bool audio_isrunning()
{
  return audio.isRunning();
}

void audio_switch_source()
{
  RexPrintf((char *) "\rBUTTON1");
  audio.stopSong();
  if (audio_input_mode == AUDIO_SDCARD)
  {
    audio_input_mode = AUDIO_WEBRADIO;
    audio.connecttospeech("Ich schalte um auf WEBRADIO", "de");
  }
  else
  {
    audio_input_mode = AUDIO_SDCARD;
    audio.connecttospeech("Ich schalte um auf SD Karte", "de");
    sd_setup();
  }
  buttondelay = millis() + 1000;
  // delay(1000);
  id3_updt++;
}

void audio_PA_vol_plus()
{
  volume++;
  if (volume > 21)
    volume = 21;
  audio.setVolume(volume);
  RexPrintf((char *) "\rVolume    %d", volume);
  buttondelay = millis() + 300;
  id3_updt++;
}

void audio_PA_vol_minus()
{
  volume--;
  if (volume < 1)
    volume = 0;
  audio.setVolume(volume);
  RexPrintf((char *) "\rVolume    %d", volume);
  buttondelay = millis() + 300;
  id3_updt++;
}

void audio_DEV_vol_plus()
{
  volume++;
  if (volume > 100)
    volume = 100;
  audio.setVolume(volume);
  RexPrintf((char *) "\r DEVrVolume    %d", volume); 
  buttondelay = millis() + 300;
  id3_updt++;
}

void audio_DEV_vol_minus()
{
  volume--;
  if (volume < 1)
    volume = 0;
  audio.setVolume(volume);
  RexPrintf((char *) "\rDev Volume    %d", volume);
  buttondelay = millis() + 300;
  id3_updt++;
}

void audio_onoff()
{
  audio.stopSong();
#if eTFT_DEVICE == eSSD1306
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(2); // Draw 4X-scale text
  display.print("STOP");
  display.display();
  display.setTextSize(0); // Draw 4X-scale text
#endif
  if (audio_is_stopped == 1)
  {
    audio_is_stopped = 0;
    audio.connecttospeech("Schalte ein", "de");
    resume_flag = 1;
  }
  else
  {
    audio_is_stopped = 1;
    audio.connecttospeech("Schalte aus", "de");
  }
  delay(500);
  id3_updt = 2;
  buttondelay = millis() + 3000;
}

void audio_onoffA()
{
  audio.setVolume(0);
  RexPrintf((char *) "\r Stop to next %d", last_played);
  audio.stopSong();
  while (audio.isRunning())
    ;
  delay(10);
  // if(audio_input_mode == AUDIO_WEBRADIO) audio_next_audio_web_radio();
  // else audio_next_song_from_sd();
  delay(100);
  buttondelay = millis() + 1000;
  id3_updt++;
  audio.setVolume(volume);
}

int b5c = 0;

// Button 1 : Chosse SD/Webradio
// Button 3 : Vol +
// Button 4 : VOL -
// Button 5: short ->Next Song /station, long : SLEEP, continue after resume with next song/station

void audio_loop()
{

  if (audio.isRunning())
    audio.loop();
  else if (audio_is_stopped == 0)
  {
    if (audio_input_mode == AUDIO_SDCARD)
      audio_next_song_from_sd();
    else if (audio_input_mode == AUDIO_WEBRADIO)
      audio_next_audio_web_radio();
    //  delay(1000);
  }
  tft_loopo();
#if BUILD_SYS == SYS_WEBRADIO
  if (buttondelay < millis())
  {
    //      if(!digitalRead(BUTTON_3_PIN)) { volume++;   audio.setVolume(volume); if(volume > 21) volume=21; RexPrintf((char *) "\r Volume set to %d",volume); buttondelay=millis()+100;}
    //      if(!digitalRead(BUTTON_4_PIN)) { volume--;   audio.setVolume(volume); if(volume < 1) volume=0;  RexPrintf((char *) "\r Volume set to %d",volume); buttondelay=millis()+100;}
    if (!digitalRead(BUTTON_1_PIN))
    {
      audio_switch_source();
      buttondelay = millis() + 1000;
    }
    if (!digitalRead(BUTTON_3_PIN))
    {
      audio_PA_vol_plus();
    }
    if (!digitalRead(BUTTON_4_PIN))
    {
      audio_PA_vol_minus();
    }
    if (!digitalRead(BUTTON_5_PIN))
    {
      buttondelay = millis() + 1000;
      if (b5c > 1)
      {
        audio_onoff();
        b5c = 0;
      } // long press > 1 sek
      else
        b5c++;
    }
    else if (b5c == 1)
    {
      if (audio_is_stopped)
      {
        audio.connecttospeech("Lange halten zum einschalten", "de");
      }
      else
      {
        audio_onoffA();
      }
      b5c = 0;
    }

    if (!digitalRead(BUTTON_6_PIN))
    {
      RexPrintf((char *) "\rBUTTON 6 ");
      // radio_but6();
    }
  }
#endif
}

void printDirectory(File dir, int numTabs)
{
  while (true)
  {
    File entry = dir.openNextFile();
    if (!entry)
    {
      if (numTabs == 0)
        RexPrintfln((char *) "** Done **");
      return;
    }
    for (uint8_t i = 0; i < numTabs; i++)
      RexPrintf('\t');
    RexPrintf(entry.name());
    if (entry.isDirectory())
    {
      RexPrintfln((char *) "/");
      printDirectory(entry, numTabs + 1);
    }
    else
    {
      RexPrintf((char *) "\t\t");
      RexPrintf((char *) "%d\n",entry.size());
    }
    entry.close();
  }
}
// optional
void audio_info(const char *info)
{
  RexPrintf((char *) "info        ");
  RexPrintfln(info);
}

void audio_id3data(const char *info)
{ // id3 metadata
  RexPrintf((char *) "id3data     ");
  RexPrintfln(info);
  if (strncmp(info, "Artist:", 7) == 0)
  {
    sprintf(&ID3_TAG[strlen(ID3_TAG)], " %s", &info[7]);
    id3_updt = 1;
  }
  if (strncmp(info, "Title:", 6) == 0)
  {
    sprintf(&ID3_TAG[strlen(ID3_TAG)], " %s", &info[6]);
    //      display.startscrollright(2, 1);

    id3_updt = 2;
  }
}

void audio_eof_mp3(const char *info)
{ // end of file
  RexPrintf((char *) "eof_mp3     ");
  RexPrintfln(info);
}

void audio_showstation(const char *info)
{
  RexPrintf((char *) "station     ");
  RexPrintfln(info);
  //(int xx=0;xx<8;xx++)
  if (strlen(info) > 63)
    strncpy(laststation, info, 63);
  else
    strcpy(laststation, info);
  id3_updt = 1;
  // i2c_rem_clear();
  // DesktopSendTextToRemote(0,10,398,25,1,REM_YELLOW,laststation);
}
void audio_showstreaminfo(const char *info)
{
  RexPrintf((char *) "streaminfo  ");
  RexPrintfln(info);
}

void audio_showstreamtitle(const char *info)
{
  RexPrintf((char *) "streamtitle ");
  RexPrintfln(info);
  if (strlen(info) > 42)
    strncpy(ID3_TAG, info, 42);
  else
    strcpy(ID3_TAG, info);
  id3_updt = 2;
  // DesktopSendTextToRemote(0,40,398,50,1,REM_GREEN,(char *) info);
}

void audio_bitrate(const char *info)
{
  RexPrintf((char *) "bitrate     ");
  RexPrintfln(info);
}
void audio_commercial(const char *info)
{ // duration in sec
  RexPrintf((char *) "commercial  ");
  RexPrintfln(info);
}
void audio_icyurl(const char *info)
{ // homepage
  RexPrintf((char *) "icyurl      ");
  RexPrintfln(info);
}
void audio_lasthost(const char *info)
{ // stream URL played
  RexPrintf((char *) "lasthost    ");
  RexPrintfln(info);
}
void audio_eof_speech(const char *info)
{
  RexPrintf((char *) "eof_speech  ");
  RexPrintfln(info);
}
#else
void audio_switch_source() {};
void audio_onoffA() {};
void audio_onoff() {};
void audio_PA_vol_minus() {};
void audio_PA_vol_plus() {};
;
void radio_but2() {};
// audio_loop(),radio_setup();
void audio_next_audio_web_radio() {};
void audio_last_audio_web_radio() {};
void audio_PA_mute() {};
void webradio_seturl(char *url) {};
#endif
