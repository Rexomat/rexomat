//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
////#include <Arduino.h>

#include "rex.h"
#if USE_HTTPS != 1
#include <string>

#include "html_preset.h"
// #include "http_common.h"
//  #include <WiFiClient.h>
#include H_WEBSERVER
A_WEBSERVER *http_server = NULL;

/*
#ifdef ARDUINO_ARCH_ESP8266
#include "LittleFS.h"

#else
//#include <Webhttp_server.h>
//#include <ESPmDNS.h>

#include "LittleFS.h"
#include "LittleFS.h"
#endif
*/
#include <Dusk2Dawn.h>
// #include <ETH.h>
//  WiFiClient srv_client;

// Event Tabelle
#include "rexevents.h"
#ifdef ARDUINO_ARCH_ESP8266
#include <ESP8266HTTPClient.h>
#elif defined ARDUINO_ARCH_ESP32
#include <HTTPClient.h>
#else
#include <EthernetHttpClient.h>
// #include <HTTPClient.h>
#include <ETH.h>
#endif

#if STATIONTYP == WT32_ETH01
#else
#endif // WT32

#if USE_ALEXA == 1
#include "Espalexa.h"
extern Espalexa espalexa;
#endif
/*
// Variablen für justierbare Schwellwerte
float vbat_min=M_VBATT_MIN_ALERT;
float vbat_max=M_VBATT_MAX_ALERT;
float abat_min=M_ABATT_MIN_ALERT;
float abat_max=M_ABATT_MAX_ALERT;
float vpan_min=M_VPANEL_MIN_ALERT;
float vpan_max=M_VPANEL_MAX_ALERT;
float apan_min=M_APANEL_MIN_ALERT;
float apan_max=M_APANEL_MAX_ALERT;
float vuse_min=M_VUSE_MIN_ALERT;
float vuse_max=M_VUSE_MAX_ALERT;
float ause_min=M_AUSE_MIN_ALERT;
float ause_max=M_AUSE_MAX_ALERT;

*/
String escapedMac = "";

#if USE_ALEXA == 1
void serveDescription() // Alexa
{
  IPAddress localIP = WiFi.localIP();
  char s[16];
  sprintf(s, "%d.%d.%d.%d", localIP[0], localIP[1], localIP[2], localIP[3]);
  char buf[1024];

  sprintf_P(buf, PSTR("<?xml version=\"1.0\" ?>"
                      "<root xmlns=\"urn:schemas-upnp-org:device-1-0\">"
                      "<specVersion><major>1</major><minor>0</minor></specVersion>"
                      "<URLBase>http://%s:80/</URLBase>"
                      "<device>"
                      "<deviceType>urn:schemas-upnp-org:device:Basic:1</deviceType>"
                      "<friendlyName>Espalexa (%s:80)</friendlyName>"
                      "<manufacturer>Royal Philips Electronics</manufacturer>"
                      "<manufacturerURL>http://www.philips.com</manufacturerURL>"
                      "<modelDescription>Philips hue Personal Wireless Lighting</modelDescription>"
                      "<modelName>Philips hue bridge 2012</modelName>"
                      "<modelNumber>929000226503</modelNumber>"
                      "<modelURL>http://www.meethue.com</modelURL>"
                      "<serialNumber>%s</serialNumber>"
                      "<UDN>uuid:2f402f80-da50-11e1-9b23-%s</UDN>"
                      "<presentationURL>index.html</presentationURL>"
                      "</device>"
                      "</root>"),
            s, s, escapedMac.c_str(), escapedMac.c_str());

  http_server->send(200, "text/xml", buf);
}
#endif

#if USE_NO_LittleFS == 0
// File Upload
File fsUploadFile; // a File object to temporarily store the received file
/*
String getContentType(String filename); // convert the file extension to the MIME type
bool handleFileRead(String path);       // send the right file to the client (if it exists)
void handleFileUpload();                // upload a new file to the LittleFS
*/
String getContentType(String filename)
{ // convert the file extension to the MIME type
  if (filename.endsWith(".html"))
    return "text/html";
  else if (filename.endsWith(".css"))
    return "text/css";
  else if (filename.endsWith(".js"))
    return "application/javascript";
  else if (filename.endsWith(".ico"))
    return "image/x-icon";
  else if (filename.endsWith(".gz"))
    return "application/x-gzip";
  return "text/plain";
}

