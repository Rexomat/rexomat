//
// REXOMAT , software for ESP8266 & ESP32
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>

/**
   The MIT License (MIT)

   Copyright (c) 2016 by Daniel Eichhorn
   Copyright (c) 2016 by Fabrice Weinberg

   Permission is hereby granted, free of charge, to any person obtaining a copy
   of this software and associated documentation files (the "Software"), to deal
   in the Software without restriction, including without limitation the rights
   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
   copies of the Software, and to permit persons to whom the Software is
   furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in all
   copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
   OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
   SOFTWARE.

*/

#include "rex.h"

#if eTFT_DEVICE == eSSD1306

#include <TimeLib.h>

// Include the correct display library
// For a connection via I2C using Wire include
// #include <Wire.h>  // Only needed for Arduino 1.6.5 and earlier
#include "SSD1306.h" // alias for `#include "SSD1306Wire.h"`

// Include the UI lib
#include "OLEDDisplayUi.h"

const uint8_t activeSymbol[] PROGMEM = {
    0b00000000,
    0b00000000,
    0b00011000,
    0b00100100,
    0b01000010,
    0b01000010,
    0b00100100,
    0b00011000};

const uint8_t inactiveSymbol[] PROGMEM = {
    0b00000000,
    0b00000000,
    0b00000000,
    0b00000000,
    0b00011000,
    0b00011000,
    0b00000000,
    0b00000000};

#if BUILD_SYS == SYS_ESP32_C3
int screenW = 72;
int screenH = 40;
#elif BUILD_SYS == SYS_P4_DEV
int screenW = 128;
int screenH = 64;
#else
int screenW = 128;
int screenH = 64;
#endif
int clockCenterX = screenW / 2;

#if BUILD_SYS == SYS_P4_DEV
int clockCenterY = 20; // top yellow part is 16 px height
#else
int clockCenterY = ((screenH - 16) / 2) + 16; // top yellow part is 16 px height
#endif
int clockRadius = 23;
SSD1306 *oled_display;
// SH1106 display(CONFIG_OLED_ADDRESS, D3, D5);

// OLEDDisplayUi ui ( oled_display );
OLEDDisplayUi *ui;

// utility function for digital clock display: prints leading 0
String twoDigits(int digits)
{
  if (digits < 10)
  {
    String i = '0' + String(digits);
    return i;
  }
  else
  {
    return String(digits);
  }
}

void clockOverlay(OLEDDisplay *display, OLEDDisplayUiState *state)
{
}

void fonti(OLEDDisplay *display)
{
#if BUILD_SYS == SYS_P4_DEV
  display->setFont(ArialMT_Plain_10);
#else
  display->setFont(ArialMT_Plain_24);
#endif
}

void analogClockFrame(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  //  ui.disableIndicator();

  // Draw the clock face
  //  display->drawCircle(clockCenterX + x, clockCenterY + y, clockRadius);
  display->drawCircle(clockCenterX + x, clockCenterY + y, 2);
  //
  // hour ticks
  for (int z = 0; z < 360; z = z + 30)
  {
    // Begin at 0° and stop at 360°
    float angle = z;
    angle = (angle / 57.29577951); // Convert degrees to radians
    int x2 = (clockCenterX + (sin(angle) * clockRadius));
    int y2 = (clockCenterY - (cos(angle) * clockRadius));
    int x3 = (clockCenterX + (sin(angle) * (clockRadius - (clockRadius / 8))));
    int y3 = (clockCenterY - (cos(angle) * (clockRadius - (clockRadius / 8))));
    display->drawLine(x2 + x, y2 + y, x3 + x, y3 + y);
  }

  // display second hand
  float angle = seconds() * 6;
  angle = (angle / 57.29577951); // Convert degrees to radians
  int x3 = (clockCenterX + (sin(angle) * (clockRadius - (clockRadius / 5))));
  int y3 = (clockCenterY - (cos(angle) * (clockRadius - (clockRadius / 5))));
  display->drawLine(clockCenterX + x, clockCenterY + y, x3 + x, y3 + y);
  //
  // display minute hand
  angle = minutes() * 6;
  angle = (angle / 57.29577951); // Convert degrees to radians
  x3 = (clockCenterX + (sin(angle) * (clockRadius - (clockRadius / 4))));
  y3 = (clockCenterY - (cos(angle) * (clockRadius - (clockRadius / 4))));
  display->drawLine(clockCenterX + x, clockCenterY + y, x3 + x, y3 + y);
  //
  // display hour hand
  angle = hours() * 30 + int((minutes() / 12) * 6);
  angle = (angle / 57.29577951); // Convert degrees to radians
  x3 = (clockCenterX + (sin(angle) * (clockRadius - (clockRadius / 2))));
  y3 = (clockCenterY - (cos(angle) * (clockRadius - (clockRadius / 2))));
  display->drawLine(clockCenterX + x, clockCenterY + y, x3 + x, y3 + y);
}

