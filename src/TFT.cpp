#include "rex.h"
#include "rexevents.h"
#include <LittleFS.h>
// #if eTFT_DEVICE == eTFT350 || eTFT_DEVICE == ili9341 || eTFT_DEVICE == eGC9A01 || eTFT_DEVICE == eTFT430 || eTFT_DEVICE == eTFT700 || eTFT_DEVICE == eTFT144 || eTFT_DEVICE == eTFT180 || eTFT_DEVICE == eTDISPLAY || eTFT_DEVICE == eSSD1306 || eTFT_DEVICE == eGMT020

/////
/////
///// Beta test Klassen , variable Button ( touch/TFT/WEB?),  erstmal nur für ESP32 mit PSRAM, speicht vor Darstellung Bildschirmhintergrund und stellt ihn gegbenfalls wieder her vor Neudarstellung zB. Bewegung
/////  Esrte Anwendung : touch button  ACHTUNG PSRAM erforderlich
///
// #if STATIONTYP == ESP32_8048S043C || STATIONTYP == ESP32_8048S070C //|| CONFIG_IDF_TARGET_ESP32S3
#if eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eJC4880 && eTFT_DEVICE != eC3OLED
#include "sdkconfig.h" //
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_system.h" //This inclusion configures the peripherals in the ESP system.
#include "esp32-hal-psram.h"
// #include "rom/cache.h"
/*extern "C"
{
#include <esp_himem.h>
#include <esp_spiram.h>
}
*/
class position
{
private:
public:
  uint16_t ix, iy, iw, ih;
  uint16_t ox, oy, ow, oh;

  position()
  {
    ix = 1;
    iy = 1;
    iw = 10;
    ih = 10;
    ox = 1;
    oy = 1;
    ow = 1;
    oh = 1;
  }
  position *get() { return this; }
  uint16_t get_x() { return ix; }
  uint16_t get_y() { return iy; }
  uint16_t get_width() { return iw; }
  uint16_t get_heidth() { return ih; }
  uint16_t get_oldx() { return ox; }
  uint16_t get_oldy() { return oy; }
  uint16_t get_owidth() { return ow; }
  uint16_t get_oheidth() { return oh; }
  void set_x(uint16_t x)
  {
    if (x < tft.width())
      ix = x;
  }
  void set_y(uint16_t y)
  {
    if (y < tft.height())
      iy = y;
  }
  void set_w(uint16_t w)
  {
    if (ix + w < tft.width())
      iw = w;
  }
  void set_h(uint16_t h)
  {
    if (iy + h < tft.height())
      ih = h;
  }
  void set_pos(uint16_t x, uint16_t y, uint16_t w, uint16_t h)
  {
    if (x < tft.width() && y < tft.height() && x + w < tft.width() && iy + h < tft.height())
    {
      iw = w;
      iy = y;
      ix = x, ih = h;
    }
  }
  void set_pos(uint16_t x, uint16_t y)
  {
    if (x < tft.width() && y < tft.height())
    {
      ix = x;
      iy = y;
    }
  }
  void set_posx(uint16_t x, uint16_t y, uint16_t w, uint16_t h)
  {
    if (x < tft.width() && y < tft.height() && x + w < tft.width() && iy + h < tft.height())
    {
      iw = w;
      iy = y;
      ix = x, ih = h;
    }
  }

  void store_oldvalues()
  {
    ow = iw;
    ox = ix;
    oh = ih;
    oy = iy;
  }

  bool collison(uint16_t cx, uint16_t cy, uint16_t cw, uint16_t ch)
  {
    if (cx >= ix && cx <= ix + iw) // Xmatch
    {
      if (cy >= iy && cy <= iy + ih)
        return true;
    }
    return false;
  }
};

class cFramebuff
{
private:
  uint8_t *framebuff = NULL; // Store backgroud for restore
public:
  ~cFramebuff()
  {
    if (framebuff != NULL)
      free(framebuff);
  }

  void set_framebuffer(byte *buffer, uint32_t bufflen)
  {
    if (framebuff != NULL)
    {
      free(framebuff);
    }
#if defined CONFIG_IDF_TARGET_ESP32S3
    framebuff = (byte *)ps_calloc(bufflen, 1);
#else
    framebuff = (byte *)calloc(bufflen, 1);
#endif
    memcpy(framebuff, buffer, bufflen);
  }

  uint32_t capture_framebuffer(uint16_t ix, uint16_t iy, uint16_t iw, uint16_t ih, uint16_t rgbdeep = 2)
  {
    if (framebuff != NULL)
    {
      free(framebuff);
    }
//   RexPrintf((char *) "\nCreatebuffer %d x %d = %d",iw,ih,iw*ih*rgbdeep);
#if defined CONFIG_IDF_TARGET_ESP32S3
    framebuff = (byte *)ps_calloc(iw * ih * rgbdeep, 1);
#else
    framebuff = (byte *)calloc(iw * ih * rgbdeep, 1);
#endif
    if (framebuff)
    {
      tft.readRect(ix, iy, iw, ih, framebuff);
      // memcpy(framebuff,buffer,iw*ih*3);
      return (iw * ih * rgbdeep);
    }
    else
      return 0;
  }

  void free_framebuff()
  {
    if (framebuff != NULL)
      free(framebuff);
    framebuff = NULL;
  }

  void display_framebuffer(uint16_t x, uint16_t y, uint16_t ow, uint16_t oh)
  {
    if (framebuff != NULL)
      tft.pushImage(x, y, ow, oh, (const uint8_t *)framebuff);
  }
};
class cButton : public position, public cFramebuff
{
public:
  uint16_t icolor = TFT_BROWN, acolor = TFT_GOLD, itsize = 1, itcolor = TFT_GOLD, radius = 0, bordercolor = TFT_BLACK, borderthickness = 2; // Pos, widht/height, colors , state, textsize,textcolor
  char *itext = NULL;
  uint16_t action_id = 0; // Kommand to execute
  char *target_IP = NULL; // if not empty a remote call is made
  uint16_t typ = TOUCH_BUTTON;
  uint16_t off_action_id;           // Ausschalt Action
  byte *buttonimage = NULL;         //
  uint16_t rgbdeep = 2, istate = 0; // 16 Bit default

  cButton(uint16_t aix = 1, uint16_t aiy = 1, uint16_t aiw = 20, uint16_t aih = 20, uint16_t aicolor = TFT_BROWN, uint16_t aacolor = TFT_GOLD, uint16_t aistate = 0, uint16_t aitsize = 1, uint16_t aitcolor = TFT_GOLD, uint16_t aradius = 0, uint16_t aaction_id = 0, uint16_t aoff_action_id = 0, uint16_t atyp = TOUCH_BUTTON, uint16_t bcolor = TFT_BLACK, uint16_t bthick = 2)
  {
    set_pos(aix, aiy, aiw, aih);
    icolor = aicolor;
    acolor = aacolor;
    istate = aistate;
    itsize = aitsize;
    itcolor = aitcolor;
    radius = aradius;
    action_id = aaction_id;
    off_action_id = aoff_action_id;
    typ = atyp;
    bordercolor = bcolor;
    borderthickness = bthick;
    rgbdeep = tft.getColorDepth();
  }

  void button_set(uint16_t aix = 1, uint16_t aiy = 1, uint16_t aiw = 20, uint16_t aih = 20, uint16_t aicolor = TFT_BROWN, uint16_t aacolor = TFT_GOLD, uint16_t aistate = 0, uint16_t aitsize = 1, uint16_t aitcolor = TFT_GOLD, uint16_t aradius = 0, uint16_t aaction_id = 0, uint16_t aoff_action_id = 0, uint16_t atyp = TOUCH_BUTTON, uint16_t bcolor = TFT_BLACK, uint16_t bthick = 2)
  {
    set_pos(aix, aiy, aiw, aih);
    icolor = aicolor;
    acolor = aacolor;
    istate = aistate;
    itsize = aitsize;
    itcolor = aitcolor;
    radius = aradius;
    action_id = aaction_id;
    off_action_id = aoff_action_id;
    typ = atyp;
    bordercolor = bcolor;
    borderthickness = bthick;
    rgbdeep = tft.getColorDepth();
  }
  
  cButton(cButton *buffelfield)
  {
    if (buffelfield->itext != NULL)
    {
      itext = (char *)malloc(strlen(buffelfield->itext) + 1);
      strcpy(itext, buffelfield->itext);
    }
    if (buffelfield->target_IP != NULL)
    {
      target_IP = (char *)malloc(strlen(buffelfield->target_IP) + 1);
      strcpy(target_IP, buffelfield->target_IP);
    }
    set_pos(buffelfield->ix, buffelfield->iy, buffelfield->iw, buffelfield->ih);
    icolor = buffelfield->icolor;
    acolor = buffelfield->acolor;
    istate = buffelfield->istate;
    itsize = buffelfield->itsize;
    itcolor = buffelfield->itcolor;
    radius = buffelfield->radius;
    action_id = buffelfield->action_id;
    off_action_id = buffelfield->off_action_id;
    typ = buffelfield->typ;
    bordercolor = buffelfield->bordercolor;
    borderthickness = buffelfield->borderthickness;
    rgbdeep = tft.getColorDepth();
  }

  ~cButton()
  {
    if (target_IP != NULL)
      free(target_IP);
    if (itext != NULL)
      free(itext);
    RexPrintf((char *) "\nim Deskrutor");
  }

  void set_ipaddr(char *ipaddr)
  {
    if (target_IP != NULL)
    {
      free(target_IP);
    }
    target_IP = (char *)malloc(strlen(ipaddr) + 1);
    strcpy(target_IP, ipaddr);
  }

  char *get_ipaddr() { return target_IP; }

  int get_field_len()
  {
    int x = sizeof(cButton);
    if (itext != NULL)
      x += strlen(itext) + 1;
    if (target_IP != NULL)
      x += strlen(target_IP) + 1;
    return x;
  }

  int get_buff_size()
  {
    return (iw * ih * rgbdeep);
  }
  /*
    int get_x(){ return ix;}
    int get_y(){ return iy;}
    int get_w(){ return iw;}
    int get_h(){ return ih;}
    */
  int get_actionId() { return action_id; }
  int get_offactionId() { return off_action_id; }
  int get_textcolor() { return itcolor; }
  int get_inactivecolor() { return icolor; }
  int get_activecolor() { return acolor; }
  /*
    void set_x(int x) { ix=x;}
    void set_y(int x) { ix=x;}
    void set_w(int x) { ix=x;}
    void set_h(int x) { ix=x;}
    */
  void set_activecolor(uint16_t x) { acolor = x; }
  void set_inactivecolor(uint16_t x) { icolor = x; }
  void set_textcolor(uint16_t x) { itcolor = x; }
  void set_action(uint16_t x) { action_id = x; }
  void set_offactionid(uint16_t x) { off_action_id = x; }

  void set_text(char *newitext, uint16_t textcolor, int size = 0x7f)
  {
    if (itext != NULL)
    {
      free(itext);
    }
#if defined CONFIG_IDF_TARGET_ESP32S3
    itext = (char *)ps_calloc(strlen(newitext) + 1, 1);
#else
    itext = (char *)calloc(strlen(newitext) + 1, 1);
#endif

    strcpy(itext, newitext);
    itcolor = textcolor;
    if (size != 0x7f)
      itsize = size;
  }

  void set_text(char *newitext)
  {
    if (itext != NULL)
    {
      free(itext);
    }
#if defined CONFIG_IDF_TARGET_ESP32S3
    itext = (char *)ps_calloc(strlen(newitext) + 1, 1);
#else
    itext = (char *)calloc(strlen(newitext) + 1, 1);
#endif
    strcpy(itext, newitext);
  }

  void set_state(uint16_t bitty)
  {
    bitSet(istate, bitty);
  }

  void clear_state(uint16_t bitty)
  {
    bitClear(istate, bitty);
  }

  uint16_t get_state()
  {
    return (istate);
  }

  bool get_statebit(uint16_t statebit)
  {
    return (bitRead(istate, statebit));
  }

  void DrawButton(int do_redraw = 0)
  {
    if (do_redraw)
    {
      display_framebuffer(ox, oy, ow, oh);
    }
    if (bitRead(istate, BUTTON_IS_OBJECT))
    {
    }
    tft.setTextColor(itcolor);
    tft.setTextSize(itsize);
    if (tft.textWidth((String)itext) + (2 * borderthickness) > iw)
    {
      iw = tft.textWidth((String)itext) + (2 * borderthickness);
    }
    if (tft.fontHeight() + (2 * borderthickness) > ih)
      ih = tft.fontHeight() + (2 * borderthickness);
    capture_framebuffer(ix, iy, iw, ih);
    store_oldvalues();
    tft.startWrite();
    if (bitRead(istate, BUTTON_IS_ON))
    {
      tft.fillRoundRect(ix, iy, iw, ih, radius, acolor);
    }
    else
    {
      tft.fillRoundRect(ix, iy, iw, ih, radius, icolor);
    }
    for (int z = 0; z < (borderthickness - 1); z++)
    {
      tft.drawRoundRect(ix + z, iy + z, iw - (2 * z), ih - (2 * z), radius, bordercolor);
    }
    tft.setCursor(ix + borderthickness, (iy + (ih / 2) - borderthickness));
    // tft.textWidth((String ) itext);
    tft.println(itext);

    tft.endWrite();
  }