bool handleFileRead(String path)
{ // send the right file to the client (if it exists)
  RexPrintfln((char *) "handleFileRead: " + path);
  if (path.endsWith("/"))
    path += "index.html";                    // If a folder is requested, send the index file
  String contentType = getContentType(path); // Get the MIME type
  String pathWithGz = path + ".gz";
  if (LittleFS.exists(pathWithGz) || LittleFS.exists(path))
  {                                                           // If the file exists, either as a compressed archive, or normal
    if (LittleFS.exists(pathWithGz))                          // If there's a compressed version available
      path += ".gz";                                          // Use the compressed verion
    File file = LittleFS.open(path, "r");                     // Open the file
    size_t sent = http_server->streamFile(file, contentType); // Send it to the client
    file.close();                                             // Close the file again
    RexPrintfln(String("\tSent file: ") + path);
    return true;
  }
  RexPrintfln(String("\tFile Not Found: ") + path); // If the file doesn't exist, return false
  return false;
}

void handleFileUpload()
{ // upload a new file to the LittleFS
  HTTPUpload &upload = http_server->upload();
  String filename = upload.filename;
  RexPrintf((char *) "handleFileUpload Name: ");
  RexPrintfln(filename);
  if (upload.status == UPLOAD_FILE_START)
  {
    if (!filename.startsWith("/"))
      filename = "/" + filename;
    RexPrintf((char *) "handleFileUpload Name: ");
    RexPrintfln(filename);
    fsUploadFile = LittleFS.open(filename, "w"); // Open the file for writing in LittleFS (create if it doesn't exist)
    filename = String();
  }
  else if (upload.status == UPLOAD_FILE_WRITE)
  {
    if (fsUploadFile)
      fsUploadFile.write(upload.buf, upload.currentSize); // Write the received bytes to the file
  }
  else if (upload.status == UPLOAD_FILE_END)
  {
    if (fsUploadFile)
    {                       // If the file was successfully created
      fsUploadFile.close(); // Close the file again
      RexPrintf((char *) "handleFileUpload Size: ");
      Serial.println(upload.totalSize);
      http_server->sendHeader("Location", "/success.html"); // Redirect the client to the success page
      http_server->send(303);
    }
    else
    {
      http_server->send(500, "text/plain", "500: couldn't create file");
    }
  }
}
#else
void handleFileUpload()
{
}
bool handleFileRead(String path)
{
}
#endif

#if HAS_SD == 1 && not defined ARDUINO_ARCH_SAM
#warning Projekt USE SD

#include <SD.h>

/*
 *
 button { background-color: blue; width: 200px; font-size: 20px; padding: 10px; border-radius: 5px; border: 3px solid yellow; color: white; cursor: pointer; }

<button id="ID">I'm a Button</button>
 */

void handleFileUpload2SD()
{ // upload a new file to the LittleFS
  HTTPUpload &upload = http_server->upload();
  String filename = upload.filename;
  RexPrintf((char *) "handleFileUpload Name: ");
  RexPrintfln(filename);
  if (upload.status == UPLOAD_FILE_START)
  {
    if (!filename.startsWith("/"))
      filename = "/" + filename;
    RexPrintf((char *) "handleFileUpload Name: ");
    RexPrintfln(filename);
    fsUploadFile = SD_DUMMY.open(filename, "w"); // Open the file for writing in LittleFS (create if it doesn't exist)
    filename = String();
  }
  else if (upload.status == UPLOAD_FILE_WRITE)
  {
    if (fsUploadFile)
      fsUploadFile.write(upload.buf, upload.currentSize); // Write the received bytes to the file
  }
  else if (upload.status == UPLOAD_FILE_END)
  {
    if (fsUploadFile)
    {                       // If the file was successfully created
      fsUploadFile.close(); // Close the file again
      RexPrintf((char *) "handleFileUpload Size: ");
      RexPrintfln((char *) "%d", upload.totalSize);
      http_server->sendHeader("Location", "/success.html"); // Redirect the client to the success page
      http_server->send(303);
    }
    else
    {
      http_server->send(500, "text/plain", "500: couldn't create file");
    }
  }
}