void digitalClockFrame(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  String timenow = String(hours()) + ":" + twoDigits(minutes()) + ":" + twoDigits(seconds());
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->setFont(ArialMT_Plain_24);
#if BUILD_SYS == SYS_P4_DEV
  display->drawString(clockCenterX + x, clockCenterY + y - 15, timenow);
#else
  display->drawString(clockCenterX + x, clockCenterY + y, timenow);
#endif
  fonti(display);
}

void HumidityFrame1(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char hum[12];
  sprintf(hum, "HUM1:%d", feuchte.sensor[0].messwert);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(display);
  display->drawString(clockCenterX + x, clockCenterY + y, &hum[0]);
}

void IPAdressFrame(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char hum[24];
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->setFont(ArialMT_Plain_10);
#if defined HAS_LAN8270 || BUILD_SYS == SYS_P4_DEV
  if (eth_connected)
  {
    sprintf(hum, "LAN IP:%s", myIP.toString());
    display->drawString(clockCenterX + x, clockCenterY + y - 26, &hum[0]);
  }
#endif
  sprintf(hum, "WIFI IP:%s", myWiFiIP.toString());
  display->drawString(clockCenterX + x, clockCenterY + y - 13, &hum[0]);
  sprintf(hum, "Name:%s", &machine[0]);
  display->drawString(clockCenterX + x, clockCenterY + y, &hum[0]);
  sprintf(hum, "Ver:%s", VERSION);
  display->drawString(clockCenterX + x, clockCenterY + y + 13, &hum[0]);
}

void IPAdressFrameSmall(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char hum[24];
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(display);
  sprintf(hum, "IP:%s", myIP.toString());
  display->drawString(clockCenterX + x, clockCenterY + y - 26, &hum[0]);
}

void ID3TagFrameSmall(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char hum[24];
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(display);
  //  sprintf(hum, "%s",ID3_TAG);
  display->drawString(clockCenterX + x, clockCenterY + y, ID3_TAG);
}

void HumidityFrame2(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char hum[12];
  sprintf(hum, "HUM2:%d", feuchte.sensor[1].messwert);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(display);
  display->drawString(clockCenterX + x, clockCenterY + y, &hum[0]);
}

void HumidityFrame4(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y) // Feuchte_licht
{
  char hum[24];
  sprintf(hum, "%4.0f - %4.0f ",  analog_printables[0], analog_printables[1]);
  display->setTextAlignment(TEXT_ALIGN_LEFT);
  fonti(display);
  display->drawString(x, clockCenterY + y -20, &hum[0]);
  sprintf(hum, "%4.0f - %4.0f", analog_printables[2], analog_printables[3]);
  display->drawString( x, clockCenterY + y, &hum[0]);

}

void OLED_booting_mess(char *hum)
{
  oled_display->clear();
  oled_display->setTextAlignment(TEXT_ALIGN_LEFT);
  fonti(oled_display);
  oled_display->drawString(1, 20, hum);
  oled_display->display();
  oled_display->setFont(ArialMT_Plain_10);
}

void OLED_mess(char zch)
{
  oled_display->clear();
  oled_display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(oled_display);
  oled_display->print(zch);
  oled_display->display();
}

#if OLED_CONSOLE
char console_buffer[2048];
int console_cursor_pos = 0, console_char_cnt = 0;
int oled_xpos = 1, oled_ypos = 0, lastline = 0;
byte char_line_cnt[60];
uint32_t tmr = 0; // Cursor Blink Timer