  void init()
  {
    //  capture_framebuffer();
    DrawButton(0);
  }
};

class cObject : public position, public cFramebuff
{
public:
  uint8_t *image[4] = {NULL, NULL, NULL, NULL};
  uint32_t ilen[4];
  cObject() {};

  ~cObject()
  {
    for (int z = 0; z < 4; z++)
    {
      if (image[z] != NULL)
        free(image[z]);
    }
  }

  uint8_t *load_file_into_buffer(char *filename)
  {
    uint8_t *buffer;
    uint32_t bsize;
    File bufffs = LittleFS.open(filename, "r");
    if (!bufffs)
      return NULL;
    ilen[0] = bufffs.size();
    //   RexPrintf((char *) "\nSoll read %d byte sfrom fiel to buffer",ilen[0]);
#if defined CONFIG_IDF_TARGET_ESP32S3
    buffer = (uint8_t *)ps_calloc(ilen[0] + 1, 1);
#else
    buffer = (uint8_t *)calloc(ilen[0] + 1, 1);
#endif

    bufffs.read(buffer, ilen[0]);
    bufffs.close();
    RexPrintf((char *) "\nread %d byte sfrom file %s to buffer", ilen[0], filename);
    return buffer;
  }

  void begin(char *filename)
  {
    if (image[0] != NULL)
      delete image[0];
    image[0] = load_file_into_buffer(filename);

    //  tft.drawPng(image[0],get_x(),get_y(),get_width(),get_heidth());
  }

  void display_object(byte obj_nr = 0)
  {
    if (obj_nr > 4)
      return;
    if (image[obj_nr] != NULL)
      tft.drawPng(image[obj_nr], ilen[obj_nr], get_x(), get_y(), get_width(), get_heidth());
  }

  void display_object(uint16_t rx, uint16_t ry, uint16_t rw, uint16_t rh, byte obj_nr = 0)
  {
    if (image[obj_nr] != NULL && obj_nr < 4)
    {
      //     RexPrintf((char *) "\n Display Object Nr%d : %d %d %d %d ",obj_nr,rx,ry,rw,rh);
      tft.drawPng(image[obj_nr], ilen[obj_nr], rx, ry, rw, rh);
      tft.flush();
    }
  }

  void display_object2()
  {
    tft.drawPngFile("/ESPtest1.png", get_x(), get_y(), get_width(), get_heidth());
  }

  void display_object2(uint16_t rx, uint16_t ry, uint16_t rw, uint16_t rh)
  {
    tft.drawPngFile("/ESPtest1.png", rx, ry, rw, rh);
  }

  cObject(char *buffer, uint32_t blen)
  {
  }
};

class buff_field : public cButton
{
private:
public:
  buff_field(uint16_t aix = 1, uint16_t aiy = 1, uint16_t aiw = 20, uint16_t aih = 20, uint16_t aicolor = TFT_BROWN, uint16_t aacolor = TFT_GOLD, uint16_t aistate = 0, uint16_t aitsize = 1, uint16_t aitcolor = TFT_GOLD, uint16_t aradius = 0, uint16_t aaction_id = 0, uint16_t aoff_action_id = 0, uint16_t atyp = TOUCH_BUTTON, uint16_t bcolor = TFT_BLACK, uint16_t bthick = 2)
  {
    button_set(aix, aiy, aiw, aih, aicolor, aacolor, aistate, aitsize, aitcolor, aradius, aaction_id, aoff_action_id, atyp, bcolor, bthick);
  }
};
// endo off Class

void NEWDrawDesktopBtn();

void bufftest()
{
  /*
    if(1)
    {
     // buff_field myfield;
      buff_field field2(100,100,40,40);
      //field2.init();
      field2.set_ipaddr("192.168.2.133");
      field2.set_text("BlaVVLsadsadA",TFT_CYAN);
      RexPrintf(field2.get_ipaddr());
      field2.DrawButton(0);

      delay(4000);
      field2.display_framebuffer();
      delay(4000);
      field2.set_text("BlaVVLsadsadA",TFT_BLACK);
      field2.DrawButton(1);
      delay(4000);
      field2.display_framebuffer();
      delay(4000);
    }
    delay(2000);*/
  NEWDrawDesktopBtn();
  delay(4000);
}

#define MAX_NDBUTTONS 100

class mobile
{
private:
  buff_field *b;
};

class NDesktop
{
private:
  buff_field *NDButton[MAX_NDBUTTONS];
  int buff_cnt = 0, cur_cnt = 0;

public:
  NDesktop()
  {
    NDButton[buff_cnt] = NULL;
  }

  buff_field *AddButton(int aix = 1, int aiy = 1, int aiw = 20, int aih = 20, int aicolor = TFT_BROWN, int aacolor = TFT_GOLD, int aistate = 0, int aitsize = 1, int aitcolor = TFT_GOLD, int aradius = 0, int aaction_id = 0, int aoff_action_id = 0, int atyp = TOUCH_BUTTON, int bcolor = TFT_BLACK, int bthick = 2)
  {
    if (buff_cnt < MAX_NDBUTTONS)
    {
      NDButton[buff_cnt++] = new buff_field(aix, aiy, aiw, aih, aicolor, aacolor, aistate, aitsize, aitcolor, aradius, aaction_id, aoff_action_id, atyp, bcolor, bthick);
      return NDButton[buff_cnt - 1];
    }
    return NULL;
  }

  void DelButton(uint8_t button_nr)
  {
    if (button_nr <= buff_cnt)
      delete NDButton[button_nr];
    if (button_nr == buff_cnt)
      buff_cnt--;
  }
  uint8_t get_buffcnt() { return buff_cnt; }

  buff_field *get_curfield(int field_nr)
  {
    if (field_nr <= buff_cnt)
      return NDButton[field_nr];
    else
      return NULL;
  }
  buff_field *get_curfield() { return NDButton[cur_cnt]; }
  void set_curfield(int field_nr)
  {
    if (field_nr >= buff_cnt)
      return;
    else
      cur_cnt = field_nr;
  }
};

NDesktop mydesk;

cObject robbi;

void new_loopi()
{

  tft.startWrite();
  robbi.display_framebuffer(robbi.get_oldx(), robbi.get_oldy(), robbi.get_owidth(), robbi.get_oheidth());
  if (robbi.get_x() + robbi.get_width() > tft.width())
  {
    robbi.set_x(tft.width() - robbi.get_x());
  }
  else
    robbi.set_x(robbi.get_x() + 15);
  if (robbi.get_y() + robbi.get_heidth() > tft.height())
  {
    robbi.set_y(tft.height() - robbi.get_y());
  }
  else
    robbi.set_y(robbi.get_y() + 7);
  robbi.set_pos(robbi.get_x(), robbi.get_y());
  robbi.capture_framebuffer(robbi.get_x(), robbi.get_y(), robbi.get_width(), robbi.get_heidth());
  robbi.display_object(robbi.get_x(), robbi.get_y(), robbi.get_width(), robbi.get_heidth());
  // robbi.set_pos(400+x,200+x);
  // robbi.display_object2(robbi.get_x(),robbi.get_y(),robbi.get_width(),robbi.get_heidth());
  robbi.store_oldvalues();
  //   RexPrintf((char *) "\n Display auf %d %d %d %d ",robbi.get_x(),robbi.get_y(),robbi.get_width(),robbi.get_heidth());
  tft.display();
  tft.endWrite();
  delay(10);
}

void NEWDrawDesktopBtn()
{
  buff_field *tND;
  int z1 = 0;
  robbi.begin("/ESPtest1.png");

  tND = mydesk.AddButton(10, 100, 24, 60);
  tND->set_text("BLAFASEL");
  tND->DrawButton();
  tND = mydesk.AddButton(200, 200, 20, 20, TFT_DARKGREEN, TFT_RED);
  tND->set_text("Hallo Hallo");
  tND->DrawButton();
  delay(2000);
  tND = mydesk.get_curfield(0);
  //    tND->display_framebuffer();
  tND->set_x(300);
  tND->DrawButton(1);
  delay(2000);
  tND->display_framebuffer(tND->get_x(), tND->get_y(), tND->get_width(), tND->get_heidth());
  delay(2000);
  robbi.set_posx(30, 100, 15, 15);
  robbi.begin("/ESPtest1.png");
  robbi.capture_framebuffer(robbi.get_x(), robbi.get_y(), robbi.get_width(), robbi.get_heidth());
  robbi.store_oldvalues();
  for (int x = 0; x < 400; x += 15)
  {
    tft.startWrite();
    robbi.display_framebuffer(robbi.get_oldx(), robbi.get_oldy(), robbi.get_owidth(), robbi.get_oheidth());
    robbi.set_pos(100 + x, 100 + (x / 2));
    robbi.capture_framebuffer(robbi.get_x(), robbi.get_y(), robbi.get_width(), robbi.get_heidth());
    robbi.display_object(robbi.get_x(), robbi.get_y(), robbi.get_width(), robbi.get_heidth());
    // robbi.set_pos(400+x,200+x);
    // robbi.display_object2(robbi.get_x(),robbi.get_y(),robbi.get_width(),robbi.get_heidth());
    robbi.store_oldvalues();
    RexPrintf((char *) "\n Display auf %d %d %d %d ", robbi.get_x(), robbi.get_y(), robbi.get_width(), robbi.get_heidth());
    tft.display();
    tft.endWrite();
    delay(100);
  }
  /*
    for(int x=0;x < 70;x+=5)
    {
        tft.startWrite();
    //    robbi.display_framebuffer(robbi.get_oldx(),robbi.get_oldy(),robbi.get_owidth(),robbi.get_oheidth());
        robbi.set_posx(1+x,200,15,15);
 //       robbi.capture_framebuffer(robbi.get_x(),robbi.get_y(),robbi.get_width(),robbi.get_heidth());
        robbi.display_object2(robbi.get_x(),robbi.get_y(),robbi.get_width(),robbi.get_heidth());
        robbi.store_oldvalues();
        RexPrintf((char *) "\n Display auf %d %d %d %d ", robbi.get_x(),robbi.get_y(),robbi.get_width(),robbi.get_heidth());
        tft.endWrite();
        delay(500);
    }*/
  //   mydesk.DelButton(1);
}

#endif

touch_btn *last_active_button = NULL;

void DesktopDelTouchBtn()
{
  touch_btn *touchi = last_active_button;
  if (touchi == NULL)
    return;
  if (touchi->prev != NULL)
  {
    if (touchi->next != NULL)
      touchi->next->prev = touchi->prev;
    touchi->prev->next = touchi->next;
    touchi = touchi->prev;
  }
  else if (touchi->next != NULL)
  {
    if (touchi->prev != NULL)
      touchi->prev->next = touchi->next;
    touchi->next->prev = touchi->prev;
    touchi = touchi->next;
  }
  delete last_active_button;
  last_active_button = NULL;
}

void DesktopStoreBtn()
{
  touch_btn *tbut = desktop;
  int z = 0;
  RexPrintf((char *) "\nTouch Butoon ADD");
  if (tbut != NULL)
  {
    while (tbut->prev != NULL)
      tbut = tbut->prev;
    while (tbut->next != NULL)
    {
      tbut = tbut->next;
      z++;
    }
    tbut->next = new touch_btn;
    if (tbut->next == NULL)
    {
      RexPrintf((char *) "\n\nCannot create Button !!!");
      return;
    }
    tbut->next->prev = tbut;
    tbut = tbut->next;
    RexPrintf((char *) "\nTouch Butoon NEU");
  }
  else
  {
    tbut = new touch_btn;
    RexPrintf((char *) "\nTouch Butoon ERSTE");
  }
  if (tbut->prev != NULL)
  {
    tbut->ix = tbut->prev->ix;
    tbut->iy = tbut->prev->iy;
    tbut->iw = tbut->prev->iw;
    tbut->ih = tbut->prev->ih;
    tbut->acolor = tbut->prev->acolor;
    tbut->icolor = tbut->prev->icolor;
    tbut->radius = tbut->prev->radius;
    tbut->typ = tbut->prev->typ;
    tbut->off_action_id = tbut->prev->off_action_id + 1;
  }
  if (desktop == NULL)
  {
    desktop = tbut;
    RexPrintf((char *) "\n DESTOP == NULL");
  }
  else
    desktop->next = tbut;
  return;
}

