//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//

// Part of rexomat V1.55
// 2023 A.Brodersen
#include "rex.h"
#include "rexevents.h"
#include "html_preset.h"
#include H_WEBSERVER
#include <LittleFS.h>
// FIELDFLAGS
#define IS_OPTIONAL 0
#define IS_REQUIRED 1

byte admin_editmode = 0;
page seite;

bool loadPages(String filename)
{
  int x = 1, y = 0, z = 0;
  char fb_buffer[64];
  String pFile;

  pFile = "/stdpage.cfg";

  File configFile = LittleFS.open("/stdpage.cfg", "r");

  if (!configFile)
  {
    if (logmodus)
    {
      RexPrintf((char *) "Failed to open ");
      RexPrintfln(pFile);
    }
    return false;
  }
  else if (logmodus)
  {
    RexPrintf((char *) "Open Pages File :");
    RexPrintfln(pFile);
  }

  // Read content from config file.
  while (x && z < PAGE_MAX)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = configFile.readBytesUntil(10, fb_buffer, 63);
    if (x)
    {
      fb_buffer[x - 1] = 0;
      switch (y)
      {
      case 0:
        seite.members[z].field_typ = atoi(fb_buffer);
        break;
      case 1:
        seite.members[z].field_flags = atoi(fb_buffer);
        break;

      case 2:
        strncpy(seite.members[z].field_name, fb_buffer, 24);
        break;
      case 3:
        strncpy(seite.members[z].action, fb_buffer, 32);
        break;
      default:
        break;
      }
      if (++y == 4)
      {
        y = 0;
        z++;
      }
    }
  }
  seite.member_cnt = z;
  if (admin_editmode)
  {
    seite.member_cnt = PAGE_MAX;
    for (z = 0; z < PAGE_MAX; z++)
    {
      strcpy(seite.members[z].field_name, "leer");
      strcpy(seite.members[z].action, "leer");
    }
  }
  configFile.close();
  return true;
} // loadConfig

bool savePages(String filename)
{
  String pFile;
  int x = 0, z = 0;
  if (filename.length())
    pFile = filename;
  else
    pFile = "/stdpage.cfg";

  File configFile = LittleFS.open(pFile, "w");

  if (!configFile)
  {
    if (logmodus)
    {
      RexPrintf((char *) "Failed to open ");
      RexPrintfln(pFile);
    }
    return false;
  }
  x = seite.member_cnt;
  while (x)
  {
    configFile.println(seite.members[z].field_typ);
    configFile.println(seite.members[z].field_flags);
    configFile.println(seite.members[z].field_name); //  1
    configFile.println(seite.members[z].action);     // 2
    x--;
    z++;
  }
  configFile.close();
  return true;
} // saveConfig

void admin_setaction(int eventid, char *adresse)
{
  //   RexPrintf((char *) "Admin Event %d = %s als Action set to %s\n",eventid,seite.members[eventid].action,adresse);
  strcpy(seite.members[eventid].action, adresse);
  savePages("");
}
void admin_setname(int eventid, char *adresse)
{

  //   RexPrintf((char *) "Admin Event %d = %s als Action set to %s\n",eventid,seite.members[eventid].field_name,adresse);
  strcpy(seite.members[eventid].field_name, adresse);
  savePages("");
}

void admin_event(int eventid)
{
  //  RexPrintf((char *) "Admin Event %d = %s als Action\n",eventid,seite.members[eventid].action);
  post_data(seite.members[eventid].action, "");
}
