//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//

#include "rex.h"
#if defined ARDUINO_ARCH_AVR || defined ARDUINO_ARCH_SAM
#include <DueFlashStorage.h>
extern DueFlashStorage dueFlashStorage;

extern "C" char *sbrk(int incr);

int freeMemory()
{
  char top;
  return &top - reinterpret_cast<char *>(sbrk(0));
}
int flash_start = 0;
uint32_t flash_pointer = flash_start;
int flash_loop = 0;

void init_flash()
{
  flash_pointer = flash_start;
  flash_loop = 0;
}

void init_flash(int f_start)
{
  flash_start = f_start;
  flash_pointer = flash_start;
  flash_loop = 0;
}

void hwdata2flash()
{
  pinass *hw_temp;
  String strr;
  int xyz = 0;
  byte bytes2write;
  while (xyz++ < MCU_PINS)
  {
    hw_temp = &hw_mcu[xyz];
    //      RexPrintf(strr + " -" + xyz + " Size : " + sizeof(struct pinass) + " Len Descr :" + strlen(hw_temp->descr) + " ## ");
  }
}
void close_flash()
{
  dueFlashStorage.write(flash_pointer, 0);
  flash_pointer = 0;
  flash_loop = 0;
}

int read_flash(char *buff)
{

  int ch = 255;
  int x = 0;
  ch = dueFlashStorage.read(flash_pointer);
  while (ch != 0 && x < 80 && ch != 255)
  {
    buff[x++] = ch;
    ch = dueFlashStorage.read(flash_pointer + x);
  }
  buff[x] = 0;
  flash_pointer += x + 1;
  /* RexPrintf((char *) "Lese :");
   RexPrintf(buff);
   RexPrintf((char *) "  loop: :");
   RexPrintfln(flash_loop);*/
  flash_loop++;
  return x;
}

void erase_flash()
{
  char dumsel[80];
  init_flash();
  while (read_flash(dumsel))
  {
    yield();
  }
  for (int x = 0; x <= flash_pointer; x++)
    dueFlashStorage.write(flash_pointer++, 255);
  close_flash();
}

void write_flash(char *buff)
{
  int x = 0;
  //  RexPrintf((char *) "\nWrite CHAR* to flash Addr:"); RexPrintf(flash_pointer); RexPrintf((char *) " Buff: ");RexPrintf(buff); RexPrintf((char *) " loop: ");RexPrintf(flash_loop);
  delay(!00);
  while (buff[x] != 0)
  {
    dueFlashStorage.write(flash_pointer++, buff[x]);
    x++;
  }
  // flash_pointer+=x; // add
  if (!x)
    dueFlashStorage.write(flash_pointer++, '-');
  dueFlashStorage.write(flash_pointer++, 0);
  //  RexPrintf((char *) "  Addr:"); RexPrintfln(flash_pointer);
  flash_loop++;
}
/*
void write_flash(String buff)
{
   int x=0;
  RexPrintf((char *) "\nWrite  String to flash Addr:"); RexPrintf(flash_pointer); RexPrintf((char *) " Buff: ");RexPrintf(buff);
  while(buff[x] != 0)
  {
    dueFlashStorage.write(flash_pointer++, (byte ) buff[x]);
    x++;
  }
  //flash_pointer+=x; // add
  dueFlashStorage.write(flash_pointer++, 0);
  RexPrintf((char *) "  Addr:"); RexPrintfln(flash_pointer);
}
*/
void write_flash(int zahl)
{
  int x = 0;
  char buff[10];

  sprintf(buff, "%d", zahl);
  //  RexPrintf((char *) "\nWrite INT to flash Addr:"); RexPrintf(flash_pointer);RexPrintf((char *) " Buff: "); RexPrintf(buff); RexPrintf((char *) " loop: ");RexPrintf(flash_loop);

  while (buff[x] != 0)
  {
    dueFlashStorage.write(flash_pointer++, buff[x]);
    x++;
  }
  // flash_pointer+=strlen(buff); // add
  dueFlashStorage.write(flash_pointer++, 0);
  //  RexPrintf((char *) "  Addr:"); RexPrintfln(flash_pointer);
  flash_loop++;
}

#endif