void DesktopStoreBtnList()
{
  touch_btn *tbut = desktop;
  int z = 0;
  RexPrintf((char *) "\nTouch Butoon ADD");
  if (tbut != NULL)
  {
    while (tbut->prev != NULL)
      tbut = tbut->prev;
    while (tbut->next != NULL)
    {
      tbut = tbut->next;
      z++;
    }
    tbut->next = new touch_btn;
    if (tbut->next == NULL)
    {
      RexPrintf((char *) "\n\nCannot create Button !!!");
      return;
    }
    tbut->next->prev = tbut;
    tbut = tbut->next;
    RexPrintf((char *) "\nTouch Butoon NEU");
  }
  else
  {
    tbut = new touch_btn;
    RexPrintf((char *) "\nTouch Butoon ERSTE");
  }
  if (tbut->prev != NULL)
  {
    tbut->ix = tbut->prev->ix;
    tbut->iy = tbut->prev->iy;
    tbut->iw = tbut->prev->iw;
    tbut->ih = tbut->prev->ih;
    tbut->acolor = tbut->prev->acolor;
    tbut->icolor = tbut->prev->icolor;
    tbut->radius = tbut->prev->radius;
    tbut->typ = tbut->prev->typ;
    tbut->off_action_id = tbut->prev->off_action_id + 1;
  }
  if (desktop == NULL)
  {
    desktop = tbut;
    RexPrintf((char *) "\n DESTOP == NULL");
  }
  else
    desktop->next = tbut;
  return;
}

touch_btn *DesktopAddTouchBtn()
{
  touch_btn *tbut, *dprev = desktop;
  int z = 0;
  tbut = desktop;
  RexPrintf((char *) "\nTouch Butoon ADD");
  if (tbut != NULL)
  {
    while (tbut->prev != NULL)
      tbut = tbut->prev;
    while (tbut->next != NULL)
    {
      tbut = tbut->next;
      z++;
    }
    RexPrintf((char *) "\n Found %d buttons", z);
    tbut->next = new touch_btn;
    if (tbut->next == NULL)
    {
      RexPrintf((char *) "\n\nCannot create Button !!!");
      return NULL;
    }
    tbut->next->prev = tbut;
    tbut = tbut->next;
    tbut->ix = tbut->prev->ix;
    tbut->iy = tbut->prev->iy;
    tbut->iw = tbut->prev->iw;
    tbut->ih = tbut->prev->ih;
    tbut->acolor = tbut->prev->acolor;
    tbut->icolor = tbut->prev->icolor;
    tbut->radius = tbut->prev->radius;
    tbut->typ = tbut->prev->typ;
    tbut->off_action_id = tbut->prev->off_action_id + 1;

    RexPrintf((char *) "\nTouch Butoon NEU");
  }
  else
  {
    desktop = new touch_btn;
    tbut = desktop;
    RexPrintf((char *) "\nTouch Butoon ERSTE");
  }
  if (desktop == NULL)
  {
    RexPrintf((char *) "\n DESTOP == NULL");
  }
  // else dprev->next=tbut;
  return tbut;
}

touch_btn *DesktopAddTouchBtn(int ix, int iy, int iw, int ih, int color_active, int color_inactive)
{
  touch_btn *tbut = DesktopAddTouchBtn();

  tbut->ix = ix;
  tbut->iy = iy;
  tbut->iw = iw;
  tbut->ih = ih;
  tbut->acolor = color_active;
  tbut->icolor = color_inactive;
  return tbut;
}

touch_btn *DesktopAddTouchBtn(char *name, int typ, int action_id, int off_action_id, int ix, int iy, int iw, int ih, int color_active, int color_inactive, int tcolor, int tsize)
{
  touch_btn *tbut = DesktopAddTouchBtn();

  tbut->ix = ix;
  tbut->iy = iy;
  tbut->iw = iw;
  tbut->ih = ih;
  tbut->acolor = color_active;
  tbut->icolor = color_inactive;
  tbut->itcolor = tcolor;
  strncpy(tbut->itext, name, 11);
  tbut->typ = typ;
  tbut->action_id = action_id;
  tbut->off_action_id = off_action_id;
  tbut->itsize = tsize;
  return tbut;
}

bool DesktopRemoveTouchBtns()
{
  RexPrintfln((char *) "\nLösche Touchbuttondatei");
  return (LittleFS.remove("/desktop.cfg"));

} // delete

bool DesktopLoadTouchBtn()
{
  touch_btn *aprev;
  File configFile = LittleFS.open("/desktop.cfg", "r");
  RexPrintfln((char *) "\nLAde Touchbutton");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open TouchButton Config.");
    return FALSE;
  }
  // Read content from config file.
  RexPrintf((char *) "\rRead Button Config");
  int lengi = sizeof(touch_btn);
  touch_btn *anfang = desktop;
  if (anfang != NULL) // Delete old Buttons execpt first
  {
    while (anfang->next != NULL)
      anfang = anfang->next;
    while (anfang->prev != NULL)
    {
      anfang = anfang->prev;
      delete anfang->next;
      anfang->next = NULL;
    }
  }
  else
  {
    desktop = new touch_btn;
    anfang = desktop;
  }

  // while(anfang->prev != NULL) anfang=anfang->prev;
  aprev = anfang->prev;
  int zaehl = 0;
  while (configFile.read((byte *)anfang, lengi))
  {
    anfang->prev = aprev;
    anfang->next = new touch_btn;
    aprev = anfang;
    anfang->next->prev = anfang;
    anfang = anfang->next;
    zaehl++;
    RexPrintf((char *) "\nLese Button %d", zaehl);
  }
  // anfang->prev=aprev;
  if (zaehl)
  {
    anfang = aprev;
    delete anfang->next;
    anfang->next = NULL;
    desktop = anfang;
  }
  else
  {
    delete desktop;
    desktop = NULL;
    configFile.close();
    return false;
  }
  configFile.close();
  repaint_buttons = 1;
  return true;
} // load

bool DesktopSendTextToRemote(int ix, int iy, int iw, int ih, int itsize, int itcolor, char *itext)
{

  ext_i2c_data dataset;
  dataset.xpos = ix;
  dataset.ypos = iy;
  dataset.len = iw;
  dataset.wid = ih;
  dataset.actionid = 0;
  dataset.bgcolor = REM_RED;
  dataset.tcolor = itcolor;
  dataset.tzize = itsize;
  dataset.type = EXDATA_TEXT;
  dataset.nummer = 0;
  dataset.text[0] = 0;
  I2C_write_client_text(&dataset, itext);
  if (logmodus)
  {
    RexPrintfln((char *) "Text Send to remote");
    RexPrintfln(itext);
  }
  return true;
}

bool DesktopSendButtonsToRemote()
{
  touch_btn *dtemp = desktop;
  if (dtemp == NULL)
    return 0;
  while (dtemp->prev != NULL)
    dtemp = dtemp->prev;
  int goon = 0;
  do
  {
    ext_i2c_data dataset;
    dataset.xpos = dtemp->ix;
    dataset.ypos = dtemp->iy;
    dataset.len = dtemp->iw;
    dataset.wid = dtemp->ih;
    dataset.actionid = dtemp->action_id;
    dataset.bgcolor = dtemp->icolor;
    dataset.tcolor = dtemp->itcolor;
    dataset.tzize = dtemp->itsize;
    dataset.type = EXDATA_BUTTON;
    dataset.nummer = goon++;
    strncpy(dataset.text, dtemp->itext, 10);
    I2C_write_client(&dataset);
    delay(20);
    if (dtemp->next != NULL)
      dtemp = dtemp->next;
    else
      goon = 0;
  } while (goon);
  if (logmodus)
    RexPrintfln((char *) "\nButtons Send to remote");
  // DesktopSendTextToRemote(10,10,30,30,REM_YELLOW,REM_RED,"12345678901234567890123456789012345");
  return true;
}

bool DesktopSaveTouchBtn()
{
  // Open config file for writing.
#if eTFT_DEVICE == eI2C_REMOTE_TFT
  DesktopSendButtonsToRemote();
#endif
  if (desktop == NULL)
    return false;
  touch_btn *desk = desktop;
  File configFile = LittleFS.open("/desktop.cfg", "w");
  int lengi = sizeof(touch_btn);
  //  touch_btn *anfang = desktop;

  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open TOCUBUTTON Config file for writing");
    return false;
  }
  while (desk->prev != NULL)
    desk = desk->prev;
  int goon = 0;
  do
  {
    configFile.write((byte *)desk, lengi);
    if (desk->next != NULL)
      desk = desk->next;
    else
      goon = 0;
  } while (goon);
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Button saved");
  return true;
}

int repaint_buttons = 0;

#if eTFT_DEVICE != NODISPLAY && BUILD_SYS != SYS_WEBRADIO && eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eC3OLED && eTFT_DEVICE != eJC4880

#include <Arduino.h>
#include <SD.h>
#ifdef ARDUINO_ARCH_ESP32
#include <LittleFS.h>
#include <HTTPClient.h>
#include <stdio.h>
#include <LovyanGFX.hpp>
SPIClass hSPI(HSPI); // define SPI port to be used by TFT_eTouch

#else
#include <ESP8266HTTPClient.h>
#include <stdio.h>
#include <LovyanGFX.hpp>

#endif

// #include <Arduino.h>
uint16_t dattel[8]; // Touch cailibration data

int image_width = 33;
int image_height = 31;
#include <stdio.h>
// #include "tft_device.h"
LGFX tft;

/*
 *#define EN_TOUCH  digitalWrite(ETOUCH_CS,LOW)
#define DIS_TOUCH  digitalWrite(ETOUCH_CS,HIGH)
#define EN_TFT  digitalWrite(tft_cs,LOW)
#define DIS_TFT  digitalWrite(tft_cs,HIGH)
*/
#define EN_TOUCH \
  {              \
  }
#define DIS_TOUCH \
  {               \
  }
#define EN_TFT \
  {            \
  }
#define DIS_TFT \
  {             \
  }
#define EN_SD digitalWrite(sd_cs, LOW)
#define DIS_SD digitalWrite(sd_cs, HIGH)

#include <Time.h>

#define LINE_THICKNESS 3
void paint_mask()
{
  int x = 0;
  tft.setColor(TFT_DARKGREEN);
  // Rahmen
  for (x = 320; x < LINE_THICKNESS; x++)
    tft.drawRect(x, x, TFT_WIDTH - (x * 2), TFT_HEIGHT - (x * 2));
}

// int repaint_buttons = 0;

// SPIClass hSPI(HSPI);//define SPI port to be used by TFT_eTouch, not used by all displays

#if eTFT_DEVICE == eTFT430 //||  eTFT_DEVICE == eTFT700 ||  eTFT_DEVICE == eTFT480     /// Touch didnt work correct , try external driver
#include <TAMC_GT911.h>
#include <lgfx/v1/lgfx_filesystem_support.hpp>
// These defines are for a low cost ESP32 LCD board with the GT911 touch controller
#if eTFT_DEVICE == eTFT430
#define TOUCH_MULTI_X 1.66
#define TOUCH_MULTI_Y 1.77
#define TOUCH_SDA 19
#define TOUCH_SCL 20
#define TOUCH_INT 18
#define TOUCH_RST 38
#define TOUCH_WIDTH 800
#define TOUCH_HEIGHT 480
#elif eTFT_DEVICE == eTFT700
#define TOUCH_MULTI_X 1
#define TOUCH_MULTI_Y 1
#define TOUCH_SDA 19
#define TOUCH_SCL 20
#define TOUCH_INT 18
#define TOUCH_RST 38
#define TOUCH_WIDTH 800
#define TOUCH_HEIGHT 480
#elif eTFT_DEVICE == eTFT480 // USE build in instead NOW
#define TOUCH_SDA GPIO_NUM_19
#define TOUCH_SCL GPIO_NUM_45
#define TOUCH_INT GPIO_NUM_NC
#define TOUCH_RST GPIO_NUM_NC
#define TOUCH_WIDTH 480
#define TOUCH_HEIGHT 480
#define TOUCH_MULTI_X 1
#define TOUCH_MULTI_Y 1
#endif

TAMC_GT911 ts = TAMC_GT911(TOUCH_SDA, TOUCH_SCL, TOUCH_INT, TOUCH_RST, TOUCH_WIDTH, TOUCH_HEIGHT);

void gt911_setup()
{
  ts.begin();
  ts.setRotation(ROTATION_INVERTED);
  ts.setResolution(TOUCH_WIDTH, TOUCH_HEIGHT);
}

