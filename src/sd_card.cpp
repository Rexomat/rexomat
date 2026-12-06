#include "rex.h"

#define BUFFPIXEL 20
#include <LittleFS.h>

// tft_desktopbuff = (uint8_t*)ps_calloc( BUFFSIZEFULLSCREEN, sizeof(uint8_t) );
#if (CONFIG_IDF_TARGET_ESP32S3) || (CONFIG_IDF_TARGET_ESP32P4)
bool has_psram = 1;
#else
bool has_psram = 0;
#endif

void add_filename(char *fname, int fsize, int typ = REXO_FS_FILE)
{
  if (filelist.filecnt > MAXFILESPERDIR - 1)
    return; // Array full
#if defined ARDUINO_ARCH_ESP32
  if (has_psram)
    filelist.files[filelist.filecnt] = (fileo2 *)ps_malloc(sizeof(fileo2));
  else
    filelist.files[filelist.filecnt] = (fileo2 *)malloc(sizeof(fileo2));
#else
  filelist.files[filelist.filecnt] = (fileo2 *)malloc(sizeof(fileo2));
#endif
  int xx = strlen(fname) + 1;
  if (xx > MAXFILELENGTH)
    xx = MAXFILELENGTH;
  if (filelist.files[filelist.filecnt] == NULL)
    return;
  strncpy(filelist.files[filelist.filecnt]->filename, fname, xx);
  filelist.files[filelist.filecnt]->fsize = fsize;
  filelist.files[filelist.filecnt]->filetyp = typ;
  filelist.filecnt++;
}

void reset_filename(char *pathname)
{
  int x = 0;
  while (filelist.filecnt > 0)
  {
    free(filelist.files[filelist.filecnt - 1]);
    filelist.filecnt--;
  }
  filelist.pathname = String(pathname);
}

void listDir(fs::FS &fs, char *dirname, char *wildcard, uint8_t levels)
{
  RexPrintf((char *) "Listing directory: %s\n", dirname);

  // fileo *filelist=(fileo *) calloc( 32, sizeof(fileo) );
  fs::File root = fs.open(dirname, "r");
  if (!root)
  {
    RexPrintfln((char *) "Failed to open directory");
    return;
  }
  if (!root.isDirectory())
  {
    RexPrintfln((char *) "Not a directory");
    root.close();
    return;
  }
  reset_filename(dirname);

  fs::File file = root.openNextFile();
  int x = 0;
  while (file && x < MAXDIRFILES)
  {
    if (file.isDirectory())
    {
      //            file.files[x].filetyp=REXO_FS_DIR;
      //            aktpath.files[x].filename=String(file.name());
      add_filename((char *)file.name(), 0, REXO_FS_DIR);
      // skip
    }
    else
    {
      RexPrintf((char *) "  FILE: ");
      RexPrintf(file.name());

      //            aktpath.files[x].filetyp=REXO_FS_FILE;
      //            aktpath.files[x].filename=String(file.name());
      //            aktpath.files[x].fsize=file.size();

      if (strstr(file.name(), wildcard) || strlen(wildcard) == 0)
      {
        RexPrintf((char *) "\rGefunden %s  in %s Size :%d\n", wildcard, file.name(), file.size());
        add_filename((char *)file.name(), file.size(), REXO_FS_FILE);
      }
    }
    file = root.openNextFile();
    x++;
  }
  RexPrintf((char *) "\nListdir End");
  root.close();
}

void listDir(fs::FS &fs, const char *dirname, uint8_t levels)
{
  listDir(fs, (char *)dirname, (char *) "", levels);
}

void load_filelist(char *modus, char *selection)
{
  if (strstr(modus, "HTTP"))
  {
    filemode = 0;
    RexPrintf((char *) "\nDIASHOW auf HTTP");
    http_getDir(html_pic_url, selection);
  }
  else if (strstr(modus, "SD"))
  {
    filemode = 1;
#if HAS_SD == 1
    listDir(SD_DUMMY, "/", selection, 0);
#endif
  }
  else if (strstr(modus, "LittleFS"))
  {
    filemode = 2;
    RexPrintf((char *) "\nDIASHOW auf LittleFS");
    listDir(LittleFS, "/", selection, 0);
  }
  redraw_watch = 1;
}