struct _zeile
{
  int von = 0, bis = 0;
} zeilenarray[100];
int zeilen_cnt = 0;

#define CONSOLE_Y_START 13
#define MAX_OLED_VISIBLE_ROWS 5
#define MAX_ZEILE_LEN 50

int cursor_line, cursor_pos, cursor_x, cursor_y;
#define OLEDCURSOR_BLINK_RATE 500 // ms

void display_clean()
{
  oled_display->clear();
  oled_display->drawString(2, 1, "USB HOST Console");
  oled_display->display();
}

void oled_cursor(int act = 0)
{
  static byte blinksave = 0;
  if (!tmr)
    tmr = millis();
  if (act)
  {
    blinksave = 0;
    oled_display->setColor(BLACK);
    oled_display->drawRect(cursor_x, cursor_y, 8, 2);
    oled_display->display();
    // RexPrintf((char *) " Corsor AUs2 ");
    return;
  }
  if ((tmr + OLEDCURSOR_BLINK_RATE) < millis())
  {
    if (blinksave)
    {
      blinksave = 0;
      oled_display->setColor(BLACK);
      oled_display->drawRect(cursor_x, cursor_y, 8, 2);
      // RexPrintf((char *) " Corsor AUS ");
    }
    else
    {
      oled_display->setColor(WHITE);
      oled_display->drawRect(cursor_x, cursor_y, 8, 2);
      blinksave = 1;
      //      RexPrintf((char *) " Corsor AN ");
    }
    //    console_buffer[console_char_cnt+1]=0;
    oled_display->display();
    tmr = millis();
  }
}

/*void find_curpos_in_line(int coor, int linecnt)    // return New Cursor Pos
{
  char zeile[MAX_ZEILE_LEN];
  if(linecnt >=0 && linecnt <= lastline)
  {
    int xy=zeilenarray[linecnt].von;
    int x=0;
    while (console_buffer[xy] != 0 && chars_perline < (MAX_ZEILE_LEN - 2) && xy < zeilenarray[linecnt].bis)
    {

      zeile[x++] = console_buffer[xy++];
      zeile[x] = 0;
      x1 = oled_display->getStringWidth(String(zeile));
      if (x1 > coor && x1 < screenW)
      {
        cursor_x=x1;
      }
    }
  }
  cursor_x=1;
}

void ofind_curpos_in_line(int coor, int linecnt)    // return New Cursor Pos
{
  char zeile[MAX_ZEILE_LEN];
  if(linecnt >=0 && linecnt <= lastline)
  {
    int xy=zeilenarray[linecnt].von;
    int x=0;
    while (console_buffer[xy] != 0 && chars_perline < (MAX_ZEILE_LEN - 2) && xy < zeilenarray[linecnt].bis)
    {

      zeile[x++] = console_buffer[xy++];
      zeile[x] = 0;
      x1 = oled_display->getStringWidth(String(zeile));
      if (x1 > coor && x1 < screenW)
      {
        cursor_x=x1;
      }
    }
  }
  cursor_x=1;
}

*/