bool gt911_getTouch(uint32_t *x, uint32_t *y) // Multitouch 5 point . 1 touch point as result
{
  ts.read();
  if (ts.isTouched)
  {
    /*    for (int i=0; i<ts.touches; i++)
        {
          RexPrintf((char *) "Touch ");RexPrintf(i+1);RexPrintf((char *) ": ");;
          RexPrintf((char *) "  x: ");RexPrintf((int) ts.points[i].x*1.66);
          RexPrintf((char *) "  y: ");RexPrintf((int) ts.points[i].y*1.77);
          RexPrintf((char *) "  size: ");RexPrintfln(ts.points[i].size);

        } // for each touch point
        */

    *x = ts.points[0].x * TOUCH_MULTI_X;
    *y = ts.points[0].y * TOUCH_MULTI_Y;
    return true;
  }
  return false;
} /* loop() */

bool gt911_getTouch(int32_t *x, int32_t *y, int32_t nr) // Multitouch 5 point . 1 touch point as result
{
  ts.read();
  if (ts.isTouched)
  {
    /*    for (int i=0; i<ts.touches; i++)
        {
          RexPrintf((char *) "Touch ");RexPrintf(i+1);RexPrintf((char *) ": ");;
          RexPrintf((char *) "  x: ");RexPrintf((int) ts.points[i].x*1.66);
          RexPrintf((char *) "  y: ");RexPrintf((int) ts.points[i].y*1.77);
          RexPrintf((char *) "  size: ");RexPrintfln(ts.points[i].size);

        } // for each touch point
        */
    if (nr < 6)
    {
      *x = ts.points[0].x * TOUCH_MULTI_X;
      *y = ts.points[0].y * TOUCH_MULTI_Y;
    }
    return true;
  }
  return false;
} /* loop() */

uint32_t gt911_getTouchU32(uint32_t *x, uint32_t *y) // Multitouch 5 point . 1 touch point as result  /// FOR GAME
{
  ts.read();
  if (ts.isTouched)
  {
    /*    for (int i=0; i<ts.touches; i++)
        {
          RexPrintf((char *) "Touch ");RexPrintf(i+1);RexPrintf((char *) ": ");;
          RexPrintf((char *) "  x: ");RexPrintf((int) ts.points[i].x*1.66);
          RexPrintf((char *) "  y: ");RexPrintf((int) ts.points[i].y*1.77);
          RexPrintf((char *) "  size: ");RexPrintfln(ts.points[i].size);

        } // for each touch point
        */

    *x = ts.points[0].x * TOUCH_MULTI_X;
    *y = ts.points[0].y * TOUCH_MULTI_Y;
    return ts.touches;
  }
  return 0;
} /* loop() */

#endif

uint32_t f_height, f_width;
byte fontsize;

void touch_init()
{
  DesktopLoadTouchBtn();
}

void PaintDesktopBtn( touch_btn *touchi)
{
  int z1 = 0;
  if (touchi == NULL) return;
  tft.startWrite();
  tft.setRotation(tft_rotation);
    // if (bitRead(touchi->istate, BUTTON_IS_ON))
    //  if(touchi->ix + touchi->iw > TFT_WIDTH || touchi->iy + touchi->ih > TFT_HEIGHT
    if (bitRead(touchi->istate, BUTTON_IS_ON))
    {
      tft.fillRoundRect(touchi->ix, touchi->iy, touchi->iw, touchi->ih, touchi->radius, touchi->acolor);
    }
    else
    {
      tft.fillRoundRect(touchi->ix, touchi->iy, touchi->iw, touchi->ih, touchi->radius, touchi->icolor);
    }
    tft.drawRoundRect(touchi->ix, touchi->iy, touchi->iw, touchi->ih, touchi->radius, TFT_BLACK);
    tft.setTextColor(touchi->itcolor);
    tft.setTextSize(touchi->itsize);
    tft.setCursor(touchi->ix + 2, (touchi->iy + (touchi->ih / 2) - 2));
    tft.println(touchi->itext);
  
  tft.endWrite();
}


void DrawDesktopBtn(int num)
{
  int z1 = 0;
  if (desktop == NULL)
    return;
  touch_btn *touchi = desktop;
  while (touchi->prev != NULL)
    touchi = touchi->prev;
  while (touchi->next != NULL && num != z1)
  {
    touchi = touchi->next;
    z1++;
    RexPrintf((char *) "Suche Nummer Button %d num - z= %d", num, z1);
  }

  if (num == z1)
  {
    PaintDesktopBtn(touchi);
  }

}

void DrawSetBtnState(int num, int state)
{
  int z1 = 0;
  if (desktop == NULL)
    return;
  touch_btn *touchi = desktop;
  while (touchi->prev != NULL)
    touchi = touchi->prev;
  while (touchi->next != NULL && num != z1)
  {
    touchi = touchi->next;
    z1++;
  }
  RexPrintf((char *) "Suche Nummer Button %d num - z= %d", num, z1);
  if (num == z1)
  {
    if (state == ACTIVE_STATE)
      bitSet(touchi->istate, BUTTON_IS_ON);
    else
      bitClear(touchi->istate, BUTTON_IS_ON);
  }
}

void DrawDesktopBtn(touch_btn *touchi)
{
  PaintDesktopBtn(touchi);
}

void DesktopTouchBtn()
{
  if (desktop == NULL)
    return;
  touch_btn *touchi = desktop;
  if (repaint_buttons)
  {
    int ll = 0;
    tft.startWrite();
    tft.setRotation(tft_rotation);
    while (touchi->prev != NULL)
      touchi = touchi->prev;
    int goon = 1;
    do
    {
#if BUILD_SYS == SYS_SOLAR276767 // Check Active Relais State
      if (pinmode[ll] == ACTIVE_STATE)
      {
        bitSet(touchi->istate, BUTTON_IS_ON);
      }
      else
      {
        bitClear(touchi->istate, BUTTON_IS_ON);
      }

#endif
      if (bitRead(touchi->istate, BUTTON_IS_ON))
      {
        tft.fillRoundRect(touchi->ix, touchi->iy, touchi->iw, touchi->ih, touchi->radius, touchi->acolor);
      }
      else
      {
        tft.fillRoundRect(touchi->ix, touchi->iy, touchi->iw, touchi->ih, touchi->radius, touchi->icolor);
      }

      tft.drawRoundRect(touchi->ix, touchi->iy, touchi->iw, touchi->ih, touchi->radius, TFT_BLACK);
      tft.setTextColor(touchi->itcolor);
      tft.setTextSize(touchi->itsize);
      tft.setCursor(touchi->ix + 2, (touchi->iy + (touchi->ih / 2) - 2));
      tft.println(touchi->itext);
      if (touchi->next != NULL)
        touchi = touchi->next;
      else
        goon = 0;
    } while (goon);
    tft.endWrite();
  }
  // repaint_buttons = 0;
}

#define TEXT_LEN 30
int font_h, font_w;

void tft_temp()
{

  static float otemp[MAX_1WIRE_DEVICES];
  if (!bitRead64(station_config, CONFIG_HAS_1WIRE))
    return;
  if (onewires_found)
  {
    char dumsel[12];
    float ttemp;
    int xx1 = 3, xx2 = 2;
    tft.startWrite();
    tft.setTextSize(2);
    tft.setRotation(tft_rotation);
    for (int f = 0; f < onewires_found; f++)
    {
      if (otemp[f] != onewirepool[f].messwert || repaint_buttons)
      {
        otemp[f] = onewirepool[f].messwert;
        ttemp = onewirepool[f].messwert;
        if (ttemp <= 0)
        {
          tft.setTextColor(TFT_BLUE);
          ttemp *= -1;
        }
        else if (ttemp <= 40)
          tft.setTextColor(TFT_GREEN);
        else
          tft.setTextColor(TFT_RED);
        dtostrf(ttemp, 0, 1, dumsel);
        tft.fillRect(244, xx2, 50, 24, TFT_BLACK);
        tft.setCursor(246, xx1);
        tft.printf(dumsel);
      }
    }
    tft.endWrite();
  }
}

#define F_WID 57

void tft_externtemp(int x = 3, int y = 23, int size = 2)
{
  static float otemp = 0;
  if (otemp == extern_temp && !redraw_watch)
    return;
  otemp = extern_temp;
  char dumsel[20];
  int collo;
  if (extern_temp <= 0)
    collo = TFT_BLUE;
  else if (extern_temp < 10)
    collo = TFT_GREENYELLOW;
  else if (extern_temp < 28)
    collo = TFT_GREEN;
  else if (extern_temp < 35)
    collo = TFT_YELLOW;
  else
    collo = TFT_RED;

  tft.startWrite();
  sprintf(dumsel, "Out: %2.2f°", extern_temp);
  tft_value_output(x, y, TFT_BLACK, collo, TFT_GOLD, 2, dumsel);

  tft.endWrite();
}

void tft_interntemp(int x = 3, int y = 3, int size = 2)
{
  static float otemp = 0;
  if (otemp == intern_temp && !redraw_watch)
    return;
  otemp = intern_temp;
  char dumsel[20];
  int collo;
  if (intern_temp <= 0)
    collo = TFT_BLUE;
  else if (intern_temp < 10)
    collo = TFT_GREENYELLOW;
  else if (intern_temp < 28)
    collo = TFT_GREEN;
  else if (intern_temp < 35)
    collo = TFT_YELLOW;
  else
    collo = TFT_RED;
  tft.startWrite();
  sprintf(dumsel, "IN : %2.2f°", intern_temp);
  tft_value_output(x, y, TFT_BLACK, collo, TFT_GOLD, 2, dumsel);

  tft.endWrite();
}

void tft_externtemp_old()
{
  char dumsel[8];
  int xx1 = f_height - 54, xx2 = xx1 - 3;
  tft.startWrite();

  tft.setTextSize(3);
  tft.setRotation(tft_rotation);

  // tft.setTextColor(TFT_WHITE);
  tft.fillRect(200, xx2, 120, 23, TFT_BROWN);
  if (extern_temp < 10)
    sprintf(dumsel, "O:%2.1f", extern_temp);
  else
    sprintf(dumsel, "O:%2.1f", extern_temp);
  tft.setCursor(202, xx1);
  if (extern_temp <= 0)
    tft.setTextColor(TFT_BLUE);
  else if (extern_temp <= 40)
    tft.setTextColor(TFT_GREEN);
  else
    tft.setTextColor(TFT_RED);
  tft.print(dumsel);
  tft.endWrite();
}

void tft_interntemp_old()
{
  char dumsel[8];
  int xx1 = f_height - 24, xx2 = xx1 - 3;
  tft.startWrite();

  tft.setTextSize(3);
  tft.setRotation(tft_rotation);

  // tft.setTextColor(TFT_WHITE);
  tft.fillRect(200, xx2, 120, 23, TFT_BROWN);
  if (intern_temp < 10)
    sprintf(dumsel, "I:%2.1f", intern_temp);
  else
    sprintf(dumsel, "I:%2.1f", intern_temp);
  tft.setCursor(202, xx1);
  if (intern_temp <= 0)
    tft.setTextColor(TFT_BLUE);
  else if (intern_temp <= 40)
    tft.setTextColor(TFT_GREEN);
  else
    tft.setTextColor(TFT_RED);
  tft.print(dumsel);
  tft.endWrite();
}

void tft_clock_klein(int size = 2)
{
  char dumsel[20];

  static int omin = 255, ohour = 255, osec = 255, oday = 255, omonth = 255;
  static long oyear = 0;
  int xstart = 3, ystart;
  int dum;
  dum = seconds();
  if (dum == osec)
    return;
  osec = dum;
  // tft.setCursor(0, 0);
  tft.startWrite();
  tft.setTextSize(size);
  ystart = (tft.height() - tft.fontHeight()) - 7;
  if (eTFT_DEVICE == eTDISPLAY_114)
    xstart += 12;
  sprintf(dumsel, "%.2d:%.2d:%.2d", hours(), minutes(), dum);
  tft_value_output(xstart, ystart, TFT_GOLD, TFT_DARKGRAY, TFT_NAVY, 2, dumsel);

  if (oday != days() || omonth != months() || oyear != years() || repaint_buttons)
  {
    // tft.setFont(&FreeSerif9pt7b);
    oday = days();
    omonth = months();
    oyear = years();
    sprintf(dumsel, "%.2d.%.2d.%d", oday, omonth, oyear);
    if (eTFT_DEVICE == eTDISPLAY_114)
      xstart -= 10;
    tft_value_output(xstart, (ystart - tft.fontHeight()) - 4, TFT_GOLD, TFT_DARKGRAY, TFT_NAVY, 2, dumsel);
    //   tft.setFont(&FreeMonoBoldOblique24pt7b);
  }
  tft.endWrite();
}

void bally()
{
  static uint16_t olx, oly;
}

