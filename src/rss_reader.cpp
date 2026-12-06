#include "rex.h"

#if (USE_RSS_READER)
#include "List.hpp"

#include <ESP_SSLClient.h>
#include <WiFiClient.h>

ESP_SSLClient sslClient;

/* define the client and the url */
// WiFiSSLClient sslClient;
char server_domain[] = "https://www.welt.de";
char content_url[] = "//feeds/latest.rss";
/* indicates when app is ready */
bool app_ready = false;

/* list with all news titles */
List<String *> titleList;
int activeTitle = 0;
int activeLine = 0;

/**
 * Renders the reader of the titles
 * based on the defined naviation
 */
void renderReader()
{
  /* get the currently selected title text */
  String *titleText = titleList.get(activeTitle);
  RexPrintfln((char *) "Rendering news item: " + *titleText);

  String topLine = "";
  String bottomLine = "";
  int activeTextPos = (activeLine * 16);
  if ((titleText->length() - activeTextPos) < 32)
  {
    if ((titleText->length() - activeTextPos) < 16)
    {
      topLine = titleText->substring(activeLine);
    }
    else
    {
      topLine = titleText->substring(activeTextPos, activeTextPos + 16);
      bottomLine = titleText->substring(activeTextPos + 16);
    }
  }
  else
  {
    topLine = titleText->substring(activeTextPos, activeTextPos + 16);
    bottomLine = titleText->substring(activeTextPos + 16, activeTextPos + 32);
  }
}

void rss_setup()
{
  /* connect to the server and get the content */
  int connect_result = sslClient.connect(server_domain, 443);
  if (connect_result)
  {
    sslClient.println("GET " + String(content_url) + " HTTP/2");
    RexPrintfln((char *) "GET " + String(content_url) + " HTTP/2");
    sslClient.println("Host: " + String(server_domain));
    RexPrintfln((char *) "Host: " + String(server_domain));
    sslClient.println("Connection: close");
    RexPrintfln((char *) "Connection: close");
    sslClient.println("User-Agent: ArduinoESP32/1.0");
    RexPrintfln((char *) "User-Agent: ArduinoNESP32P4/1.0");
    sslClient.println("Accept: */*");
    RexPrintfln((char *) "Accept: */*");
    sslClient.println("");

    delay(2000);

    titleList.clear();
    bool itemListStarted = false;
    while (sslClient.available())
    {
      String line = sslClient.readStringUntil('\n');
      line.trim();

      if (line.startsWith("<item>") == true)
      {
        itemListStarted = true;
      }

      if (itemListStarted == true)
      {
        if (line.startsWith("<title>") == true)
        {
          String titleText = line.substring(7, line.length() - 8);

          /* replace some special characters the LCD cannot display */
          if (titleText.endsWith("&quot;"))
          {
            titleText = titleText.substring(0, titleText.length() - 6) + "\"";
          }

          while (titleText.indexOf("&quot;") != -1)
          {
            titleText = titleText.substring(0, titleText.indexOf("&quot;")) + "\"" + titleText.substring(titleText.indexOf("&quot;") + 6);
          }

          titleText.replace("ä", "ae");
          titleText.replace("ö", "oe");
          titleText.replace("ü", "ue");
          titleText.replace("ß", "ss");
          titleText.replace("Ä", "Ae");
          titleText.replace("Ö", "Oe");
          titleText.replace("Ü", "Ue");

          RexPrintfln(titleText);
          String *titlePtr = new String(titleText);
          titleList.add(titlePtr);
        }
      }
    }

    RexPrintfln((char *) "Number of titles: " + String(titleList.getSize()));

    app_ready = true;
    renderReader();
  }
  else
  {
    RexPrintfln((char *) "\n\rERROR SSL Client\r\n");
  }
}

void rss_loop()
{
  if (app_ready == true)
  {
    String *titleText = titleList.get(activeTitle);
    if (activeTitle == (titleList.getSize() - 1))
    {
      activeTitle = 0;
    }
    else
    {
      activeTitle++;
    }

    /*

      if(buttonCode == 245){

        if((titleText->length()-(activeLine*16))>32){
          activeLine++;
          renderReader();
        }
      }if(buttonCode == 244){

        if(activeLine > 0){
          activeLine--;
          renderReader();
        }
      }if(buttonCode == 179){

        if(activeTitle == (titleList.getSize()-1)){
            activeTitle = 0;
        }else{
            activeTitle++;
        }

        activeLine = 0;
        renderReader();
      }if(buttonCode == 180){

        if(activeTitle == 0){
            activeTitle = (titleList.getSize()-1);
        }else{
            activeTitle--;
        }

        activeLine = 0;
        renderReader();
      }if(buttonCode == 2979 || buttonCode == 224 || buttonCode == 3452){

        activeTitle = 0;
        activeLine = 0;
        renderReader();
      }

      delay(200);
      IrReceiver.resume();
    }
      */
  }
}
#endif