void display_console_text()
{

  int chars_perline = 0;
  int xy = 0, x1 = 1;
  int oypos = oled_ypos;
  char zeile[MAX_ZEILE_LEN];
  oled_cursor(1);
  zeile[0] = 0;
  oled_ypos = 0;
  oled_display->setColor(WHITE);
  zeilenarray[oled_ypos].von = xy;
  while (console_buffer[xy] != 0 && chars_perline < (MAX_ZEILE_LEN - 2) && xy < 2048)
  {

    zeile[chars_perline++] = console_buffer[xy++];
    zeile[chars_perline] = 0;
    x1 = oled_display->getStringWidth(String(zeile));
    if (x1 > screenW)
    {
      zeilenarray[oled_ypos].bis = xy - 2;
      oled_ypos++;
      chars_perline = 1;
      zeilenarray[oled_ypos].von = xy - 1;
    }
  }
  zeilenarray[oled_ypos].bis = xy;
  if (xy)
  {
    int x, xx = 0;
    if (oled_ypos >= MAX_OLED_VISIBLE_ROWS)
    {
      xx = oled_ypos - (MAX_OLED_VISIBLE_ROWS - 1);
    }
    if (xx)
      display_clean();
    for (x = xx; x <= oled_ypos; x++)
    {
      chars_perline = zeilenarray[x].bis - zeilenarray[x].von;
      // RexPrintf((char *) "\r\n Zeile %d Von : %d - %d = %d ",x,zeilenarray[x].von,zeilenarray[x].bis,chars_perline);
      strncpy(zeile, &console_buffer[zeilenarray[x].von], chars_perline);
      zeile[chars_perline] = 0;
      if (x >= xx)
        oled_display->drawString(1, CONSOLE_Y_START + (10 * (x - xx)), zeile);
    }
    cursor_x = 1 + oled_display->getStringWidth(zeile);
    cursor_y = CONSOLE_Y_START + (10 * (x - xx));
  }
  lastline = oled_ypos;
  oled_display->display();
}

void OLED_console(char zch)
{
  if (!zch)
  {
    display_clean();
    return;
  }
  oled_display->setTextAlignment(TEXT_ALIGN_LEFT);
  oled_display->setFont(ArialMT_Plain_10);
  oled_cursor(1);
  switch (zch)
  {
  case 8:
    oled_display->clear();
    oled_display->drawString(2, 1, "USB HOST Console");
    if (console_char_cnt)
      console_char_cnt--;
    console_buffer[console_char_cnt] = 0;
    break;
  case 0x4f:
    / // if(zeilenarray[x].bis)

        break; // right
  case 0x50:
    RexPrintf((char *) "Left");
    break; // left
  case 0x51:
    RexPrintf((char *) "Down");
    break; // down
  case 0x52:
    RexPrintf((char *) "Up");
    break; // up
  default:
    console_buffer[console_char_cnt++] = zch;
    console_buffer[console_char_cnt] = 0;
    break;
  }

  if (!console_char_cnt)
  {
    console_buffer[0] = 0;
    display_clean();
  }
  display_console_text();
  if (console_char_cnt)
    cursor_pos = console_char_cnt - 1;
  // oled_display->display();
}
#endif

void HumidityFrame3(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char hum[12];
  sprintf(hum, "HUM3:%d", feuchte.sensor[2].messwert);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(display);
  display->drawString(clockCenterX + x, clockCenterY + y, &hum[0]);
}

void TempFrame1(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char tempr[12];
  char hum[12];
  if (onewires_found)
    dtostrf(onewirepool[0].messwert, 0, 2, tempr);
  else
    dtostrf(intern_temp, 0, 2, tempr);
  sprintf(hum, "Temp:%s", tempr);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(display);
  display->drawString(clockCenterX + x, clockCenterY + y, &hum[0]);
}

void TempExtFrame(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char tempr[12];
  char hum[12];
  dtostrf(extern_temp, 0, 2, tempr);
  sprintf(hum, "Out:%s", tempr);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(display);
  display->drawString(clockCenterX + x, clockCenterY + y, &hum[0]);
}

void VoltFrame12(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char volt[30];
  sprintf(volt, "VBat:%.1f\nVPanel:%.1f", voltage1, voltage2);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(display);
  display->drawString(clockCenterX + x, 12, &volt[0]);
}

void VoltFrame(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char volt[30];
  sprintf(volt, "VBat:%.1f\n", voltage1);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  display->setFont(ArialMT_Plain_24);
  display->drawString(clockCenterX + x, 12, &volt[0]);
}

void ConsoleFrame(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
}

void Temp2Frame(OLEDDisplay *display, OLEDDisplayUiState *state, int16_t x, int16_t y)
{
  char temp1[12];
  char temp2[12];
  dtostrf(onewirepool[0].messwert, 0, 2, temp1);
  dtostrf(onewirepool[1].messwert, 0, 2, temp2);
  char volt[30];
  sprintf(volt, "Tmp1:%s\nTmp2:%s", temp1, temp2);
  display->setTextAlignment(TEXT_ALIGN_CENTER);
  fonti(display);
  display->drawString(clockCenterX + x, 12, &volt[0]);
}