#endif // SD

void testme(char *text123)
{
  RexPrintfln(text123);
}

#if (USE_SQLLITE)
#include "sqlite3.h"
extern sqlite3 *db1;
extern int rc;
extern sqlite3_stmt *res;
extern int rec_count;
extern const char *tail;
extern char current_db[255];
#endif

void webserver_start()
{
  if (http_server != NULL)
    delete http_server;
  http_server = new A_WEBSERVER(80);
  htmlmessage = 1;
  int kk = 0;
  if (station_wifi_mode && !eth_connected)
  {
    http_server->on("/", [&]()
                    { stationconfig(); });
  }
  else
  {
#if BUILD_SYS == SYS_SOLAR || STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_SOLAR2 || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4848C || BUILD_SYS == SYS_WEBRADIO

    /*   http_server->on("/buttonform", [&]()
                       {
         while(kk < http_server->args())
         {
           RexPrintf((char *) "\nARG %d Name:%s %s --",kk,http_server->argName(kk),http_server->arg(kk++).c_str());
           touchbtn_control(http_server->argName(kk).toInt(),http_server->arg(kk++));
         }

         one_rex_web(); });
   */

#endif
    http_server->on("/", [&]()
                    { one_rex_web(); });
  }
  http_server->on("/home", [&]()
                  { one_rex_web(); });

  http_server->on("/favicon.ico", [&]()
                  { one_rex_web(); });

  /*
      http_server->on("/settings", [&]() {
        handleSettings();
      });
    */

#if ARDUINO_ARCH_ESP8266 || ARDUINO_ARCH_ESP32
  if (!eth_connected)
    escapedMac = WiFi.macAddress();
#if ARDUINO_ARCH_ESP32
  else
    escapedMac = ETH.macAddress();
#endif
  escapedMac.replace(":", "");
  escapedMac.toLowerCase();
#endif
#if USE_ALEXA == 1

  // Alexa
  http_server->on("/description.xml", HTTP_GET, [=]()
                  { serveDescription(); });
#endif

  // STD Webserver call

  // HTTP UPLOAD
  http_server->on("/upload", HTTP_GET, []()
                  { if (!handleFileRead("/upload.html"))  HTTPSERVERResponse_P("<html>"); HTTPSERVERResponse_P(P_UPLOAD); });

  http_server->on("/upload", HTTP_POST, []()
                  { http_server->send(200); }, // Send status 200 (OK) to tell the client we are ready to receive
                  handleFileUpload             // Receive and save the file
  );

#if HAS_SD == 1 && not defined ARDUINO_ARCH_SAM
  http_server->on("/upload2sd", HTTP_GET, []() { // if the client requests the upload page
    if (!handleFileRead("/upload.html"))         // send it if it exists
      HTTPSERVERResponse_P("<html>");
    HTTPSERVERResponse_P(P_UPLOAD2SD); // otherwise, respond with a 404 (Not Found) error
  });

  http_server->on("/upload2sd", HTTP_POST, // if the client posts to the upload page
                  []()
                  { http_server->send(200); }, // Send status 200 (OK) to tell the client we are ready to receive
                  handleFileUpload2SD          // Receive and save the file
  );
#endif
  /*
  http_server->on("/sqlite", [&]()
  { one_rex_web(); });

  http_server->on ( "/exec_sql", []() {
    String db_name = http_server->arg("db_name");
    String sql = http_server->arg("sql");
    http_server->setContentLength(CONTENT_LENGTH_UNKNOWN);
    handledbRoot(db_name.c_str(), sql.c_str());
    if (openDb(db_name.c_str())) {
      String resp = "Error opening database: ";
      resp += sqlite3_errmsg(db1);
      resp += "<pre>";
      resp += http_server->arg("db_name");
      resp += "</pre>";
      resp += ".<br><br><input type=button onclick='location.href=\"/\"' value='back'/>";
      http_server->sendContent(resp);
      return;
    }

    //String sql = "Select count(*) from gendered_names where name between '";
    //sql += http_server->arg("from");
    //sql += "' and '";
    //sql += http_server->arg("to");
    //sql += "'";
    //rc = sqlite3_prepare_v2(db1, sql.c_str(), -1, &res, &tail);
    //if (rc != SQLITE_OK) {
    //    String resp = "Failed to fetch data: ";
    //    resp += sqlite3_errmsg(db1);
    //    resp += ".<br><br><input type=button onclick='location.href=\"/\"' value='back'/>";
    //    http_server->send ( 200, "text/html", resp.c_str());
    //    RexPrintfln(resp.c_str());
    //    return;
    //}
    //while (sqlite3_step(res) == SQLITE_ROW) {
    //    rec_count = sqlite3_column_int(res, 0);
    //    if (rec_count > 5000) {
    //        String resp = "Too many records: ";
    //        resp += rec_count;
    //        resp += ". Please select different range";
    //        resp += ".<br><br><input type=button onclick='location.href=\"/\"' value='back'/>";
    //        http_server->send ( 200, "text/html", resp.c_str());
    //        RexPrintfln(resp.c_str());
    //        sqlite3_finalize(res);
    //        return;
    //    }
    //}
    //sqlite3_finalize(res);

    rc = sqlite3_prepare_v2(db1, sql.c_str(), -1, &res, &tail);
    if (rc != SQLITE_OK) {
        String resp = "Failed to fetch data: ";
        resp += sqlite3_errmsg(db1);
        resp += "<br><br><a href='/'>back</a>";
        http_server->sendContent(resp);
        RexPrintfln(resp.c_str());
        return;
    }

    rec_count = 0;
    String resp = "<h2>Result:</h2><h3>";
    resp += sql;
    resp += "</h3><table cellspacing='1' cellpadding='1' border='1'>";
    http_server->sendContent(resp);
    bool first = true;
    while (sqlite3_step(res) == SQLITE_ROW) {
        resp = "";
        if (first) {
          int count = sqlite3_column_count(res);
          if (count == 0) {
              resp += "<tr><td>Statement executed successfully</td></tr>";
              rec_count = sqlite3_changes(db1);
              break;
          }
          resp += "<tr>";
          for (int i = 0; i<count; i++) {
              resp += "<td>";
              resp += sqlite3_column_name(res, i);
              resp += "</td>";
          }
          resp += "</tr>";
          first = false;
        }
        int count = sqlite3_column_count(res);
        resp += "<tr>";
        for (int i = 0; i<count; i++) {
            resp += "<td>";
            resp += (const char *) sqlite3_column_text(res, i);
            resp += "</td>";
        }
        resp += "</tr>";
        http_server->sendContent(resp);
        rec_count++;
    }
    resp = "</table><br><br>Number of records: ";
    resp += rec_count;
    resp += ".<br><br><input type=button onclick='location.href=\"/\"' value='back'/>";
    http_server->sendContent(resp);
    sqlite3_finalize(res);
  } );

  */

  http_server->onNotFound(one_rex_web);
  http_server->begin();
}

void rex_web()
{
  if (http_server != NULL)
  {
    http_server->handleClient();
  }
}

void handleHome()
{
  http_server->send(200, "text/plain", "Home");
}
void handleSettings()
{
  http_server->send(200, "text/plain", "Settings");
}

void handleNotFound()
{
  String message = "";
  message += "URI: ";
  message += http_server->uri();
  message += "\nMethod: ";
  message += (http_server->method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += http_server->args();
  message += "\n";
  for (uint8_t i = 0; i < http_server->args(); i++)
  {
    message += " NAME:" + http_server->argName(i) + "\n VALUE:" + http_server->arg(i) + "\n";
  }
  http_server->send(404, "text/plain", message);
}
// int show_settings = 0;

#endif