void tft_clock()
{

  char dumsel[20];

  static int omin = 255, ohour = 255, osec = 255;
  static int oday = 255, omonth = 255;
  static long oyear = 0;
  // int xx1 = 216, xx2 = 214;
  int xx1 = tft.height() - 24, xx2 = xx1 - 2;

  int dum;
  dum = seconds();
  if (dum == osec)
    return;
  osec = dum;
  tft.startWrite();
  tft.setTextSize(3);
  tft.setRotation(tft_rotation);

  tft.setTextColor(TFT_WHITE);
  tft.fillRect(142, xx2, F_WID - 10, TEXT_LEN, TFT_BLUE);
  dum = seconds();
  if (dum < 10)
    sprintf(dumsel, "0%d", seconds());
  else
    sprintf(dumsel, "%2d", seconds());
  tft.setCursor(144, xx1);
  tft.setTextColor(TFT_WHITE);
  tft.print(dumsel);
  if (omin != minutes() || repaint_buttons || redraw_watch)
  {
    omin = minutes();
    tft.fillRect(74, xx2, F_WID, TEXT_LEN, TFT_BLUE);
    if (omin < 10)
      sprintf(dumsel, "0%d:", omin);
    else
      sprintf(dumsel, "%2d:", omin);
    tft.setCursor(76, xx1);
    tft.setTextColor(TFT_WHITE);
    tft.print(dumsel);
    //   tft.setCursor(128, xx1);
    //   tft.print(":");
  }
  if (ohour != hours() || repaint_buttons || redraw_watch)
  {
    ohour = hours();
    tft.fillRect(6, xx2, F_WID, TEXT_LEN, TFT_BLUE);
    if (ohour < 10)
      sprintf(dumsel, "0%d:", ohour);
    else
      sprintf(dumsel, "%2d:", ohour);
    tft.setCursor(10, xx1);
    tft.setTextColor(TFT_WHITE);
    tft.print(dumsel);
    //    tft.setCursor(60, xx1);
    //    tft.print(":");
  }
  if (oday != days() || omonth != months() || oyear != years() || repaint_buttons || redraw_watch)
  {
    // tft.setFont(&FreeSerif9pt7b);
    oday = days();
    omonth = months();
    oyear = years();
    tft.fillRect(80, xx2 - 22, 110, 16, TFT_BLUE);
    tft.setTextSize(2);
    sprintf(dumsel, "%d.%d.%d", oday, omonth, oyear);
    tft.setCursor(82, xx1 - 22);

    tft.setTextColor(TFT_WHITE);
    tft.printf(dumsel);
    //   tft.setFont(&FreeMonoBoldOblique24pt7b);
  }
  tft.endWrite();
  redraw_watch = 0;
}

char one1[2][7];
#define TFT_BACKGROUND TFT_BLUE

void tft_onewires()
{
  char dumsel[7];
  tft.startWrite();

  tft.setTextSize(5);
  for (int x = 0; x < onewires_found && x < 2; x++)
  {
    double i_temp = onewirepool[x].messwert;
    tft.setCursor(20 + (x * 160), 60);
    tft.setTextColor(TFT_BACKGROUND);
    tft.print(one1[x]);
    if (i_temp <= 0)
      tft.setTextColor(TFT_BLACK);
    else if (i_temp <= 40)
      tft.setTextColor(TFT_GREEN);
    else
      tft.setTextColor(TFT_RED);
    if (i_temp < 10)
      sprintf(dumsel, "%2.1f", i_temp);
    else
      sprintf(dumsel, "%2.1f", i_temp);
    tft.print(dumsel);
    strcpy(one1[x], dumsel);
  }
  tft.endWrite();
}

void tft_big_clock()
{

  char dumsel[20];

  static int omin = 255, ohour = 255, osec = 255;
  static int oday = 255, omonth = 255;
  static long oyear = 0;
  // int xx1 = 216, xx2 = 214;
  //int xx1 = f_height - 24, xx2 = f_height - 26;
  int xx1=TFT_HEIGHT-80, xx2=xx1+2;
  int dum;
  dum = seconds();
  if (dum == osec)
    return;
  tft_externtemp();
  tft_interntemp();
  // if(onewires_found) tft_onewires(); // Abfreage Intern Temp
  osec = dum;
  tft.startWrite();
  tft.setTextSize(3);
  tft.setRotation(tft_rotation);

  tft.setTextColor(TFT_WHITE);
  tft.fillRect(142, xx2, F_WID - 10, TEXT_LEN, TFT_BLUE);
  dum = seconds();
  if (dum < 10)
    sprintf(dumsel, "0%d", seconds());
  else
    sprintf(dumsel, "%2d", seconds());
  tft.setCursor(144, xx1);
  tft.setTextColor(TFT_WHITE);
  tft.print(dumsel);
  if (omin != minutes() || repaint_buttons || redraw_watch)
  {
    omin = minutes();
    tft.fillRect(74, xx2, F_WID, TEXT_LEN, TFT_BLUE);
    if (omin < 10)
      sprintf(dumsel, "0%d:", omin);
    else
      sprintf(dumsel, "%2d:", omin);
    tft.setCursor(76, xx1);
    tft.setTextColor(TFT_WHITE);
    tft.print(dumsel);
    //   tft.setCursor(128, xx1);
    //   tft.print(":");
  }
  if (ohour != hours() || repaint_buttons || redraw_watch)
  {
    ohour = hours();
    tft.fillRect(6, xx2, F_WID, TEXT_LEN, TFT_BLUE);
    if (ohour < 10)
      sprintf(dumsel, "0%d:", ohour);
    else
      sprintf(dumsel, "%2d:", ohour);
    tft.setCursor(10, xx1);
    tft.setTextColor(TFT_WHITE);
    tft.print(dumsel);
    //    tft.setCursor(60, xx1);
    //    tft.print(":");
  }
  if (oday != days() || omonth != months() || oyear != years() || repaint_buttons || redraw_watch)
  {
    // tft.setFont(&FreeSerif9pt7b);
    oday = days();
    omonth = months();
    oyear = years();
    tft.fillRect(80, xx2 - 22, 110, 16, TFT_BLUE);
    tft.setTextSize(2);
    sprintf(dumsel, "%d.%d.%d", oday, omonth, oyear);
    tft.setCursor(82, xx1 - 22);

    tft.setTextColor(TFT_WHITE);
    tft.printf(dumsel);
    //   tft.setFont(&FreeMonoBoldOblique24pt7b);
  }
  tft.endWrite();
  redraw_watch = 0;

}

#include "Font72x53rle.h"

void tft_jumbo_clock(int x1, int y1, int size, int color, int bg) // Start X POs, beginning with "Second" field
{

  char dumsel[20];

  int dum = seconds();
  if (dum == osec && !redraw_watch) return;
  static int omin = 255, ohour = 255, osec = 255;
  static int oday = 255, omonth = 255;
  static long oyear = 0;
  // int xx1 = 216, xx2 = 214;
  tft.startWrite();
  tft.setFont(&fonts::Font7);
  tft.setTextSize(size);
  tft.endWrite();
  int th = 48 * size, tw = 24 * size;
  // int th=tft.fontHeight(), tw=tft.fontWidth();
  int x2, xx1 = y1 + 2, xx2 = y1;
  // RexPrintf((char *) " TH: %d TW:%d    ",th,tw);
  //   tft_externtemp(); tft_interntemp();
  osec = dum;
  tft.startWrite();
  tft.setTextColor(color);
  tft.setRotation(tft_rotation);
  tft.fillRect(x1, xx2, tw * 2.6, th, bg);
  if (dum < 10)
    sprintf(dumsel, "0%d", seconds());
  else
    sprintf(dumsel, "%2d", seconds());
  tft.setCursor(x1 + 2, xx1);
  tft.print(dumsel);
  if (omin != minutes() || repaint_buttons || redraw_watch)
  {
    omin = minutes();
    x2 = x1 - ((tw * 3) + 5);
    tft.fillRect(x2, xx2, tw * 2.6, th, bg);
    if (omin < 10)
      sprintf(dumsel, "0%d:", omin);
    else
      sprintf(dumsel, "%2d:", omin);
    tft.setCursor(x2 + 2, xx1);
    tft.print(dumsel);
    //   tft.setCursor(128, xx1);
    //   tft.print(":");
  }
  if (ohour != hours() || repaint_buttons || redraw_watch)
  {
    x2 -= ((tw * 3) + 5);
    ohour = hours();
    tft.fillRect(x2, xx2, tw * 2.6, th, bg);
    if (ohour < 10)
      sprintf(dumsel, "0%d:", ohour);
    else
      sprintf(dumsel, "%2d:", ohour);
    tft.setCursor(x2 + 2, xx1);
    tft.print(dumsel);
    //    tft.setCursor(60, xx1);
    //    tft.print(":");
  }
  tft.setFont(&fonts::Font0);
  if (oday != days() || omonth != months() || oyear != years() || repaint_buttons || redraw_watch)
  {
    // tft.setFont(&FreeSerif9pt7b);
    oday = days();
    omonth = months();
    oyear = years();
    tft.fillRect((tft.width() / 2) - 42, xx2 - 22, 110, 16, TFT_BLUE);
    tft.setTextSize(2);
    sprintf(dumsel, "%d.%d.%d", oday, omonth, oyear);
    tft.setCursor((tft.width() / 2) - 40, xx1 - 22);

    tft.setTextColor(TFT_GOLD);
    tft.printf(dumsel);
    //   tft.setFont(&FreeMonoBoldOblique24pt7b);
  }
  tft.endWrite();

  redraw_watch = 0;
}

#define by_pos 5
#define ty_pos by_pos + 1
int desk_buttons;

touch_btn *check_field(int x, int y)
{

  int is_found = 0;
  touch_btn *touchi = desktop;
  // sprintf(buffer, "Touch %d : %d\n", x, y);
  RexPrintf((char *) "Touch %d : %d\n", x, y);
  if (touchi == NULL)
    return NULL;
  while (touchi->prev != NULL)
    touchi = touchi->prev;
  int z = 0;
  if (prell_cntdwn + 500 < millis())
  {
    do
    {
      if ((x > touchi->ix) && (x < (touchi->ix + touchi->iw)))
      {
        if ((y > touchi->iy) && (y <= (touchi->iy + touchi->ih)))
        {
          RexPrintfln((char *) "Button hit ");
          if (bitRead(touchi->istate, BUTTON_IS_ON))
          {
            bitClear(touchi->istate, BUTTON_IS_ON);
          }
          else
          {
            bitSet(touchi->istate, BUTTON_IS_ON);
          }
          is_found = 1;
          prell_cntdwn = millis();
        }
      }
      if (touchi->next != NULL && !is_found)
      {
        touchi = touchi->next;
        z++;
      }
      else if (!is_found)
        is_found = 2;
    } while (!is_found);
    if (is_found == 1)
    {
      //    DrawDesktopBtn(touchi); // DrawTouchBtn
      //  repaint_buttons = 1;
      return touchi;
    }
    else
      return NULL;
  }
  return NULL;
}

float oprintables[ACTIVE_ADCS];

void tft_text(int tsize, int ix, int iy, char *itext, int icolor)
{
  tft.startWrite();
  tft.setTextSize(tsize);
  tft.setCursor(ix, iy);
  tft.setTextColor(icolor);
  tft.println(itext);
  tft.endWrite();
}

void print_adcs()
{
  char dumsel[10];
  tft.startWrite();
  tft.setRotation(tft_rotation);

  tft.setTextSize(3);
  for (int a_ch = 0; a_ch < ACTIVE_ADCS; a_ch++)
  {
    if ((oprintables[a_ch] + 0.1) < analog_printables[a_ch] || (oprintables[a_ch] - 0.1) > analog_printables[a_ch])
    {
      oprintables[a_ch] = analog_printables[a_ch];
      switch (a_ch)
      {
      case 0:
      case 1:
      case 2:
      case 6:
        sprintf(dumsel, "%02.1f", analog_printables[a_ch]);
        tft.fillRect(3, by_pos + (a_ch * 24), 86, 20, TFT_YELLOW);
        tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);

        break;

      case 3:
      case 4:
      case 5:
      case 7:
        sprintf(dumsel, "%02.1f", analog_printables[a_ch]);
        tft.fillRect(3, by_pos + (a_ch * 24), 86, 20, TFT_YELLOW);
        tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);
        break;

      default:
        break;
      }
    }
  }
  tft.endWrite();
}