void load_filelist()
{
  switch (filemode)
  {
  case 0:
    RexPrintf((char *) "\nDIASHOW auf HTTP");
    http_getDir(html_pic_url, file_filter);
    break;
#if HAS_SD == 1
  case 1:
    listDir(SD_DUMMY,"/", file_filter, 0);
    break;
#endif
  case 2:
    RexPrintf((char *) "\nDIASHOW auf LittleFS");
    listDir(LittleFS, "/", file_filter, 0);
    break;
  default:
    break;
  }
  redraw_watch = 1;
}

#if HAS_SD == 0
#include <SD.h>

void sd_setup()
{
}
void sd_loop()
{
}
#else
long timezone = 1;
byte daysavetime = 1;

#if defined ARDUINO_ARCH_ESP8266
#include <LittleFS.h>

void sd_setup()
{
  if (!SD.begin(SDCARD_CS))
  {
    RexPrintfln((char *) "SD Card Mount Failed");
  }
}
#elif defined ARDUINO_ARCH_ESP32

void sd_setup()
{
#if BUILD_SYS == SYS_P4_DEV  || BUILD_SYS == SYS_ESP32p4MipiLCD

#include "FS.h"
#include "SD_MMC.h"
  int clk = 43; // Pinbelegung für SDIO3-SSt des ESP32-P4
  int cmd = 44;
  int d0 = 39;
  int d1 = 40;
  int d2 = 41;
  int d3 = 42;

  int r = SD_MMC.setPins(clk, cmd, d0, d1, d2, d3);
  RexPrintf((char *) "retSetPins = %d \n", r);
  if (!SD_MMC.begin())
#else
  SPI.begin(sd_sclk, sd_miso, sd_mosi);
  if (!SD.begin(sd_cs))
#endif
  {
    RexPrintfln((char *) "SD Card Mount Failed");
  }
  uint8_t cardType = SD_DUMMY.cardType();

  if (cardType == CARD_NONE)
  {
    RexPrintfln((char *) "No SD card attached");
    return;
  }

  RexPrintf((char *) "SD Card Type: ");
  if (cardType == CARD_MMC)
  {
    RexPrintfln((char *) "MMC");
  }
  else if (cardType == CARD_SD)
  {
    RexPrintfln((char *) "SDSC");
  }
  else if (cardType == CARD_SDHC)
  {
    RexPrintfln((char *) "SDHC");
  }
  else
  {
    RexPrintfln((char *) "UNKNOWN");
  }

  uint64_t cardSize = SD_DUMMY.cardSize() / (1024 * 1024);
  RexPrintf((char *) "SD Card Size: %lluMB\n", cardSize);
  listDir(SD_DUMMY, "/", 0);
  /*
      listDir(SD, "/",".jpg",0);
      removeDir(SD, "/mydir");
      createDir(SD, "/mydir");
      deleteFile(SD, "/hello.txt");
      writeFile(SD, "/hello.jpg", "Hello ");
      appendFile(SD, "/hello.txt", "World!\n");
        listDir(SD, "/",".jpg",0);*/
  //   listDir(SD, "/", 0);
  //   RexPrintf(list_of_files);
  //   drawBmpSD("/jungs1.bmp", 200, 200); delay(10000);
}

#else // Arduino Shield
#include <SD.h>

void sd_setup()
{
#if BUILD_SYS == SYS_P4_DEV 
  pinmode(SD_POWER, OUTPUT);
  digitalWrite(SD_POWER, LOW);
#endif
  SPI.begin(sd_sclk, sd_miso, sd_mosi);
  if(!SD.begin(sd_cs) {
    RexPrintfln((char *) "SD CArd initialization failed!");
    
  }
}

void sd_saveconfig()
{
  File myFile;
  myFile = SD_DUMMY.open("config.txt", FILE_WRITE);
  myFile.println("testing 1, 2, 3.");
  myFile.close();
}

void sd_loadconfig()
{
  File myFile;
  myFile = SD_DUMMY.open("config.txt", FILE_WRITE);
  while (myFile.available())
  {
    Serial.write(myFile.read());
  }
  myFile.close();
}
#endif

void sd_loop()
{
}

#endif