// This array keeps function pointers to all frames
// frames are the single views that slide in

#if (BUILD_SYS == SYS_INFO || BUILD_SYS == SYS_AOFO4ACUSB)
FrameCallback frames[] = {digitalClockFrame, TempFrame1, TempExtFrame, IPAdressFrame, ID3TagFrameSmall};
int frameCount = 4;
#elif (BUILD_SYS == SYS_P4_DEV)
FrameCallback frames[] = {ID3TagFrameSmall};
int frameCount = 1;
#elif (BUILD_SYS == SYS_PAPA_AQUA)
FrameCallback frames[] = {digitalClockFrame, TempFrame1};
int frameCount = 2;
#elif (BUILD_SYS == SYS_SOLAR)
FrameCallback frames[] = {VoltFrame, Temp2Frame};
int frameCount = 2;
#elif (BUILD_SYS == SYS_ESP32_C3)
FrameCallback frames[] = {IPAdressFrameSmall};
int frameCount = 1;
#elif (BUILD_SYS == SYS_FEUCHTE_LICHT)
FrameCallback frames[] = {digitalClockFrame, HumidityFrame4, IPAdressFrame};
int frameCount = 3;
#elif OLED_CONSOLE
FrameCallback frames[] = {ConsoleFrame};
int frameCount = 1;
#else
// FrameCallback frames[] = { digitalClockFrame, HumidityFrame1, HumidityFrame2, HumidityFrame3, TempFrame1, TempExtFrame ,IPAdressFrame };
FrameCallback frames[] = {digitalClockFrame, Temp2Frame, TempExtFrame, VoltFrame, IPAdressFrame};
// int frameCount = 7;
int frameCount = 5;
#endif

// Overlays are statically drawn on top of a frame eg. a clock
OverlayCallback overlays[] = {clockOverlay};
int overlaysCount = 1;

void oled_setup()
{
  // The ESP is capable of rendering 60fps in 80Mhz mode
  // but that won't give you much time for anything else
  // run it in 160Mhz mode or just set it to 30 fps
  I2C_init();
  RexPrintf((char *) "\rOLED Start %x an %d & %d\n", oled_addr, oled_sda, oled_scl);
  // RexPrintf((char *) "\rOLED Start %d an %d & %d\n",oled_addr, SDA, SCL);
#if BUILD_SYS == SYS_ESP32_C3
  oled_display = new SSD1306Wire(oled_addr, 5, 6);
#else
  oled_display = new SSD1306Wire(oled_addr, oled_sda, oled_scl);
#endif
//  oled_display = new SSD1306Wire(oled_addr, SDA, SCL);
#if !OLED_CONSOLE
  ui = new OLEDDisplayUi(oled_display);
  ui->setTargetFPS(30);
  // Customize the active and inactive symbol
  ui->setActiveSymbol((const uint8_t *)activeSymbol);
  ui->setInactiveSymbol((const uint8_t *)inactiveSymbol);

  // You can change this to
  // TOP, LEFT, BOTTOM, RIGHT
  ui->setIndicatorPosition(TOP);

  // Defines where the first frame is located in the bar.
  ui->setIndicatorDirection(LEFT_RIGHT);

  // You can change the transition that is used
  // SLIDE_LEFT, SLIDE_RIGHT, SLIDE_UP, SLIDE_DOWN
  ui->setFrameAnimation(SLIDE_LEFT);

  // Add frames
  ui->setFrames(frames, frameCount);

  // Add overlays
  ui->setOverlays(overlays, overlaysCount);

  // Initialising the UI will init the display too.
  ui->init();
#endif
  oled_display->init();
  oled_display->setTextAlignment(TEXT_ALIGN_LEFT);
  oled_display->setFont(ArialMT_Plain_10);
  oled_display->flipScreenVertically();
  oled_display->display();
}

void oled_loop()
{
#if OLED_CONSOLE
  oled_cursor();
#else
  ui->update();
#endif
}

#else
void OLED_booting_mess(char *hum)
{
}
void oled_loop()
{
}
void oled_setup()
{
}
#endif