void iniprint_adcs()
{
  char dumsel[20];
  tft.startWrite();
  tft.setRotation(tft_rotation);

  tft.setTextSize(2);
  for (int a_ch = 0; a_ch < ACTIVE_ADCS; a_ch++)
  {
    oprintables[a_ch] = analog_printables[a_ch];
    RexPrintfln(a_ch);
    switch (a_ch)
    {
    case 0:
      sprintf(dumsel, "00.0 A Bat", analog_printables[a_ch]);
      tft.fillRect(3, by_pos + (a_ch * 24), 240, 20, TFT_YELLOW);
      tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);

      break;

    case 1:
      sprintf(dumsel, "00.0 A INV", analog_printables[a_ch]);
      tft.fillRect(3, by_pos + (a_ch * 24), 240, 20, TFT_YELLOW);
      tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);

      break;

    case 2:
      sprintf(dumsel, "00.0 A PANEL", analog_printables[a_ch]);
      tft.fillRect(3, by_pos + (a_ch * 24), 240, 20, TFT_YELLOW);
      tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);

      break;

    case 3:
      sprintf(dumsel, "00.0 A Inverter", analog_printables[a_ch]);
      tft.fillRect(3, by_pos + (a_ch * 24), 240, 20, TFT_YELLOW);
      tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);
      break;
    case 4:
      sprintf(dumsel, "00.0 V BAT", analog_printables[a_ch]);
      tft.fillRect(3, by_pos + (a_ch * 24), 240, 20, TFT_YELLOW);
      tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);
      break;

    case 5:
      sprintf(dumsel, "00.0 V BAT1", analog_printables[a_ch]);
      tft.fillRect(3, by_pos + (a_ch * 24), 240, 20, TFT_YELLOW);
      tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);
      break;

    case 6:
      sprintf(dumsel, "00.0 V Bat2", analog_printables[a_ch]);
      tft.fillRect(3, by_pos + (a_ch * 24), 240, 20, TFT_YELLOW);
      tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);
      break;

    case 7:
      sprintf(dumsel, "00.0 V Panel", analog_printables[a_ch]);
      tft.fillRect(3, by_pos + (a_ch * 24), 240, 20, TFT_YELLOW);
      tft_text(3, 5, ty_pos + (a_ch * 24), dumsel, TFT_BLACK);
      break;

    default:
      /*       sprintf(dumsel, "%02.2f", analog_printables[a_ch]);
             tft.fillRect(3, 8 + (a_ch * 24), 86, 24, TFT_YELLOW);
             tft_text(3,5, 10 + (a_ch * 24), dumsel, TFT_BLACK);

             sprintf(dumsel, "%d", (int) analog_values[a_ch]);
             tft.fillRect(93, 8 + (a_ch * 24), 86, 24, TFT_YELLOW);
             tft_text(3,95, 10 + (a_ch * 24), dumsel, TFT_BLACK);*/
      break;
    }
  }
  RexPrintfln((char *) "DONE");
  tft.endWrite();
}

void init_buttons()
{
  char buff[12];
  RexPrintf((char *) "\n INIT BUUTON inside");
  for (int x = 0; x < MAX_BTN; x++)
  {

    sprintf(buff, "SW%d", x);
    DesktopAddTouchBtn(buff, TOUCH_SWITCH, RELAIS1_1_ON + x, RELAIS1_1_OFF + x, 255, 5 + (x * 30), 54, 24, TFT_RED, TFT_GREEN, TFT_BLACK, 2);
  }
  DesktopTouchBtn();
}

void redraw_buttons()
{
  for (int x = 0; x < MAX_BTN; x++)
  {
    DrawDesktopBtn(x);
  }
}

#define RGB565(r, g, b) ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | (((b) & 0xF8) >> 3))

void touch_cali()
{
  uint16_t fg = TFT_WHITE;
  uint16_t bg = TFT_BLACK;

  tft.calibrateTouch(dattel, fg, bg, std::max(tft.width(), tft.height()) >> 3);
}

bool SaveTouchCali()
{
  // Open config file for writing.

  File configFile = LittleFS.open("/touch.cfg", "wb");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open TOCHBUTTON Config file for writing");
    return false;
  }
  configFile.write((byte *)&dattel[0], sizeof(uint16_t) * 8);
  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Touch cali saved");
  return true;
}

bool LoadTouchCali()
{

  File configFile = LittleFS.open("/touch.cfg", "r");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open TouchCali Config.");
    return false;
  }
  // Read content from config file.
  RexPrintf((char *) "\rRead Button Calibration");
  int zaehl = 0;
  if (configFile.read((byte *)&dattel[0], sizeof(uint16_t) * 8) != (sizeof(uint16_t) * 8))
  {
    configFile.close();
    touch_cali();
    SaveTouchCali();
  }
  configFile.close();
  tft.setTouchCalibrate(dattel);
  return true;
} // load

void tft_helligkeit(int brwert)
{
  tft.startWrite();

  tft.setBrightness(brwert);
  tft_brightness = brwert;
  tft.endWrite();
}

#if !(USE_LVGL)
void tft_diashow() // jede Sekunde aufrufen oder anderen Zähler verwenden
{

  static int osi, fmode = 255;
#if BUILD_SYS == SYS_TTGO_TDISPLAY
  if (sleepmode == 2)
  {
    tft.startWrite();
    tft.sleep();
    tft.setBrightness(0);
    tft.endWrite();
    return;
  }
  else
    return;
#endif
#if eTFT_DEVICE != NODISPLAY && !defined ARDUINO_ARCH_ESP8266 && BUILD_SYS != SYS_ESP32_TDISPLAY
  if (fmode != filemode)
  {
    load_filelist();
    osi = 0;
    fmode = filemode;
  }
  if (bitRead64(station_config, CONFIG_HAS_TOUCH))
  {
    if (osi >= 60 && filelist.filecnt != 0 && (sleepmode || bitRead64(station_config, CONFIG_HAS_TOUCH)))
    {

      int x = random(0, filelist.filecnt);
      char filename[80];
      switch (filemode)
      {
      case 0:
        sprintf(filename, "http://%s%s%s", html_pic_url, URL_SUB_PATH, filelist.files[x]->filename);
        //        RexPrintf((char *) "\nState %d millis %d",statusi,millis());
        RexPrintf((char *) "\nTry to download %s", filename);
        if(strstr(filename,".jpg")) tft.drawJpgUrl(filename,0,0,TFT_WIDTH,(TFT_HEIGHT/3)*2,0,0,0.7,0.7); 
        break;

      case 1:
        sprintf(filename, "/%s", filelist.files[x]->filename);
        //        RexPrintf((char *) "\nState %d millis %d",statusi,millis());
        RexPrintf((char *) "\nTry to LOAD from SD %s", filename);
        if (strstr(filename, ".jpg")) tft.drawJpgFile(SD, filename);
        break;
      
      case 2:
        sprintf(filename, "/%s", filelist.files[x]->filename);
        //        RexPrintf((char *) "\nState %d millis %d",statusi,millis());
        RexPrintf((char *) "\nTry to load from LittleFS %s", filename);
        if (strstr(filename, ".jpg")) tft.drawJpgFile(LittleFS, filename);
        break;

      default:
        break;
      }
      redraw_watch = 1;
      osi = 0;
    }
    else
      osi++;

  }
#endif
}
#endif

#if (USE_LVGL)
#include "lvgl.h"
const unsigned int screenWidth = TFT_WIDTH;
const unsigned int screenHeight = TFT_HEIGHT;
const unsigned int lvBufferSize = screenWidth * screenHeight / 10 * (LV_COLOR_DEPTH / 8);
uint8_t lvBuffer[lvBufferSize];

bool lvgl_port_lock(int timeout_ms)
{
  return true;
}

void lvgl_port_unlock(void)
{

}

//static LGFX lcd;
void lovyan_lvgl_setup()
{


    // setting up LVGL
    lv_init();
    
#if LV_USE_LOG != 0
    lv_log_register_print_cb([]( lv_log_level_t level, const char * buf ) {
      LV_UNUSED(level);
      Serial.println(buf);
      Serial.flush();
    } );
#endif
    
    static auto *lvDisplay = lv_display_create(screenWidth, screenHeight);
    //lv_display_set_color_format(lvDisplay, LV_COLOR_FORMAT_RGB565);
    lv_display_set_color_format(lvDisplay, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(lvDisplay, [](lv_display_t* display, const lv_area_t* area, unsigned char* data) {
            uint32_t w = lv_area_get_width(area);
            uint32_t h = lv_area_get_height(area);
            lv_draw_sw_rgb565_swap(data, w*h);
            tft.pushImage(area->x1, area->y1, w, h, (uint16_t*)data);
            lv_display_flush_ready(display);
        });
    lv_display_set_buffers(lvDisplay, lvBuffer, nullptr, lvBufferSize, LV_DISPLAY_RENDER_MODE_PARTIAL);

    static auto *lvInput = lv_indev_create();
    lv_indev_set_type(lvInput, LV_INDEV_TYPE_POINTER); 
    lv_indev_set_read_cb(lvInput, [](lv_indev_t* dev, lv_indev_data_t* data) {
      uint16_t touchX, touchY;

      data->state = LV_INDEV_STATE_REL;

      if (tft.getTouch(&touchX, &touchY))
      {
          data->state = LV_INDEV_STATE_PR;
          data->point.x = touchX;
          data->point.y = touchY;
      }
    });
    lv_disp_set_rotation(lvDisplay,LV_DISPLAY_ROTATION_90);

    lv_obj_t *label = lv_label_create( lv_scr_act() );
    lv_label_set_text( label, "Hello Arduino, I'm LVGL! And You ???" );
    lv_obj_align( label, LV_ALIGN_CENTER, 0, 0 );
}

void lovyan_lvgl_loop()
{
    lv_task_handler(); 
    lv_tick_inc(5);
    delay(5);
}
#endif


bool DesktopReLoad()
{
  char dumsel[16];
  sprintf(dumsel, "/BG%d-%d.jpg", TFT_WIDTH, TFT_HEIGHT);
  tft.startWrite();
  tft.setRotation(tft_rotation);
  if (tft_rotation == 1 || tft_rotation == 3)
  {
    f_height = TFT_WIDTH;
    f_width = TFT_HEIGHT;
  }
  else
  {
    f_width = TFT_WIDTH;
    f_height = TFT_HEIGHT;
  }
  if (f_width <= 135)
    fontsize = 1;
  else if (f_width <= 240)
    fontsize = 2;
  else
    fontsize = 2;
  tft.setTextSize(fontsize);
  font_h = tft.fontHeight();
  font_w = tft.fontWidth();

#if BUILD_SYS == SYS_ESP32_TFT2424C
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);
#endif
tft.clearDisplay();
//  tft.fillScreen(TFT_BLUE);
 
#if BUILD_SYS == SYS_ESP32_TFT3248R || BUILD_SYS == SYS_ESP32S3_GMT020 || BUILD_SYS == SYS_ESP32_TFT4848C
  paint_mask();
  //tft.drawJpgFile(LittleFS, "/jungs1.jpg");
#elif BUILD_SYS == SYS_TTGO_TS_TFT_144 || BUILD_SYS == SYS_TTGO_TDISPLAY
  //  tft.drawJpgFile(LittleFS, String(dumsel));
  paint_mask();
  // tft.printf(" Running MAN ");
#elif STATIONTYP == ESP32_2432S028 && BUILD_SYS != SYS_SOLAR2
  tft.drawJpgFile(LittleFS, "/backgrd.jpg");
#elif BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C
  psram_reload_bg();
  paint_mask();
  tft.drawJpgFile(LittleFS, "/Luca800.jpg");
#elif eTFT_DEVICE == eSSD1306
  tft.setTextSize(2);
  tft.setCursor(0, f_height - 40);
  tft.println("OLED");
#elif eTFT_DEVICE == eC3OLED
  tft.setTextSize(2);
  tft.setCursor(0, f_height - 40);
  tft.println("OLED");
#elif BUILD_SYS == SYS_ESP32_TFT2424C
  tft.drawJpgFile(LittleFS, "/backgrd.jpg");
#endif
  if (BUILD_SYS == SYS_SOLAR2 || BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLARPUMPE)
  {
    RexPrintf((char *) "\n Init printadc");
    iniprint_adcs();
  }
  RexPrintf((char *) "\n TFT_RELOAD finished\n");
  tft.display();
  tft.endWrite();
  repaint_buttons = 1;
  // setup_clock();
  return true;
} // load

void tft_setup(void)
{
  RexPrintf((char *) "\n TFT_SETUP running\n");
  // if(tft != NULL) delete tft;
  // tft= new LGFX();
//  tft.initBus();
  tft.init();

//  tft.clearDisplay();

#if (USE_LVGL)
  lovyan_lvgl_setup();
#else
 //lovyan_lvgl_setup();
#endif
#if HAS_GAME == 1
  // fonts_setup();
  // font_loop();
#endif
  fontsize = 2; // set default FOntsize
#if (BUILD_SYS == SYS_ESP32_TFT2424C || BUILD_SYS == SYS_8266_CLOCK) && TFT_BL != -1
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);
#endif
#if BUILD_SYS == SYS_ESP32_TFT3248R
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);
  analogWrite(rgbled_port1, 1024); // LED AUS
  analogWrite(rgbled_port2, 100);  // Green a bit
  analogWrite(rgbled_port3, 1024);
  RexPrintf((char *) "\n TFT is SYS_ESP32_TFT3248R");
#elif STATIONTYP == ESP32_2432S028
  //  analogWrite(rgbled_port1, 1024);    // LED AUS
  //  analogWrite(rgbled_port2, 100);   // Green a bit
  //  analogWrite(rgbled_port3, 1024);
  RexPrintf((char *) "\n TFT is SYS_ESP32_TFT2432R");
#elif BUILD_SYS == SYS_ESP32S3_GMT020
  RexPrintf((char *) "\n TFT is SYS_ESP32S3_GMT020");
#elif BUILD_SYS == SYS_TTGO_TDISPLAY
  RexPrintf((char *) "\n TFT is SYS_TTGO_TDISPLAY");
  fontsize = 1;
#elif eTFT_DEVICE == eSSD1306
  RexPrintf((char *) "\n OLEDis eSSD1306");
  fontsize = 1;
#elif eTFT_DEVICE == eC3OLED
  RexPrintf((char *) "\n OLEDis eSSD1306");
  fontsize = 1;
#elif BUILD_SYS == SYS_TTGO_TS_TFT_144
  RexPrintf((char *) "\n TFT is SYS_TTGO_TS_TFT_144");
  fontsize = 1;
#elif BUILD_SYS == SYS_ESP32_TFT8048C
  RexPrintf((char *) "\n TFT is SYS_ESP32_TFT8048C");
  gt911_setup();
#elif BUILD_SYS == SYS_ESP32_TFT4880C
  RexPrintf((char *) "\n TFT is SYS_ESP32_TFT4880C");
  // Spezial Touch handling
  // gt911_setup();
#elif BUILD_SYS == SYS_ESP32_TFT2424C
  RexPrintf((char *) "\n TFT is SYS_ESP32_TFT2424C BL: %d", TFT_BL);
#elif BUILD_SYS == SYS_ESP32_TFT4848C
  RexPrintf((char *) "\n TFT is SYS_ESP32_TFT4848C BL: %d", TFT_BL);
//    gt911_setup();
#endif
  tft.setTextSize(fontsize);
  DesktopReLoad();
  if (BUILD_SYS == SYS_SOLAR2 || BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLARPUMPE) //|| BUILD_SYS == SYS_8266_CLOCK)
  {
    // if(!DesktopLoadTouchBtn())
    {
      init_buttons();
    }
    iniprint_adcs();
  }
  else if (STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_ESP32_TFT3248R || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32_TFT4848C || BUILD_SYS == SYS_P4_DEV)
  {
    DesktopLoadTouchBtn();
  }

  RexPrintf((char *) "\n TFT_SETUP finished\n");
//    tft.print("\n TFT_SETUP finished\n");
   // tft.clearDisplay();
  // bufftest();
}

class _chart
{
  int x, y, w, h; // Pos & Größe
  int units;
  char Label_XAchse[12], Label_YAchse[12];
  int max, min;
};

// void drawchart()

#if OLED_CONSOLE
char console_buffer[2048];
int console_cursor_pos = 0, console_char_cnt = 0;
int oled_xpos = 1, oled_ypos = 0;
byte char_line_cnt[40];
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
int screenW = 160;
#include "lgfx/Fonts/Font8x8C64.h"
// static LGFX_Sprite canvas(&tft);

void oled_V2_setup() // LOvyan SSD1306 setup
{
  RexPrintf((char *) "\n OLED_V2_SETUP running\n");
  tft.init();
  tft.setTextWrap(false);
  tft.setRotation(2);
  // tft.createSprite(tft.width(), tft.height());
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(0, 0); // 座標を指定（x, y）
                       // tft.setFont(&fonts::FreeMono9pt7b);
                       // tft.print("Test123");
  // tft.pushSprite(0,0);
  fontsize = 1; // set default FOntsize
  tft.setTextSize(fontsize);
  tft.setTextColor(TFT_WHITE);
  // tft.setFont(&fonts::Font7);
  // tft.pushSprite(0,CONSOLE_Y_START);
  // DesktopReLoad();
  // init_buttons();
}

void display_clean()
{
  tft.clear();
  tft.drawString("USB HOST Console", 2, 1);
  tft.display();
}

void oled_cursor(int act = 0)
{
  static byte blinksave = 0;
  if (!tmr)
    tmr = millis();
  tft.startWrite();
  if (act)
  {
    blinksave = 0;
    tft.setColor(TFT_BLACK);
    tft.drawRect(cursor_x, cursor_y, 8, 2);
    tft.endWrite();
    // RexPrintf((char *) " Corsor AUs2 ");
    return;
  }
  if ((tmr + OLEDCURSOR_BLINK_RATE) < millis())
  {
    if (blinksave)
    {
      blinksave = 0;
      tft.setColor(TFT_BLACK);
      tft.drawRect(cursor_x, cursor_y, 8, 2);
      // RexPrintf((char *) " Corsor AUS ");
    }
    else
    {
      tft.setColor(TFT_WHITE);
      tft.drawRect(cursor_x, cursor_y, 8, 2);
      blinksave = 1;
      //      RexPrintf((char *) " Corsor AN ");
    }
    //    console_buffer[console_char_cnt+1]=0;
    tft.endWrite();
    tmr = millis();
  }
}

void oled_V2_loop()
{
  tft.startWrite();
  oled_cursor();
  // tft.print("TEST");
  tft.endWrite();
}

void display_console_text()
{

  int chars_perline = 0;
  int xy = 0, x1 = 1;
  int oypos = oled_ypos;
  char zeile[MAX_ZEILE_LEN];
  oled_cursor(1);
  zeile[0] = 0;
  oled_ypos = 0;
  tft.startWrite();
  tft.setColor(TFT_WHITE);
  zeilenarray[oled_ypos].von = xy;
  while (console_buffer[xy] != 0 && chars_perline < (MAX_ZEILE_LEN - 2) && xy < 2048)
  {

    zeile[chars_perline++] = console_buffer[xy++];
    zeile[chars_perline] = 0;
    x1 = tft.textWidth(zeile);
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
        tft.drawString(zeile, 1, CONSOLE_Y_START + (10 * (x - xx)));
    }
    cursor_x = tft.textWidth(zeile) + 1;
    cursor_y = CONSOLE_Y_START + (10 * (x - xx));
  }
  tft.endWrite();
}

void oOLED_console(char zch)
{
  // tft.setText
  tft.setTextSize(1);
  // tft.setRotation(2);
  // screenW=tft.width();
  oled_cursor(1);

  {
    switch (zch)
    {
    case 8:
      tft.clear();
      tft.startWrite();
      tft.drawString("USB HOST Console", 2, 10);
      if (console_char_cnt)
        console_char_cnt--;
      console_buffer[console_char_cnt] = 0;
      tft.endWrite();
      break;
    case 0x4f:
      RexPrintf((char *) "Right");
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
    // default: tft.print(zch); break;
    default:
      console_buffer[console_char_cnt++] = zch;
      console_buffer[console_char_cnt] = 0;
      break;
    }
  }
  // if(!console_char_cnt) { console_buffer[0]=0; display_clean(); }
  /* if(zch == 8 && console_char_cnt > 0) // Backspace
   {
     tft.clear();
     tft.drawString(2,1,"USB HOST Console");
     console_char_cnt--;
     console_buffer[console_char_cnt]=0;
     //if(zeilenarray[oled_ypos].)
     //display_console_text();
    // return;
   }
   else
   {
     console_buffer[console_char_cnt++]=zch; console_buffer[console_char_cnt]=0;
   }
   */
  display_console_text();
  // if(console_char_cnt) cursor_pos=console_char_cnt-1;
  // tft.pushSprite(0,CONSOLE_Y_START);
}

void OLED_console(char zch)
{
  // tft.setText
  tft.setTextSize(1);
  // tft.setRotation(2);
  // screenW=tft.width();
  oled_cursor(1);

  {
    switch (zch)
    {
    case 8:
      tft.clear();
      tft.drawString("USB HOST Console", 2, 1);
      if (console_char_cnt)
        console_char_cnt--;
      console_buffer[console_char_cnt] = 0;
      break;
    case 0x4f:
      RexPrintf((char *) "Right");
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
  }
  if (!console_char_cnt)
  {
    console_buffer[0] = 0;
    display_clean();
  }
  /* if(zch == 8 && console_char_cnt > 0) // Backspace
   {
     tft.clear();
     tft.drawString(2,1,"USB HOST Console");
     console_char_cnt--;
     console_buffer[console_char_cnt]=0;
     //if(zeilenarray[oled_ypos].)
     //display_console_text();
    // return;
   }
   else
   {
     console_buffer[console_char_cnt++]=zch; console_buffer[console_char_cnt]=0;
   }
   */
  display_console_text();
  if (console_char_cnt)
    cursor_pos = console_char_cnt - 1;
  // tft.display();
}
#endif

long int slider_cnt = 0;
//int yx[5]; // Check max 5 pos for slide
//int xy[5]; // Check max 5 pos for slide

#if eTFT_DEVICE == eTFT430 || eTFT_DEVICE == eTFT700 //|| eTFT_DEVICE == eTFT480
// #define READTOUCH gt911_getTouch(&px, &py);
#define READTOUCH tft.getTouch(&px, &py)
#else
#define READTOUCH tft.getTouch(&px, &py)
#endif

int ts_slidechecknew(uint32_t ox, uint32_t oy)
{
  int num1, num2;
  //  uint32_t px,py;
  uint32_t x1, y1, px, py, x, y;
  int tendence = 0;

  if (slider_cnt == 0)
  {

    delay(10);
    READTOUCH;
    if (px > (ox + 2))
      tendence = 1; // right
    else if (px < (ox - 2))
      tendence = 2; // left
    else if (py > (oy + 2))
      tendence = 3; // up
    else if (py < (oy - 2))
      tendence = 4; // down
    else
      return 0;
    delay(10);
    READTOUCH;
    x1 = px;
    y1 = py;

    if (x1 > (ox + 2) && tendence == 1)
      ;
    else if (x1 < (ox - 2) && tendence == 2)
      ;
    else if (y1 > (oy + 2) && tendence == 3)
      ;
    else if (y1 < (oy - 2) && tendence == 4)
      ;
    else
      return 0;
    if (tft_rotation == 1)
    {
      switch (tendence)
      {
      case 1:
        tendence = 2;
        break;
      case 2:
        tendence = 3;
        break;
      case 3:
        tendence = 4;
        break;
      case 4:
        tendence = 1;
        break;
      default:
        break;
      }
    }
    else if (tft_rotation == 2)
    {
      switch (tendence)
      {
      case 1:
        tendence = 2;
        break;
      case 2:
        tendence = 1;
        break;
      case 3:
        tendence = 4;
        break;
      case 4:
        tendence = 3;
        break;
      default:
        break;
      }
    }
    else if (tft_rotation == 3)
    {
      switch (tendence)
      {
      case 1:
        tendence = 4;
        break;
      case 2:
        tendence = 1;
        break;
      case 3:
        tendence = 2;
        break;
      case 4:
        tendence = 3;
        break;
      default:
        break;
      }
    }
    return tendence;
  }
  return tendence;
}

int ts_slidecheck(int xo, int yo)
{
  int num1, num2;
  int x, y;
  uint32_t px, py;
  int x1, y1;
  int tendence = 0;

  if (slider_cnt == 0)
  {

    delay(10);
    READTOUCH;
    x = px, y = py;
    if (x > (xo + 2))
      tendence = 1; // right
    else if (x < (xo - 2))
      tendence = 2; // left
    else if (y > (yo + 2))
      tendence = 3; // up
    else if (y < (yo - 2))
      tendence = 4; // down
    else
      return 0;

    delay(25);
    READTOUCH;
    x1 = px;
    y1 = py;

    if (x1 > (x + 2) && tendence == 1)
      return (tendence);
    else if (x1 < (x - 2) && tendence == 2)
      return (tendence);
    else if (y1 > (y + 2) && tendence == 3)
      return (tendence);
    else if (y1 < (y - 2) && tendence == 4)
      return (tendence);
    else
      return 0;
  }

  return 0;
}

bool ts_loop()
{
  uint32_t px, py;
  int x, y;
  static double btn_timer = 0;
#if (eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eC3OLED && eTFT_DEVICE != eTDISPLAY && eTFT_DEVICE != eTDISPLAY_114)
#if STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_ESP32_TFT3248R || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32_TFT4848C

  if (btn_timer != 0 && btn_timer + 1000 < millis() && last_active_button != NULL && last_active_button->typ == TOUCH_BUTTON)
  {
    btn_timer = 0;
  
    bitClear(last_active_button->istate, BUTTON_IS_ON);
    DrawDesktopBtn(last_active_button);
    //        last_btn=NULL;
  }
#endif

 if (READTOUCH)
 //if (1 > 2)
  {
        //RexPrintf((char *) "CLEAR1");
#if SYS_ESP32_TFT2432R_V3 == 1 && BUILD_SYS == ESP32_2432S028
    x = px - 7;
    y = py + 5;
#else
    x = px;
    y = py;
#endif

    if (touch_inverted)
    {
      y = TFT_HEIGHT - y;
      x = TFT_WIDTH - x;
    }
    touchi_x = x;
    touchi_y = y;
    //    deepsleep_timer=millis();
    if (sleepmode)
    {
      repaint_buttons = 1;
      sleepmode = 3;
      delay(500);
      redraw_watch = 1;
      return true;
    } // wakeup
    else
      deepsleep_timer = millis();

    RexPrintf((char *) "\nTouch X: %d  - y:%d ", touchi_x, touchi_y);
    if (BUILD_SYS == SYS_TOUCHCONTROL || bitRead64(station_config, CONFIG_HAS_TOUCH))
    {
      switch (ts_slidechecknew(touchi_x, touchi_y))
      {
      case 1:
        RexPrintf((char *) "\r Right");
        break;
      case 2:
        RexPrintf((char *) "\r Left");
        break;
      case 3:
        RexPrintf((char *) "\r Down");
        break;
      case 4:
        RexPrintf((char *) "\r Up");
        break;
      default:
        RexPrintf((char *) "\r Touch ");
        break;
      }
            redraw_watch = 1;
      // return true;
#if STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_ESP32_TFT3248R || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32_TFT4848C 
      touch_btn *touchi = check_field(touchi_x, touchi_y);
      if (last_active_button != NULL && bitRead(last_active_button->istate, BUTTON_IS_ON) && last_active_button->typ == TOUCH_BUTTON && touchi != NULL && touchi != last_active_button)
      {
        btn_timer = 0;
        if (last_active_button != NULL)
        {
          bitClear(last_active_button->istate, BUTTON_IS_ON);
          DrawDesktopBtn(last_active_button);
        }
        //        last_btn=NULL;
        RexPrintf((char *) "CLEAR");
      }

      if (touchi != NULL)
      {
        if (touchi->action_id != 0)
        {
          RexPrintf((char *) "\nNN TOUCHI");
          if (strlen(touchi->target_IP) != 0) // Remote target
          {
            char dumsel[40];
            if (bitRead(touchi->istate, BUTTON_IS_ON))
              sprintf(dumsel, "http://%s/?%03d=255", touchi->target_IP, touchi->action_id);
            else
            {
              if (touchi->off_action_id != 0)
                sprintf(dumsel, "http://%s/?%03d=255", touchi->target_IP, touchi->off_action_id);
            }
            post_data(String(dumsel), "");
          }
          else
          {
            if (bitRead(touchi->get_state(), BUTTON_IS_ON))
            {
              rex_http_response(touchi->action_id, "255");
              RexPrintf((char *) "\n SWITCH ON ID : %d", touchi->action_id);
            }
            else
            {
              if (touchi->off_action_id != 0)
              {
                rex_http_response(touchi->off_action_id, "255");
                RexPrintf((char *) "\n SWITCH OFF ID : %d", touchi->off_action_id);
              }
              else
                RexPrintf((char *) "\n NOOO SWITCH OFF ID : %d", touchi->off_action_id);
            }
          }
          DrawDesktopBtn(touchi); // DrawTouchBtn
          if (bitRead(touchi->get_state(), BUTTON_IS_ON) && touchi->get_typ() != TOUCH_SWITCH)
            btn_timer = millis();
          last_active_button = touchi;
        }
      }
#endif
    RexPrintf((char *) "CLEAR3");
      return true;
    }
    return false;
  }
#endif
  return false;
}

#if BUILD_SYS == SYS_ESP32_TFT4848C
int cl_size = 2, cl_x = TFT_WIDTH / 1.5 , cl_y = TFT_HEIGHT / 2, cl_color = TFT_WHITE, cl_bg = TFT_BROWN;
#else
int cl_size = 2, cl_x = TFT_WIDTH / 1.5, cl_y = TFT_HEIGHT / 2, cl_color = TFT_WHITE, cl_bg = TFT_BROWN;
#endif

void tft_loop()
{
  // See if there's any  touch data for us
  //RexPrintf("TFTLoop..");
  if (BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLAR2)
    print_adcs();
  if (STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_ESP32_TFT3248R || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32_TFT4848C)
    DesktopTouchBtn();
  if (BUILD_SYS == SYS_ESP32_TFT2424C || BUILD_SYS == SYS_TTGO_TS_TFT_144 || BUILD_SYS == SYS_TTGO_TDISPLAY || BUILD_SYS == SYS_ESP32S3_GMT020 || BUILD_SYS == SYS_SOLAR2 || BUILD_SYS == SYS_P4_DEV)
  {
    tft_clock_klein();
    tft_externtemp();
    tft_interntemp();
  }
  else if (BUILD_SYS == SYS_ESP32_TFT4848C)
  {
    //tft_jumbo_clock(cl_x, cl_y, cl_size, cl_color, cl_bg);
      tft_jumbo_clock(TFT_WIDTH / 1.5, TFT_HEIGHT-124, cl_size, TFT_ANTIQUEWHITE, TFT_BLACK);

    tft_temp();
    tft_externtemp(30,TFT_HEIGHT-150,3);
    tft_interntemp(320,TFT_HEIGHT-150,3);
  }
  else
  {
    tft_clock();
    tft_temp();
    tft_externtemp();
    tft_interntemp();
  }
  repaint_buttons = 0;
  // new_loopi();
}

#define MJPEG_BUFFER_SIZE ((320 * 240) / 2) // its compressed , so less size is needed
#define JPEGCHUNK 2048

void play_video()
{
#ifndef ARDUINO_ARCH_ESP8266
  // Init Video
  int bytes_read = 1, buff_is_empty = 1;
  uint32_t vpos = 0, pic_cnt = 0;

  RexPrintfln((char *) "open VIDEO file for reading");
  File avifile = SD_DUMMY.open("/xmen.avi");
  if (!avifile || avifile.isDirectory())
  {
    RexPrintfln((char *) "Failed to open avi for reading");
  }
  else
  {
    uint8_t *mjpeg_buf;
    if (has_psram)
      mjpeg_buf = (uint8_t *)ps_malloc(MJPEG_BUFFER_SIZE);
    else
      mjpeg_buf = (uint8_t *)malloc(MJPEG_BUFFER_SIZE);
    if (!mjpeg_buf)
    {
      RexPrintfln((char *) "malloc failed ");
    }
    else
    {
      byte part2 = 0;
      int x, chunk_cnt;
      uint32_t timestamp = millis(), jpg_cnt = 0;
      while (bytes_read)
      {

        x = 0;
        bytes_read = avifile.read(&mjpeg_buf[jpg_cnt], JPEGCHUNK);
        do
        {
          if (mjpeg_buf[jpg_cnt + x] == 255)
          {
            if (mjpeg_buf[jpg_cnt + x + 1] == 216)
            {
              x -= 1;
              part2 = 1;
            }
          }
          x++;
        } while (!part2 && x < bytes_read);
        if (part2) // JPEG MArk found
        {
          if (!buff_is_empty)
          {
            tft.drawJpg(mjpeg_buf, jpg_cnt + x);                            // Draw the Jpeg
            memcpy(&mjpeg_buf[0], &mjpeg_buf[jpg_cnt + x], bytes_read - x); // copy data to start of buffer
                                                                            //               RexPrintf((char *) "\n%d",1000/(millis()-timestamp));
            timestamp = millis();
            jpg_cnt = bytes_read - x;
          }
          buff_is_empty = 0;
          part2 = 0;
          jpg_cnt = bytes_read - x;
        }
        else
        {
          buff_is_empty = 0;
          vpos += bytes_read;
          jpg_cnt += bytes_read;
        }
      }
    }
    avifile.close();
    free(mjpeg_buf);
  }
  DesktopReLoad();
#endif
}
/// @brief
void play_httpvideo()
{
#ifndef ARDUINO_ARCH_ESP8266
  // Init Video
  int bytes_read = 1, buff_is_empty = 1;
  uint32_t vpos = 0, pic_cnt = 0;

  RexPrintfln((char *) "open HTTP VIDEO file for reading");
  HTTPClient httpvideo;
  httpvideo.begin("192.168.2.196", 82);
  int httpCode = httpvideo.GET();
  int size = httpvideo.getSize();
  //     RexPrintfln((char *) "open HTTP VIDEO file for reading");

  uint8_t *mjpeg_buf;
  if (has_psram)
    mjpeg_buf = (uint8_t *)ps_malloc(MJPEG_BUFFER_SIZE);
  else
    mjpeg_buf = (uint8_t *)malloc(MJPEG_BUFFER_SIZE);

  if (httpCode == 200)
  {
    WiFiClient *stream = httpvideo.getStreamPtr();

    byte part2 = 0;
    int x;
    uint32_t timestamp = millis(), jpg_cnt = 0;
    while (bytes_read && !ts_loop())
    {

      x = 0;
      bytes_read = stream->readBytes(&mjpeg_buf[jpg_cnt], JPEGCHUNK);
      do
      {
        if (mjpeg_buf[jpg_cnt + x] == 255)
        {
          if (mjpeg_buf[jpg_cnt + x + 1] == 216)
          {
            x -= 1;
            part2 = 1;
          }
        }
        x++;
      } while (!part2 && x < bytes_read);
      if (part2) // JPEG MArk found
      {
        if (!buff_is_empty)
        {
          tft.drawJpg(mjpeg_buf, jpg_cnt + x);                            // Draw the Jpeg
          memcpy(&mjpeg_buf[0], &mjpeg_buf[jpg_cnt + x], bytes_read - x); // copy data to start of buffer
                                                                          //               RexPrintf((char *) "\n%d",1000/(millis()-timestamp));
          timestamp = millis();
          jpg_cnt = bytes_read - x;
        }
        buff_is_empty = 0;
        part2 = 0;
        jpg_cnt = bytes_read - x;
      }
      else
      {
        buff_is_empty = 0;
        vpos += bytes_read;
        jpg_cnt += bytes_read;
      }
    }
  }
  httpvideo.end();
  repaint_buttons = 1;
  DesktopReLoad();
#endif
}

void tft_value_output(int x, int y, int color, int bgcolor, int bcolor, int fsize, char *text)
{
  int tsize = 0;
  tft.setTextColor(color);
  tft.setTextSize(fsize);
  tsize = (strlen(text) * tft.fontWidth()) + 4;
  if (tsize > tft.width())
    tsize = tft.width() - 3;
  tft.drawRect(x, y, tsize, tft.fontHeight() + 4, bcolor);
  tft.fillRect(x + 1, y + 1, tsize - 2, tft.fontHeight() + 2, bgcolor);
  tft.setCursor(x + 2, y + 2);
  tft.print(text);
}

void tft_esn160()
{
  char dumsel[20];

  tft.setTextSize(2);
  int fx = tft.fontWidth(), fy = tft.fontHeight();
  int collo, abstand = 0;
  int xstart = 3, ystart = 43; // under Intern/external Temp

  tft.startWrite();
  tft.setRotation(tft_rotation);
  int x = esn160_temp;
  if (x < -20 || x >> 40)
    collo = TFT_RED;
  else if (x < 0)
    collo = TFT_BLUE;
  else if (x < 10)
    collo = TFT_LIGHTGRAY;
  else if (x < 15)
    collo = TFT_GREENYELLOW;
  else if (x < 30)
    collo = TFT_GREEN;
  else
    collo = TFT_YELLOW;

  sprintf(dumsel, "Temp: %2.2f", esn160_temp);
  tft_value_output(xstart, ystart, TFT_BLACK, collo, TFT_GOLD, 2, dumsel);

  abstand = fy + 4 + ystart;
  x = esn160_humi;
  if (x < 30 || x > 99)
    collo = TFT_RED;
  else if (x > 85)
    collo = TFT_GREENYELLOW;
  else if (x > 70)
    collo = TFT_DARKGREEN;
  else if (x > 55)
    collo = TFT_GREEN;
  else
    collo = TFT_YELLOW;

  sprintf(dumsel, "Feucht: %d", esn160_humi);
  tft_value_output(xstart, abstand, TFT_BLACK, collo, TFT_GOLD, 2, dumsel);

  abstand += fy + 4;
  switch (esn160_aqi)
  {
  case 1:
    collo = TFT_DARKGREEN;
    break;
  case 2:
    collo = TFT_GREEN;
    break;
  case 3:
    collo = TFT_GREENYELLOW;
    break;
  case 4:
    collo = TFT_YELLOW;
    break;
  default:
    collo = TFT_RED;
    break;
  }
  sprintf(dumsel, "Co2:%dppm", esn160_co2);
  tft_value_output(xstart, abstand, TFT_BLACK, collo, TFT_GOLD, 2, dumsel);

  abstand += fy + 4;

  sprintf(dumsel, "Gas:%dppb", esn160_tvoc);
  tft_value_output(xstart, abstand, TFT_BLACK, collo, TFT_GOLD, 2, dumsel);

  tft.endWrite();
  redraw_watch = 0;
}

#endif