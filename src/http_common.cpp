#include "rex.h"
#include "html_preset.h"

#include <Dusk2Dawn.h>
#include H_WEBSERVER
#include "rexevents.h"

#ifdef ARDUINO_ARCH_ESP8266
#include <ESP8266HTTPClient.h>
#elif defined ARDUINO_ARCH_ESP32
#include <HTTPClient.h>
#else
#include <EthernetHttpClient.h>
#include <ETH.h>
#endif

#if USE_HTTPS == 1
#include <WiFi.h>
#include <HTTPSServer.hpp>
#include <SSLCert.hpp>
#include <HTTPRequest.hpp>
#include <HTTPResponse.hpp>
#include <HTTPBodyParser.hpp>
#include <HTTPMultipartBodyParser.hpp>
#include <HTTPURLEncodedBodyParser.hpp>
#endif

String html_buttonxy(int weite, int hoehe, int posx, int posy, int retcode, char *cappi, String bgcolor, String tcolor, int tsize)
{
  return "<button style='width: " + String(weite) + "px; position:absolute; left:" + String(posx) + "; top:" + String(posy) + "; height:" + String(hoehe) + "; background-color:" + bgcolor + "; color:" + tcolor + "; font-size: " + tsize + "px; padding: 10px; border-radius: 5px;' name='" + String(retcode) + "' type='submit'> " + cappi + "</button> ";
}
String html_button(int retcode, char *cappi, String bgcolor)
{
  return "<button style='background-color:" + bgcolor + "; border-radius: 2px;' name='" + String(retcode) + "' type='submit'> " + cappi + "</button> ";
}

String html_div(int weite, int hoehe, int posx, int posy, String bgcolor, String bordercolor)
{
  return "<div style='width: " + String(weite) + "px; position:absolute; left:" + String(posx) + "; top:" + String(posy) + "; height:" + String(hoehe) + "; background-color:" + bgcolor + "; border-color:" + bordercolor + " font-size: 20px; padding: 10px; border: 5px;'>";
}

void html_form1(String action)
{
  HTTPSERVERResponse(String("<form style='display:inline; background-color:CadetBlue; border-color:Black; ;border-width:2px; border-style:solid; color:Black;' method='get' action='" + action + "'>").c_str());
}
// const char P_IP_HWINF_INTRO[] PROGMEM = "<div style='width: 800px; position:absolute; left:240; top:240; background-color: #A589BE; border-color: #1F27C3; border: 7px solid #999;'>";

int read_taskid(String istring, String rstring)
{
  int ilen = istring.length() + 1;
  String dumsi;
  dumsi = rstring.substring(ilen, ilen + 3);
  /* while(istring[ilen] != 0)ilen++;
    dumsi[1]=rstring[ilen];dumsi[2]=rstring[ilen+1];
    dumsi[3]=rstring[ilen+2];dumsi[4]=0;*/
  if (logmodus)
    RexPrintflnQ(dumsi);
  if (logmodus)
    RexPrintflnQ(rstring);
  return (int)dumsi.toInt();
}

// const char P_IP_HWINF_INTRO[] PROGMEM = "<div style='width: 800px; position:absolute; left:240; top:240; background-color: #A589BE; border-color: #1F27C3; border: 7px solid #999;'>";

void rex_htmlmess(String mess)
{
  String sResponse;

  sResponse = "<div style='width: 300px; position:absolute; left:10; top:1000; font-size: 40px; background-color: #A589BE; border-color: #1F27C3; border: 7px solid #999;'>";
  sResponse += mess;
  sResponse += "</div>";

  HTTPSERVERResponse(sResponse);
  //    https_server->stop();
}

const char P_BUTTON_FRAG1[] PROGMEM = "<p><form method='get' action='' ><button name='";

// Standard Button , kann Wert zurückgeben(avalue)
void html_std_button(String caption, int retcode, int avalue, String color)
{
  String dumstr;
  HTTPSERVERResponse("<p><form method='get' action='' ><button style='display:inline; background-color:");
  dumstr = color + ";' name='";
  //  HTTPSERVERResponse(caption);
  dumstr += retcode;
  dumstr += "' value='";
  HTTPSERVERResponse(dumstr);
  dumstr = avalue;
  dumstr += "' type='submit'>" + caption + "</button></form></p>";
  HTTPSERVERResponse(dumstr);
}

void html_infopage()
{
  String dumstr;
  HTTPSERVERResponse("<html><body><h1>INFO zum Device</h1>");

  HTTPSERVERResponse_P(P_IP_BORDER_INTRO);
  HTTPSERVERResponse("<form <p><label REXOMAT INFO</label></p><textarea name=");
  dumstr += SYS_INFOTEXT;
  HTTPSERVERResponse(dumstr);
  HTTPSERVERResponse("rows='4' cols='80' maxlength='512'>");
  HTTPSERVERResponse(infotext);
  HTTPSERVERResponse("</textarea><br><input type='submit' value='Submit'></form>");
  HTTPSERVERResponse_P(P_IP_BORDER_END);
  HTTPSERVERResponse("</body></html>");
}

void html_std_xbutton_intro()
{
  HTTPSERVERResponse("<form method='get' action=''>");
}
void html_std_xbutton_end()
{
  HTTPSERVERResponse("</form>");
}

// Standard Text mit Border
void html_std_text(String caption, String color)
{
  // String dumstr;
  HTTPSERVERResponse("<p style='color:");
  // dumstr = color + "';>";
  HTTPSERVERResponse(color);
  HTTPSERVERResponse("; background-color:WHITE;' >");
  HTTPSERVERResponse(caption);
  HTTPSERVERResponse("</p>");
}

// Standard Text mit Border
void html_std_text(String caption, String color, String bgcolor)
{
  // String dumstr;
  HTTPSERVERResponse("<p style='color:");
  // dumstr = color + "';>";
  HTTPSERVERResponse(color);
  HTTPSERVERResponse("; background-color:");
  HTTPSERVERResponse(bgcolor);
  HTTPSERVERResponse(";' >");
  HTTPSERVERResponse(caption);
  HTTPSERVERResponse("</p>");
}

// Standard Button , kann Wert zurückgeben(avalue)
void html_std_xbutton(String caption, int retcode, int avalue, String color)
{
  String dumstr;
  HTTPSERVERResponse("<button style='display:inline; background-color:");
  dumstr = color + ";' name='";
  //  HTTPSERVERResponse(caption);
  dumstr += retcode;
  dumstr += "' value='";
  HTTPSERVERResponse(dumstr);
  dumstr = avalue;
  dumstr += "' type='submit'>" + caption + "</button>";
  HTTPSERVERResponse(dumstr);
}

void html_std_fatbutton(String caption, int retcode, int avalue, String color)
{
  String dumstr;
  HTTPSERVERResponse("<p><h2><form method='get' action='' ><button style='display:inline; background-color:");
  dumstr = color + ";' name='";
  //  HTTPSERVERResponse(caption);
  dumstr += retcode;
  dumstr += "' value='";
  HTTPSERVERResponse(dumstr);
  dumstr = avalue;
  dumstr += "' type='submit'>" + caption + "</button></form></p>";
  HTTPSERVERResponse(dumstr);
}

// ADC Config Page buttons
void react_on_web(String sParam)
{
  String sCmd;

  int iEqu = sParam.indexOf(":");
  if (iEqu < 0)
    iEqu = sParam.indexOf("=");

  if (iEqu >= 0)
  {
    sCmd = sParam.substring(iEqu + 1, sParam.length());
  }
  RexPrintfQ((char *) "In WEB123 sCmd:");
  RexPrintfQ(sCmd);
  RexPrintfQ((char *) " -----\n");
}

int show_motorcontrol = 0;
// String sResponse;
/*
 * SECTION HTML Functions
 *
 */

char html_string[128];

char *htmlborder(int weite, int dicke, const char *bg_color, const char *border_color)
{
  sprintf(html_string, "<div style='width: %dpx; background-color: %s; border-color: %s; border: %dpx solid #999;'>", weite, bg_color, border_color, dicke);
  return html_string;
}

char *htmlborder(int weite, int dicke)
{ // const char P_IP_BORDER2_INTRO[] PROGMEM = "<div style='width: 600px; background-color: #4A9B1F; border-color: #1F529B ; border: 7px solid #999;'>";

  sprintf(html_string, "<div style='width: %dpx; background-color: #4A9B1F; border-color: #1F529B; border: %dpx ;'>", weite, dicke);
  return html_string;
}

void html_InputFloatField(char *Name, float preset, char *retcode, int modus)
{
  char dumsel[20];
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  HTTPSERVERResponse_P(P_IP_FIELD_INTRO);
  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input size='8' style='background-color:Yellow;' name='");
  HTTPSERVERResponse(retcode);
  HTTPSERVERResponse("' length=12 value=");
  sprintf(dumsel, "%6.4f", preset);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {
  case 1:
    HTTPSERVERResponse("</p>");
    break;
  default:
    break;
  }
}

void html_InputFloatField(char *Name, float preset, int retcode, int modus)
{
  char dumsel[20];
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  HTTPSERVERResponse_P(P_IP_FIELD_INTRO);
  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input size='8' style='background-color:Yellow;' name='");
  sprintf(dumsel, "%03d", retcode);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse("' length=12 value=");
  sprintf(dumsel, "%6.4f", preset);
  HTTPSERVERResponse(dumsel);
  // HTTPSERVERResponse_P(P_IP_FIELD_END);
  HTTPSERVERResponse_P(P_IP_FIELD_END);

  switch (modus)
  {
  case 1:
    HTTPSERVERResponse("</p>");
    break;
  default:
    break;
  }
}

void html_InputStringField(char *Name, String preset, int retcode, int modus,char *colli)
{
  char dumsel[20];
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  HTTPSERVERResponse_P(P_IP_FIELD_INTRO);
  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input size='20' style='background-color:");
  sprintf(dumsel, "%s", colli);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse(";' name='");  
  sprintf(dumsel, "%03d", retcode);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse("' length=20 value=");
  HTTPSERVERResponse(preset);
  HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {
  case 1:
    HTTPSERVERResponse("</p>");
    break;
  default:
    break;
  }
}

void html_InputStringField(char *Name, String preset, int retcode, int modus)
{
  html_InputStringField(Name,  preset,  retcode,  modus,"Yellow");
}


void html_InputStringField(char *Name, String preset, int retcode, int modus, int textlen)
{
  char dumsel[20];
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  HTTPSERVERResponse_P(P_IP_FIELD_INTRO);
  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input type='text' size='");
  HTTPSERVERResponse((String)textlen);
  HTTPSERVERResponse("' style='background-color:Yellow;' name='");
  sprintf(dumsel, "%03d", retcode);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse("' length=20 value=");
  HTTPSERVERResponse(preset);
  HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {
  case 1:
    HTTPSERVERResponse("</p>");
    break;
  default:
    break;
  }
}

void html_InputStringField_old(char *Name, String preset, int retcode, int modus)
{
  char dumsel[20];
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  HTTPSERVERResponse_P(P_IP_FIELD_INTRO);
  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input size='20' style='background-color:Yellow; name='");
  sprintf(dumsel, "%03d", retcode);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse("' length=20 value=");
  HTTPSERVERResponse(preset);
  HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {
  case 1:
    HTTPSERVERResponse("</p>");
    break;
  default:
    break;
  }
}

void html_xInputStringField(char *Name, String preset, int retcode, int modus, char *colli)
{
  char dumsel[20];
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;
  default:
    HTTPSERVERResponse("<p>");
    break;
  }

  HTTPSERVERResponse("<label>");

  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input size='20' style='background-color:");
  sprintf(dumsel, "%s", colli);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse(";' name='");
  sprintf(dumsel, "%03d", retcode);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse("' length=32 value=");
  HTTPSERVERResponse(preset);
  //  HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {
  case 1:
    HTTPSERVERResponse("></p>");
    break;
  default:
    HTTPSERVERResponse(">");
    break;
  }
}


void html_xInputStringField(char *Name, String preset, int retcode, int modus)
{

  html_xInputStringField(Name, preset,  retcode, modus,"Yellow");

}


void html_InputIntField(const String Name, int preset, int retcode, int modus)
{
  char dumsel[20];
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;

  case 4:
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  HTTPSERVERResponse_P(P_IP_FIELD_INTRO);
  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input size='5' style='background-color:Yellow;' name='");
  sprintf(dumsel, "%03d", retcode);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse("' length=12 value=");
  sprintf(dumsel, "%03d", preset);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {

  case 1:
    HTTPSERVERResponse("</p>");
    break;
  default:
    break;
  }
}

void html_DropDownList(char *Name, int preset, int retcode, int modus, char *fields) // Fields alays use a double "Value;Caption;VAlue;Caption......"
{
  char dumsel[64];
  char chip1[] = "<option value=";
  String sResponse;
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;

  case 4:
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  //  HTTPSERVERResponse_P("<form style='display:inline; background-color:CadetBlue; border-color:Black; ;border-width:2px; border-style:solid; color:Black;' method='get' action='/'>");
  HTTPSERVERResponse("<form style='display:inline; background-color:CadetBlue; border-color:Black; ;border-width:2px; border-style:solid; color:Black;' method='get' action='/'>");
  HTTPSERVERResponse("<Label for='");
  sprintf(dumsel, "%d'>%s</label>", retcode, Name);
  HTTPSERVERResponse(dumsel);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  /* HTTPSERVERResponse("<input size='5' style='background-color:Yellow;' name=");
   sprintf(dumsel, "'%03d' list='%d'", retcode,retcode);
   HTTPSERVERResponse(dumsel);
   HTTPSERVERResponse(" length=12 value=");
   sprintf(dumsel, "'%03d'>", preset);
   HTTPSERVERResponse(dumsel);*/
  sprintf(dumsel, "<select id='%d'>", retcode);
  HTTPSERVERResponse(dumsel);

  int x = 0, o = strlen(fields);
  char entry1[17], entry2[16];
  int e = 0;
  while (x < o)
  {
    // Predefined List

    e = 0;
    while (fields[x] != ';' && fields[x] != 0 && e < 16)
      entry1[e++] = fields[x++];
    x++;
    entry1[e] = 0;
    e = 0;
    while (fields[x] != ';' && fields[x] != 0 && e < 16)
      entry2[e++] = fields[x++];
    x++;
    entry2[e] = 0;
    HTTPSERVERResponse(chip1);
    //    sprintf(dumsel, "'%s'>'%s'</option>",entry1,entry2);
    sprintf(dumsel, "'%s'>%s</option>", entry2, entry1);
    RexPrintflnQ(dumsel);
    // sResponse += dumsel;
    HTTPSERVERResponse(dumsel);
  }
  HTTPSERVERResponse("</select");

  HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {

  case 1:
    HTTPSERVERResponse("</p>");
    break;
  default:
    break;
  }
}

#define X_BLANK 3
#define X_TAB 1
#define X_CR 4

void html_xInputIntField(char *Name, int preset, int retcode, int modus)
{
  char dumsel[20];
  switch (modus)
  {
  case X_BLANK:
    HTTPSERVERResponse("  ");
    break;
  case X_TAB:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;

  case X_CR:
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  HTTPSERVERResponse("<label>");
  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input size='5' style='background-color:Yellow;' name='");
  sprintf(dumsel, "%03d", retcode);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse("' length=12 value=");
  sprintf(dumsel, "%03d", preset);
  HTTPSERVERResponse(dumsel);
  //      HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {

  case 1:
    HTTPSERVERResponse("></p>");
    break;
  default:
    HTTPSERVERResponse(">");
    break;
  }
}

void html_xInputIntField(char *Name, int preset, int retcode, int modus, char *fields)
{
  char dumsel[32];
  char chip1[] = "<option value=";
  String sResponse;
  int x = 0;
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;

  case 4:
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  HTTPSERVERResponse("<label>");
  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input size='5' style='background-color:Yellow;'");
  sprintf(dumsel, " list='%d' name='%03d'", retcode, retcode);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse("' length=12 value=");
  sprintf(dumsel, "%03d", preset);
  HTTPSERVERResponse(dumsel);
  //      HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {

  case 1:
    HTTPSERVERResponse("></p>");
    break;
  default:
    HTTPSERVERResponse(">");
    break;
  }
  sprintf(dumsel, "<datalist id='%d'>", retcode);
  HTTPSERVERResponse(dumsel);
  int o = strlen(fields);
  while (x < o)
  {
    // Predefined List
    char entry1[16], entry2[16];
    int e = 0;
    while (fields[x] != ';' && x < o)
      entry1[e++] = fields[x++];
    entry1[e] = 0;
    e = 0;
    while (fields[x] != ';' && x < o)
      entry2[e++] = fields[x++];
    entry2[e] = 0;

    sprintf(dumsel, "%s'%s'> %s</option>", chip1, entry1, entry2);
    RexPrintfQ(dumsel, "%s'%s'> %s</option>", chip1, entry1, entry2);
    sResponse += dumsel;
    HTTPSERVERResponse(sResponse);
  }
  HTTPSERVERResponse("</datalist>");
}

void html_xDropDownList(char *Name, int preset, int retcode, int modus, char *fields)
{
  char dumsel[32];
  char chip1[] = "<option value=";
  String sResponse;
  int x = 0;
  switch (modus)
  {
  case 3:
    HTTPSERVERResponse("  ");
    break;
  case 1:
    HTTPSERVERResponse("<tab align=left><TAB>");
    break;

  case 4:
  default:
    HTTPSERVERResponse("<p>");
    break;
  }
  HTTPSERVERResponse("<label>");
  HTTPSERVERResponse(Name);
  //    sResponse="</label> <input style='background-color:Yellow;' name='";
  HTTPSERVERResponse("</label> <input size='5' style='background-color:Yellow;'");
  sprintf(dumsel, " list='%d' name='%03d'", retcode, retcode);
  HTTPSERVERResponse(dumsel);
  HTTPSERVERResponse("' length=12 value=");
  sprintf(dumsel, "%03d", preset);
  HTTPSERVERResponse(dumsel);
  //      HTTPSERVERResponse_P(P_IP_FIELD_END);
  switch (modus)
  {

  case 1:
    HTTPSERVERResponse("></p>");
    break;
  default:
    HTTPSERVERResponse(">");
    break;
  }
  sprintf(dumsel, "<datalist id='%d'>", retcode);
  HTTPSERVERResponse(dumsel);
  int o = strlen(fields);
  while (x < o)
  {
    // Predefined List
    char entry1[16], entry2[16];
    int e = 0;
    while (fields[x] != ';' && x < o)
      entry1[e++] = fields[x++];
    entry1[e] = 0;
    e = 0;
    while (fields[x] != ';' && x < o)
      entry2[e++] = fields[x++];
    entry2[e] = 0;

    sprintf(dumsel, "%s'%s'> %s</option>", chip1, entry1, entry2);
    RexPrintfQ(dumsel, "%s'%s'> %s</option>", chip1, entry1, entry2);
    sResponse += dumsel;
    HTTPSERVERResponse(sResponse);
  }
  HTTPSERVERResponse("</datalist>");
}

void html_home() // Main Navigation/Page Buttons
{
  String hcolor = "#FACC2E";
  HTTPSERVERResponse("<p>");
  html_std_xbutton_intro();
  html_std_xbutton("Home", HTML_HOME, 255, hcolor);
  html_std_xbutton("Settings", HTML_SETTINGS, 255, hcolor);
  html_std_xbutton("Tasks/Timer", HTML_TASK, 255, hcolor);
  html_std_xbutton("Email Config", HTML_EMAIL, 255, hcolor);
  if (bitRead64(station_config, CONFIG_HAS_CONTROL))
  {
    html_std_xbutton("Remote Station", HTML_REMSTAT, 255, hcolor);
  }
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
    html_std_xbutton("DESIGN", HTML_TOUCHBTN, 255, hcolor);
  html_std_xbutton("STEUERUNG", HTML_ADMIN, 255, hcolor);
  html_std_xbutton("HW Config", HTML_HW, 255, hcolor);
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
    html_std_xbutton("File/Ir/CAM", HTML_IR, 255, hcolor);
  html_std_xbutton("I2C Scan", HTML_I2C, 255, hcolor);
#if HAS_WEBSERIAL == 1
  HTTPSERVERResponse("<a href='");
  HTTPSERVERResponse(webserial_address);
  HTTPSERVERResponse("' target='_blank'>WEBSERIAL</a>");
#endif
#if ACTIVE_ADCS > 1
  html_std_xbutton("ADC Config", HTML_ADC, 255, hcolor);
#endif
#if defined MAX_PORTEXPANDER
  html_std_xbutton("PortExpander", HTML_PORTEXPANDER, 255, hcolor);
#endif
  html_std_xbutton_end();
  HTTPSERVERResponse("</p>");
}
#if HAS_WEBSERIAL == 1
void html_webserial() // Main Navigation/Page Buttons
{
  String hcolor = "#FACC2E";
  HTTPSERVERResponse("<p>");
  html_std_xbutton_intro();
  html_std_xbutton("Home", HTML_HOME, 255, hcolor);
  html_std_xbutton_end();
  HTTPSERVERResponse("</p>");
}
#endif
// HTMl Portexpander Fenster

void html_portexp()
{

#if (defined MAX_PORTEXPANDER)
  String sResponse;
  char dumsel[32];
  char dumsel2[20];
  int x, y;
  // HTTPSERVERResponse("<div class='popup' onclick='myFunction()'>Click me!  <span class='popuptext' id='myPopup'>Popup text...</span>/div>");
  //  HTTPSERVERResponse("<p>");
  HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
  html_home();
  int base = HW_KC868_A16_D1P0_ON;
  for (y = 0; y < MAX_PORTEXPANDER; y++)
  {
    sResponse = "<p><form style='display:inline;' method='get' action=''><p>";
    HTTPSERVERResponse(sResponse);
    int z;
    if (expanderports[y].port_devicetyp == PORTEXPANDER_PORTDEVICETYP_PCF8574)
      z = 8;
    else
      z = 16;

    // portexp_getall(expanderports[y].device_addr);
    for (x = 0; x < z; x++)
    {

      sprintf(dumsel, "Port %d : %d", y, x);
#if BUILD_SYS == SYS_KC868_A16
      if (x == 0 && y == 0)
        HTTPSERVERResponse("<h2>Input<p>");
      else if (x == 0 && y == 2)
        HTTPSERVERResponse("<h2>Output<p>");
#else
      if (x == 0 && y == 0)
        HTTPSERVERResponse("<h2>Input<p>");
      else if (x == 0 && y == 1)
        HTTPSERVERResponse("<h2>Output<p>");
#endif

      if (bitRead(expanderports[y].ports[x].pin_mode, P_IN))
        sprintf(dumsel2, "WHITE");
      else
        sprintf(dumsel2, "YELLOW");
      if (bitRead(expanderports[y].ports[x].pin_status, PS_STATE_IS_ON))
#if BUILD_SYS == SYS_KC868_A16
      {
        html_std_xbutton(dumsel, base + (8 * y) + x, x, "RED");
      }
      else
      {
        html_std_xbutton(dumsel, base + (8 * y) + x, x, dumsel2);
      }
#else
      {
        if (y == 0)
          html_std_xbutton(dumsel, base + (8 * y) + x, x, "RED");
        else
          html_std_xbutton(dumsel, base + (8 * (y + 1)) + x, x, "RED");
      }
      else
      {
        if (y == 0)
          html_std_xbutton(dumsel, base + (8 * y) + x, x, dumsel2);
        else
          html_std_xbutton(dumsel, base + (8 * (y + 1)) + x, x, dumsel2);
      }
#endif
    }
    sResponse += "<br></form>";
    HTTPSERVERResponse(sResponse);

    //     HTTPSERVERResponse_P(P_HOME1);
    HTTPSERVERResponse_P(P_IP_BORDER_END);
  }
#endif
}

// HTMl ADC Fenster
void html_adc()
{
#if ACTIVE_ADCS > 1
  String sResponse;
  char dumsel[32];
  char dumsel2[20];
  int x;
  //     float ctemp, bvoltage, battChargeCurrent, btemp, bremaining, lpower, lcurrent, pvvoltage, pvcurrent, pvpower;
  HTTPSERVERResponse("<p>");
  HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
  html_home();
  for (x = 0; x < ACTIVE_ADCS; x++)
  {
    HTTPSERVERResponse_P(P_ADC_DISPLAY);
    // sResponse="<p><form style='display:inline;' method='get' action=''><label> ADC";
    sResponse = x;
    sResponse += " : ";

    if (adc_data_mode)
      sprintf(dumsel, "%.2f", analog_printables[x]);
    else
      sprintf(dumsel, "%.2f", analog_values[x]);
    sResponse += dumsel;
    sResponse += " </label></form>";
    HTTPSERVERResponse(sResponse);
  }
  HTTPSERVERResponse_P(P_IP_BORDER_INTRO);
  html_InputFloatField("Max Panel A:", adc_delimiter[M_AP_MAX], M_APANEL_MAX, 0);
  html_InputFloatField("Max Panel V:", adc_delimiter[M_VP_MAX], M_VPANEL_MAX, 1);
  html_InputFloatField("Max Batterie A:", adc_delimiter[M_AB_MAX], M_ABATT_MAX, 0);
  html_InputFloatField("Inverter AN - Max Batterie V:", adc_delimiter[M_VB_MAX], M_VBATT_MAX, 1);
  html_InputFloatField("Max Verbraucher A:", adc_delimiter[M_AU_MAX], M_AUSE_MAX, 0);
  html_InputFloatField("Max Verbraucher V:", adc_delimiter[M_VU_MAX], M_VUSE_MAX, 1);
  html_InputFloatField("Min Panel A:", adc_delimiter[M_AP_MIN], M_APANEL_MIN, 0);
  html_InputFloatField("Min Panel V:", adc_delimiter[M_VP_MIN], M_VPANEL_MIN, 1);
  html_InputFloatField("Min Batterie A:", adc_delimiter[M_AB_MIN], M_ABATT_MIN, 0);
  html_InputFloatField("Inverter AUS - Min Batterie V:", adc_delimiter[M_VB_MIN], M_VBATT_MIN, 1);
  html_InputFloatField("Min Verbraucher A:", adc_delimiter[M_AU_MIN], M_AUSE_MIN, 0);
  html_InputFloatField("Min Verbraucher V:", adc_delimiter[M_VU_MIN], M_VUSE_MIN, 1);
  HTTPSERVERResponse_P(P_IP_BORDER_END);

  HTTPSERVERResponse_P(P_IP_BORDER2_INTRO);
  int xx1, xx2;
  for (x = 0; x < ACTIVE_ADCS; x++)
  {

    sprintf(dumsel, "Nullung ADC%d", x);
    //        xx1=ADC0_CALIBRATE+(2*x);
    //        xx2=ADC0_MULTI+(2*x);
    xx1 = ADC0_CALIBRATE + (x);
    xx2 = ADC0_MULTI + (x);
    sprintf(dumsel2, "ADC%d", x);
    html_InputFloatField(dumsel, analog_calibrate[x], xx1, 0);
    sprintf(dumsel, "Multi. ADC%d", x);
    sprintf(dumsel2, "ADCM%d", x);
    html_InputFloatField(dumsel, analog_multi[x], xx2, 1);
    //       html_InputFloatField("dumsel",analog_multi[x],"dumsel2",1);
  }
  HTTPSERVERResponse_P(P_IP_BORDER_END);
  // ADC_SAVE_CONFIG
  HTTPSERVERResponse_P(P_ADC_BUTTON);

  if (adc_data_mode)
    sResponse = "RAW DATA Mode</button>";
  else
    sResponse = "Normal DATA Mode</button>";
  sResponse += "</form>";
  HTTPSERVERResponse(sResponse);
  //     HTTPSERVERResponse_P(P_HOME1);
  HTTPSERVERResponse_P(P_IP_BORDER_END);
#endif
}

void html_settings()
{
  String sResponse;
  char dumsel[32];

  HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
  html_home();
  // sResponse = "<FONT SIZE=-1>";
  html_InputStringField("SSID", &ssid[0], SET_SSID, 0);
  html_InputStringField("PASS", &password[0], SET_PASS, 1);
  html_InputStringField("Systemname", machine, SYS_SET_MACHINE, 0);
  html_InputStringField("Raum", raum, SYS_SET_RAUM, 1);
#if USE_ALEXA == 1
  html_InputStringField("AlexaName1", alexa_dev1, SYS_ALEXA_DEV1, 0);
  html_InputStringField("AlexaName2", alexa_dev2, SYS_ALEXA_DEV2, 1);
  html_InputStringField("AlexaName3", alexa_dev3, SYS_ALEXA_DEV3, 0);
  html_InputStringField("AlexaName4", alexa_dev4, SYS_ALEXA_DEV4, 1);
#endif
  html_InputStringField("Timeserver", time_server, SYS_TIMESERVER, 0);
  html_InputIntField("Time Offset", time_offset, SYS_TIME_OFFSET, 1);
  html_InputIntField("ADCSLEEP", adc_sleep, SYS_ADC_SLEEP, 0);
  html_InputIntField("MQTT_SLEEP", mqtt_speed, SYS_MQTT_SLEEP, 1);
  html_InputIntField("HTTP refresh", http_refresh, SYS_HTTP_REFRESH, 0);
  if (bitRead64(station_config, CONFIG_HAS_PIR))
  {
    html_InputIntField("PIR Delay in Sekunden", pir_delay / 1000, PIRDELAY, 0);
  }
  html_InputIntField("Touch invertieren", touch_inverted, HW_SET_TOUCH_INVERT, 0);
  // html_DropDownList("Touch invertieren", touch_inverted, HW_SET_TOUCH_INVERT, 0,"OFF;0;ON;1");
  html_InputIntField("TFT Rotation(0-7)", tft_rotation, HW_SET_TFT_ROTATION, 1);
  html_InputIntField("TFT Brigthness", tft_brightness, SYS_BRIGHTNESS, 1);
  html_InputStringField("MQTT Server", mqtt_server, SYS_MQTTSERVER, 1);
  html_InputStringField("MQTT Intern Temp", mqtt_intern_sensor, SYS_INTERN_TEMP, 1, 80);
  html_InputStringField("MQTT Extern Temp", mqtt_extern_sensor, SYS_EXTERN_TEMP, 1, 80);
  html_InputStringField("CAM1 IP", cam1_ip.toString().c_str(), SYS_CAM1_IP, 0);
  html_InputStringField("CAM2 IP", cam2_ip.toString().c_str(), SYS_CAM2_IP, 0);
  if (bitRead64(ext_station_config, CONFIG_HAS_NRF24L01))
  {
    html_InputIntField("NRF24L01 Adress", nrf_addr, SYS_NRF_ADDR, 1);
  }
#ifndef ARDUINO_ARCH_ESP8266
  if (bitRead64(ext_station_config, CONFIG_HAS_LAN))
  {
    /// DHCP bearbeiten
    if (bitRead64(ext_station_config, CONFIG_LAN_DHCP))
      html_InputStringField("Lan IP per DHCP", myIP.toString().c_str(), SYS_LANIP, 0);
    else
      html_InputStringField("Lan IP(set to 0.0.0.0 for DHCP)", myIP.toString().c_str(), SYS_LANIP, 0);
    IPAddress tempo = ETH.localIP();
    if (myIP[3] != tempo[3])
      html_InputStringField("REBOOT benötigt um IP settings zu aktivieren", "SAVE_&_REBOOT", SYS_SAVEALL_AND_REBOOT, 0);
    html_InputStringField("Lan Netmask", mySN.toString().c_str(), SYS_LANNETMASK, 0);
    html_InputStringField("Lan Gateway", myGW.toString().c_str(), SYS_LANIP, 0);
    html_InputStringField("Lan DNS", myDNS.toString().c_str(), SYS_LANIP, 0);
  }
#endif
#if (USE_SQL)
  if (bitRead64(ext_station_config, CONFIG_HAS_SQLBASE))
  {
    html_InputStringField("SQL Database", &default_database[0], SYS_SETSQLDATABASE, 0);
    html_InputStringField("Lan IP per DHCP", sqlserverIP.toString().c_str(), SYS_SQLSERVERIP, 0);
    html_InputStringField("SQL User", sqluser, SYS_SQLUSER, 0);
    html_InputStringField("SQL Password", sqlpassword, SYS_SQLPASSWORD, 0);
    html_InputIntField("SQL Port", sqlport, SYS_SQLPORT, 0);
  }
#endif
  if (bitRead64(station_config, CONFIG_HAS_I2C_RELAISx8) || bitRead64(station_config, CONFIG_HAS_I2C_CLIENT))
  {
    html_InputIntField("I2C Abfragezyklus in ms", i2ctimer_clock, SYS_I2CTIMER, 0);
  }
  HTTPSERVERResponse("<p></p>");
  if (bitRead64(station_config, CONFIG_HAS_VOLTMETER12) || (bitRead64(station_config, CONFIG_HAS_VOLTMETER))) //
  {
    html_std_xbutton_intro();
    html_InputFloatField("VOLTAGE24_ON: ", voltage24_on, SYS_VOLTAGE24_ON, 0);
    html_InputFloatField("VOLTAGE24_OFF: ", voltage24_off, SYS_VOLTAGE24_OFF, 1);
    html_std_xbutton_end();
  }
#if ( HAS_FINGERPRINTREADER)
  if (bitRead64(ext_station_config, CONFIG_HAS_FINGERPRINTREADER)) 
  {
    //html_std_button_intro();
    html_InputIntField("Neuer Fingerprint einlesen : Nr: ", fingerprint_id, SYS_FINGER_ID, 0);
    
    if(FingerDB[fingerprint_id-1].getstate() == FingerDB_IS_SET) html_InputStringField("<p>  Name ", FingerDB[fingerprint_id-1].getname(), SYS_FINGER_NAME, 0,"Red");
    else html_InputStringField("<p>  Name ", FingerDB[fingerprint_id-1].getname(), SYS_FINGER_NAME, 0,"Green");
    html_std_button("Fingersensor einlesen", SYS_FINGER_CREATENEW, 255, "Green");
      if (!relais1_onoff && !kellertuerstatus)  html_std_button("Tueroeffner AN", SYS_PREP_TUER_PASS, 255, "GREEN");
      else
      {

        html_std_button("Tueroeffner Aus", RELAIS2_OFF, 255, "RED");
        if (kellertuerstatus) html_InputStringField("Passwort", "", SYS_TUER_PASS, 0);
      }
      
  }
#endif
  /*       if (bitRead64(station_config,CONFIG_HAS_TOUCH))
         {
            html_std_xbutton_intro();
            html_std_xbutton("TOUCH Recalibration, VORSICHT !!",HW_TOUCH_CALIBRATION,255,"RED");
            html_std_xbutton_end();
         }*/
  html_std_button("NEUSTART", NEUSTART, 255, "Red");
  html_std_xbutton_intro();
  if (bitRead64(ext_station_config, CONFIG_USE_HTTPS))
    html_std_xbutton("HTTP Mode", SYS_SET2HTTP, 255, "Green");
  else
    html_std_xbutton("HTTPS Mode", SYS_SET2HTTPS, 255, "RED");
  html_std_xbutton("Config speichern", SYS_SAVECONFIG, 255, "Green");
  html_std_xbutton("Config loeschen", SYS_REMOVECONFIG, 255, "Green");
  html_std_xbutton("HW-settings speichern", SYS_SAVEHW, 255, "Green");
  html_std_xbutton("HW-settings loeschen", SYS_REMOVEHW, 255, "Green");
  if (alarm_isoff)
    html_std_xbutton("Alarm AN/AUS", STOPALARM, 255, "#CBD815");
  else
    html_std_xbutton("Alarm AN/AUS", STOPALARM, 255, "#128888");
  if (bitRead64(station_config, CONFIG_HAS_BEEPER))
    html_std_xbutton("BEEPER Test 20 Sekunden", SYS_BEEPER, 255, "WHITE");
  html_std_xbutton_end();
  HTTPSERVERResponse_P(P_UPLOADBUTTON);
  HTTPSERVERResponse_P(P_UPLOADBUTTON2SD);
  HTTPSERVERResponse_P(P_IP_BORDER_END);
}
#if BUILD_SYS == SYS_WEBRADIO || BUILD_SYS == SYS_P4_DEV || BUILD_SYS == SYS_ESP32p4MipiLCD
void html_webradio()
{
  String sResponse;
  char dumsel[32];

  HTTPSERVERResponse_P(P_IP_PAGE_INTRO);

  // sResponse = "<FONT SIZE=-1>";
  //     html_InputStringField("SSID",&ssid[0],SET_SSID,0);
  //        html_InputIntField("HTTP refresh Timer",http_refresh,SYS_HTTP_REFRESH,1);
  //       HTTPSERVERResponse("<p></p>");

  //       html_std_button("NEUSTART",NEUSTART,255,"Red");

  html_std_xbutton_intro();
  html_std_xbutton("VOL +", EVT_WEBRADIO_VOLPLUS, 255, "Green");
  html_std_xbutton("VOL -", EVT_WEBRADIO_VOLMINUS, 255, "Green");
  if (audio_is_stopped)
    html_std_xbutton("RESUME", EVT_WEBRADIO_STOP, 255, "Green");
  else
    html_std_xbutton("STOP", EVT_WEBRADIO_STOP, 255, "RED");
  if (audio_input_mode == AUDIO_WEBRADIO)
    html_std_xbutton("zu SDCARD wechseln", EVT_WEBRADIO_INPUTSOURCE, 255, "Green");
  else
    html_std_xbutton("zu WEBRADIO wechseln", EVT_WEBRADIO_INPUTSOURCE, 255, "Green");
  if (audio_input_mode == AUDIO_WEBRADIO)
    html_std_xbutton("Naechster Sender", EVT_WEBRADIO_NEXT, 255, "Green");
  else
    html_std_xbutton("Naechste Stueck", EVT_WEBRADIO_NEXT, 255, "Green");
  html_InputStringField("<br>Webradio URL :", last_webradio, EVT_WEBRADIO_URL, 1);
  html_std_xbutton_end();
  sprintf(dumsel, "Volume : %d  Station :", volume);
  HTTPSERVERResponse(laststation);
  HTTPSERVERResponse(" now playing :");
  HTTPSERVERResponse(ID3_TAG);
  HTTPSERVERResponse_P(P_IP_BORDER_END);
}
#endif

typedef struct _htmlliste
{
  char descr[15];
  int actionid = 0;
  _htmlliste *prev = NULL, *next = NULL;
};

_htmlliste *triggerlist=NULL, *targetlist, *actionlist;
int tlistcnt, talistcnt, accnt;

_htmlliste *add_topoplist(_htmlliste *liste, char *Descr, int actionid)
{
  _htmlliste *wlist = liste;

  if (wlist == NULL)
    wlist = new _htmlliste;
  else
  {
    while (wlist->next != NULL)
      wlist = wlist->next;
    wlist->next = new _htmlliste;
    wlist->next->prev = liste;
    wlist = wlist->next;
  }
  if (strlen(Descr) > 14)
    strncpy(wlist->descr, Descr, 14);
  else
    strcpy(wlist->descr, Descr);
  wlist->actionid = actionid;
  return wlist;
}

void delete_list(_htmlliste *liste)
{
  if (liste == NULL)
    return;
  while (liste->next != NULL)
    liste = liste->next;
  int goon = 1;
  while (goon)
  {
    if (liste->prev != NULL)
    {
      liste = liste->prev;
      delete liste->next;
    }
    else
    {
      //     delete liste;
      goon = 0;
    }
  }
}

void html_triggerlists() // careful , just it call once or do a delete_list(triggerlist)
{
  char dumsel[20];
  if (triggerlist != NULL) return;
  triggerlist = add_topoplist(triggerlist, "Trigger Timer", TASK_TRIGGER_TIMER);
  triggerlist = add_topoplist(triggerlist, "Feuchte1+", TASK_TRIGGER_FEUCHTE_PLUS1);
  triggerlist = add_topoplist(triggerlist, "Feuchte2+", TASK_TRIGGER_FEUCHTE_PLUS2);
  triggerlist = add_topoplist(triggerlist, "Feuchte3+", TASK_TRIGGER_FEUCHTE_PLUS3);
  triggerlist = add_topoplist(triggerlist, "Feuchte4+", TASK_TRIGGER_FEUCHTE_PLUS4);
  triggerlist = add_topoplist(triggerlist, "Feuchte5+", TASK_TRIGGER_FEUCHTE_PLUS5);
  triggerlist = add_topoplist(triggerlist, "Feuchte6+", TASK_TRIGGER_FEUCHTE_PLUS6);
  triggerlist = add_topoplist(triggerlist, "Feuchte7+", TASK_TRIGGER_FEUCHTE_PLUS7);
  triggerlist = add_topoplist(triggerlist, "Feuchte8+", TASK_TRIGGER_FEUCHTE_PLUS8);
  triggerlist = add_topoplist(triggerlist, "Feuchte1-", TASK_TRIGGER_FEUCHTE_MINUS1);
  triggerlist = add_topoplist(triggerlist, "Feuchte2-", TASK_TRIGGER_FEUCHTE_MINUS2);
  triggerlist = add_topoplist(triggerlist, "Feuchte3-", TASK_TRIGGER_FEUCHTE_MINUS3);
  triggerlist = add_topoplist(triggerlist, "Feuchte4-", TASK_TRIGGER_FEUCHTE_MINUS4);
  triggerlist = add_topoplist(triggerlist, "Feuchte5-", TASK_TRIGGER_FEUCHTE_MINUS5);
  triggerlist = add_topoplist(triggerlist, "Feuchte6-", TASK_TRIGGER_FEUCHTE_MINUS6);
  triggerlist = add_topoplist(triggerlist, "Feuchte7-", TASK_TRIGGER_FEUCHTE_MINUS7);
  triggerlist = add_topoplist(triggerlist, "Feuchte8-", TASK_TRIGGER_FEUCHTE_MINUS8);
  triggerlist = add_topoplist(triggerlist, "Sunrise", TASK_TRIGGER_SUNRISE);
  triggerlist = add_topoplist(triggerlist, "Sunset", TASK_TRIGGER_SUNSET);
  triggerlist = add_topoplist(triggerlist, "Heizung An", TASK_TRIGGER_TEMP_ON);
  triggerlist = add_topoplist(triggerlist, "Heizung Aus", TASK_TRIGGER_TEMP_OFF);
  triggerlist = add_topoplist(triggerlist, "MQTT Event", TASK_TRIGGER_MQTT);

  for (int u = 0; u < 8; u++)
  {
    sprintf(dumsel, "PCF1_Port%d AN", u);
    triggerlist = add_topoplist(triggerlist, dumsel, HW_KC868_A16_D1P0_ON + u);
    sprintf(dumsel, "PCF1_Port%d AUS", u);
    triggerlist = add_topoplist(triggerlist, dumsel, HW_KC868_A16_D1P0_OFF + u);
    sprintf(dumsel, "PCF2_Port%d AN", u);
    triggerlist = add_topoplist(triggerlist, dumsel, HW_KC868_A16_D2P0_ON + u);
    sprintf(dumsel, "PCF2_Port%d AUS", u);
    triggerlist = add_topoplist(triggerlist, dumsel, HW_KC868_A16_D2P0_OFF + u);
  }
}

void html_task() // new version , Mqtt included
{
  String sResponse;
  //       HTTPSERVERResponse(htmlborder(900,2,"#0E80D0","#D7580B"));

  //     HTTPSERVERResponse_P(P_IP_TASKPAGE_INTRO);

  int z = 0;
  char dumsel[64];
  int entries = 0;
  _rtask *rtemp = &task_list;
  char chip1[] = "<option value=";

  while (rtemp->next != NULL)
  {
    HTTPSERVERResponse(htmlborder(1200, 1, "#b587db", "#0"));

    sResponse = "<section><FONT SIZE=4>";
    // Startzeit
    sResponse += "<p>";
    HTTPSERVERResponse(sResponse);
    html_home();
    HTTPSERVERResponse_P(P_PART1_1);
    //       <form margin:0; style='display:inline;' method='get' action=''>
    sResponse = "<label>Event ";
    sprintf(dumsel, "%03d", rtemp->id);
    sResponse += dumsel;
    sResponse += " Start Time</label> <input value='";
    HTTPSERVERResponse(sResponse);
    sprintf(dumsel, "%02d %02d %02d", rtemp->start_hour, rtemp->start_min, rtemp->start_sec);
    sResponse = dumsel;

    sResponse += "' name='taskstart";
    sprintf(dumsel, "%03d", rtemp->id);
    sResponse += dumsel;
    sResponse += "' length=8 > <input value='Set' type='submit'></form>";
    HTTPSERVERResponse(sResponse);

    sResponse = "<form><fieldset> <input type='radio' id='tpause' name='RUNFLAG' value='";
    sprintf(dumsel, "%03d%03d'", TASK_SET_RUNFLAGS_PAUSED, rtemp->id);
    sResponse += dumsel;
    if (bitRead(rtemp->run_flag, TASK_IS_PAUSED))
      sResponse += " checked='checked'";
    sResponse += "> <label for='tpause'>Pause</label> ";
    sResponse += "<input type='radio' id='aktiv' name='RUNFLAG' value='";
    sprintf(dumsel, "%03d%03d'", TASK_SET_RUNFLAGS_AKTIV, rtemp->id);
    sResponse += dumsel;
    if (!bitRead(rtemp->run_flag, TASK_IS_PAUSED))
      sResponse += " checked='checked'";
    sResponse += "> <label for='aktiv'>Aktive </fieldset> <input value='Set' type='submit'> </form>";

    HTTPSERVERResponse(sResponse);

    sResponse = "<form><fieldset> <input type='radio' id='tpause' name='MQTTFLAG' value='";
    sprintf(dumsel, "%03d%03d'", TASK_SET_STD_TASK, rtemp->id);
    sResponse += dumsel;
    if (!bitRead(rtemp->run_flag, TASK_IS_MQTT))
      sResponse += " checked='checked'";
    sResponse += "> <label for='tpause'>Normal</label> ";
    sResponse += "<input type='radio' id='aktiv' name='MQTTFLAG' value='";
    sprintf(dumsel, "%03d%03d'", TASK_SET_MQTT_TASK, rtemp->id);
    sResponse += dumsel;
    if (bitRead(rtemp->run_flag, TASK_IS_MQTT))
      sResponse += " checked='checked'";
    sResponse += "> <label for='aktiv'>MQTTquelle </fieldset> <input value='Set' type='submit'> </form>";

    HTTPSERVERResponse(sResponse);

    if (rtemp->target == TASK_TARGET_DIMMER)
    {
      // Endtime
      sprintf(dumsel, "%02d %02d %02d", rtemp->end_hour, rtemp->end_min, rtemp->end_sec);
      //         sResponse = "<form margin:0; style='display:inline;' method='get' action=''>
      //         HTTPSERVERResponse(sResponse);
      HTTPSERVERResponse_P(P_PART1_1);
      sResponse = "<label>Event 1 End Time</label> <input value='";
      sResponse += dumsel;
      sResponse += "' name='taskend";
      sprintf(dumsel, "%03d", rtemp->id);
      sResponse += dumsel;
      sResponse += "' length=8> Format HH MM SS <input <input value='Set' type='submit'></form>";
      HTTPSERVERResponse(sResponse);
    }
    // Target
    if (bitRead(rtemp->run_flag, TASK_IS_MQTT))
      html_mqtt_list(rtemp);
    else
      html_target_list(rtemp);
    // Trigger
    HTTPSERVERResponse_P(P_PART1_1);

    //        sResponse = "<form margin:0; style='display:inline;' method='get' action=''> <label>Trigger </label><input value='";
    sResponse = "<label>Trigger </label><input value='";
    sprintf(dumsel, "%03d", rtemp->trigger);
    sResponse += dumsel;
    sResponse += "' type='search' list='trigger' name='task_trigger";
    sprintf(dumsel, "%03d", rtemp->id);
    sResponse += dumsel;
    sResponse += "' > <datalist id='trigger'>";
    // Predefined List
    // sprintf(dumsel, "%s'%03dTRIGGER_TIMER'> ", chip1, TASK_TRIGGER_TIMER);
    // sResponse += dumsel;
    HTTPSERVERResponse(sResponse);
    html_triggerlists();
    _htmlliste *mylist = triggerlist;
    while (mylist->prev != NULL)
      mylist = mylist->prev;
    int goon = 1;
    while (goon)
    {
      sprintf(dumsel, "%s'%03d%s'> ", chip1, mylist->actionid, mylist->descr);
      sResponse = dumsel;
      if (mylist->next != NULL)
        mylist = mylist->next;
      else
        goon = 0;
      HTTPSERVERResponse(sResponse);
    }
    sResponse += "</datalist> <button>Set</button type='submit'> </form>";
    HTTPSERVERResponse(sResponse);

    // Aktion
    HTTPSERVERResponse_P(P_PART1_1);

    //        sResponse = "<form margin:0; style='display:inline;' method='get' action=''> <label>Ziel Aktion </label><input value='";
    sResponse = "<label>Ziel Aktion </label><input value='";
    sprintf(dumsel, "%03d", rtemp->action);
    sResponse += dumsel;
    sResponse += "' type='search' list='Zielaktion' name='task_action";
    sprintf(dumsel, "%03d", rtemp->id);
    sResponse += dumsel;
    sResponse += "' > <datalist id='Zielaktion'>";
    // Predefined List
    sprintf(dumsel, "<option value='%03dDIMM_DOWN'> ", TASK_ACTION_DIMM_DOWN);
    sResponse += dumsel;

    HTTPSERVERResponse(sResponse);

    sprintf(dumsel, "%s'%03dDIMM_UP'> ", chip1, TASK_ACTION_DIMM_UP);
    sResponse = dumsel;
    sprintf(dumsel, "%s'%03dON'> ", chip1, TASK_ACTION_SWITCH_ON);
    sResponse += dumsel;
    sprintf(dumsel, "%s'%03dOFF'> ", chip1, TASK_ACTION_SWITCH_OFF);
    sResponse += dumsel;
    sprintf(dumsel, "%s'%03dValue'> ", chip1, TASK_ACTION_SET_VALUE);
    sResponse += dumsel;
    sResponse += "</datalist> <button>Set</button type='submit'> </form>";
    HTTPSERVERResponse(sResponse);

    if (rtemp->action == TASK_ACTION_SET_VALUE)
    {
      // VaLue
      HTTPSERVERResponse_P(P_PART1_1);

      //          sResponse = "<form margin:0; style='display:inline;' method='get' action=''> <label>Value </label><input value='";
      sResponse = "<label>Value </label><input value='";
      sprintf(dumsel, "%d", rtemp->value);
      sResponse += dumsel;
      sResponse += "' type='search' name='task_value";
      sprintf(dumsel, "%03d", rtemp->id);
      sResponse += dumsel;

      sResponse += "' > <button>Set</button type='submit'> </form>";
      HTTPSERVERResponse(sResponse);
    }
    else
    {
      // VaLue
      /*         sprintf(dumsel, "Value : %d ", rtemp->value);
               sResponse = dumsel;
               HTTPSERVERResponse(sResponse);
        */
    }

    if (1)
    {
      sResponse = "&nbsp; <a href='?pin=";

      sprintf(dumsel, "%03d%03d", TASK_ADD_TASK, rtemp->id);
      sResponse += dumsel;
      sResponse += "'><button>New TASK</button color=2323></a>";
      sResponse += "&nbsp; <a href='?pin=";
      sprintf(dumsel, "%03d%03d", TASK_DELETE_TASK, rtemp->id);
      sResponse += dumsel;
      sResponse += "'><button>Delete TASK</button></a>";
      sResponse += "</section>";
      HTTPSERVERResponse(sResponse);

      // Send the response to the client
      // Split in parts.
      //        HTTPSERVERResponse(sResponse);
      HTTPSERVERResponse_P(P_IP_BORDER_END);
    }
    rtemp = rtemp->next;
    z++;
  }
  if (!z)
  {
    sResponse = "<p><a href=\"?pin=";
    sprintf(dumsel, "%03d%03d", TASK_ADD_TASK, rtemp->id);
    sResponse += dumsel;
    sResponse += "\"><button>New TASK</button color=2323></a>";
    HTTPSERVERResponse(sResponse);
    //      HTTPSERVERResponse_P(P_IP_BORDER_END);
  }
  else
  {

    sResponse = "<p><a href='?pin=";
    sprintf(dumsel, "%03d%03d", TASK_SAVE_TASKS, rtemp->id);
    sResponse += dumsel;
    sResponse += "'><button>Save Tasks</button></a>";
    sResponse += "&nbsp; <a href='?pin=";
    sprintf(dumsel, "%03d%03d", TASK_REMOVE_TASKS, rtemp->id);
    sResponse += dumsel;
    sResponse += "'><button>Remove all Tasks</button></a>";
    HTTPSERVERResponse(sResponse);
    //     HTTPSERVERResponse_P(P_IP_BORDER_END);
  }
  // HTTPSERVERResponse("<style type='text/css'> input[type=text] {height: 40px; width: 20px; } </style> <form action='/home' method='get'> <input type='text' size='78' name='Suche'>");
  HTTPSERVERResponse_P(P_IP_BORDER_END);
}

#if USE_HWCONFIG == 1

void html_config2()
{
  String sResponse;
  String dusel;
  char dumsel[40];
  int cnt = 0, eventid;
  HTTPSERVERResponse(htmlborder(760, 5,"#87a2db", "#0"));
  html_home();
  html_std_xbutton_intro();
  while (cnt < MCU_PINS) //
  {
    eventid = 1500 + cnt;
    // sResponse = decode_HW(&hw_mcu[cnt],sResponse);
    dusel = "Port ";
    dusel += cnt;

    if (bitRead(hw_mcu[cnt].pin_status, PS_ON))
    {
      html_std_xbutton(dusel, eventid, 255, "Green");
    }
    else
    {
      html_std_xbutton(dusel, eventid, 255, "Red");
    }
    cnt++;
  }
  html_std_xbutton_end();
  if (selected_port != 255)
  {
    sprintf(dumsel, "Port %d Beschreibung", selected_port);
    // sResponse="Port "; sResponse +=selected_port; sResponse +=" Beschreibung";
    html_InputStringField(dumsel, hw_mcu[selected_port].descr, HW_PORT_SET_PORT_DESCR, 1);
    html_std_xbutton_intro();
    if (bitRead(hw_mcu[selected_port].pin_mode, P_IN))
    {
      if (bitRead(hw_mcu[selected_port].pin_status, PS_IN))
        html_std_xbutton("Input", HW_PORT_SET_INPUT_PORT, 255, "Red");
      else
        html_std_xbutton("Input", HW_PORT_SET_INPUT_PORT, 255, "GREEN");
    }
    if (bitRead(hw_mcu[selected_port].pin_mode, P_OUT))
    {
      if (bitRead(hw_mcu[selected_port].pin_status, PS_IN))
        html_std_xbutton("Output", HW_PORT_SET_OUTPUT_PORT, 255, "GREEN");
      else
        html_std_xbutton("Output", HW_PORT_SET_OUTPUT_PORT, 255, "RED");
    }
    if (bitRead(hw_mcu[selected_port].pin_mode, P_PWM))
    {
      if (bitRead(hw_mcu[selected_port].pin_status, PS_PWM))
      {
        html_std_xbutton("PWM", HW_PORT_SET_PWM_PORT, 255, "GREEN");
        html_InputStringField("PWM Wert", "", HW_PORT_SET_PWM_PORT_VALUE, 1);
      }
      else
        html_std_xbutton("PWM", HW_PORT_SET_PWM_PORT, 255, "RED");
    }
    html_std_xbutton_end();
  }
  HTTPSERVERResponse_P(P_IP_BORDER_END);
}

void html_config()
{
  String sResponse;
  char dumsel[32];
  int cnt = 0, eventid;
  selected_port = 255;
  HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
  html_home();
  HTTPSERVERResponse("<h2> Station Config <p><h1> GREEN fields are set , click to set/unset Feature. Not all features can be sucessful enabled when not set at compile time(TFTs, other not i2C Hardware</p>");
  html_std_xbutton_intro();

  while (hw_stationconfig[cnt].descr.length() > 0 && cnt <= 63) // 63 is optional end , can be more
  {
    eventid = 500 + cnt;
    if (bitRead64(station_config, cnt))
      html_std_xbutton(hw_stationconfig[cnt].descr, eventid, 255, "Green");
    else
      html_std_xbutton(hw_stationconfig[cnt].descr, eventid, 255, "Red");
    cnt++;
  }
  html_std_xbutton_end();
  html_std_xbutton_intro();
  cnt = 0;
  while (hw_ext_stationconfig[cnt].descr.length() > 0 && cnt <= 35) // 35 is optional end , can be more
  {
    eventid = 564 + cnt;
    if (bitRead64(ext_station_config, cnt))
      html_std_xbutton(hw_ext_stationconfig[cnt].descr, eventid, 255, "Green");
    else
      html_std_xbutton(hw_ext_stationconfig[cnt].descr, eventid, 255, "Red");
    cnt++;
  }
  html_std_xbutton_end();
  html_std_xbutton_intro();
  html_std_xbutton("HW-settings speichern", SYS_SAVEHW, 255, "Green");
  html_std_xbutton("HW-settings loeschen", SYS_REMOVEHW, 255, "Green");
  html_std_xbutton_end();
  if (bitRead64(station_config, CONFIG_HAS_1WIRE))
    html_InputIntField("1WIRE", onewire_port, HW_CONFIG_SET_1WIRE_DEFAULT_PORT, 0);
  if (bitRead64(station_config, CONFIG_HAS_PIR))
    html_InputIntField("PIR", pir_port, HW_CONFIG_SET_PIR_DEFAULT_PORT, 0);
  if (bitRead64(station_config, CONFIG_HAS_RELAIS1_1))
    html_InputIntField("Relais1", relais1_port, HW_CONFIG_SET_RELAIS1_1_DEFAULT_PORT, 0);
  if (bitRead64(station_config, CONFIG_HAS_RELAIS1_2))
    html_InputIntField("Relais2", relais2_port, HW_CONFIG_SET_RELAIS1_2_DEFAULT_PORT, 0);
  if (bitRead64(station_config, CONFIG_HAS_RELAIS2_1))
    html_InputIntField("Relais3", relais3_port, HW_CONFIG_SET_RELAIS2_1_DEFAULT_PORT, 0);
  if (bitRead64(station_config, CONFIG_HAS_RELAIS2_2))
    html_InputIntField("Relais4", relais4_port, HW_CONFIG_SET_RELAIS2_2_DEFAULT_PORT, 0);
  if (bitRead64(station_config, CONFIG_HAS_IRF520))
    html_InputIntField("RF520", irf520_port, HW_CONFIG_SET_IRF520_PORT, 0);
  if (bitRead64(station_config, CONFIG_HAS_SWITCH))
    html_InputIntField("Switch", switch_port, HW_CONFIG_SET_SWITCH_DEFAULT_PORT, 1);
  if (bitRead64(station_config, CONFIG_HAS_BEEPER))
    html_InputIntField("Beeper", beeper_port, HW_CONFIG_SET_BEEPER_DEFAULT_PORT, 1);
  if (bitRead64(station_config, CONFIG_HAS_2BUTTON))
  {
    html_InputIntField("BUTTON1", buttonx2_1_port, HW_CONFIG_SET_2BUTTON_B1, 0);
    html_InputIntField("BUTTON2", buttonx2_2_port, HW_CONFIG_SET_2BUTTON_B2, 1);
  }
  if (bitRead64(station_config, CONFIG_HAS_SCREEN) || bitRead64(station_config, CONFIG_HAS_ADS1015) || bitRead64(station_config, CONFIG_HAS_CLIENT_ADC))
  {
    html_InputIntField("SDA I2C", oled_sda, HW_CONFIG_SET_OLED_I2C_SDA, 0);
    html_InputIntField("SCL I2C", oled_scl, HW_CONFIG_SET_OLED_I2C_SCL, 1);
  }
  if (bitRead64(station_config, CONFIG_HAS_SDCARD))
  {
    // const char P_IP_BORDER2_INTRO[] PROGMEM = "<div style='width: 600px; background-color: #4A9B1F; border-color: #1F529B ; border: 7px solid #999;'>";

    HTTPSERVERResponse(htmlborder(760, 5, "#1f889b", "#29BFDE"));

    html_InputIntField("MOSI SD", sd_mosi, HW_CONFIG_SET_SD_DEFAULT_MOSI, 0);
    html_InputIntField("MISO SD", sd_miso, HW_CONFIG_SET_SD_DEFAULT_MISO, 1);
    html_InputIntField("SCLK SD", sd_sclk, HW_CONFIG_SET_SD_DEFAULT_SCLK, 0);
    html_InputIntField("CS SD", sd_cs, HW_CONFIG_SET_SD_DEFAULT_CS, 1);
    HTTPSERVERResponse_P(P_IP_BORDER_END);
  }
  if (bitRead64(station_config, CONFIG_HAS_RGBLED) || bitRead64(ext_station_config, CONFIG_USE_NEOPIXEL))
  {
    HTTPSERVERResponse(htmlborder(760, 5, "#5480a5", "#29BFDE"));

    html_InputIntField("RED RGB", rgb_r, HW_CONFIG_SET_RGBLED1_VALUE, 0);
    html_InputIntField("BLUE RGB", rgb_b, HW_CONFIG_SET_RGBLED2_VALUE, 1);
    html_InputIntField("GREEN RGB", rgb_g, HW_CONFIG_SET_RGBLED3_VALUE, 0);
    HTTPSERVERResponse_P(P_IP_BORDER_END);
  }
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {
    HTTPSERVERResponse(htmlborder(760, 5, "#1f9b95", "#29BFDE"));

    html_InputIntField("MOSI TFT", tft_mosi, HW_CONFIG_SET_TFT_DEFAULT_MOSI, 0);
    html_InputIntField("MISO TFT", tft_miso, HW_CONFIG_SET_TFT_DEFAULT_MISO, 1);
    html_InputIntField("SCLK TFT", tft_sclk, HW_CONFIG_SET_TFT_DEFAULT_SCLK, 0);
    html_InputIntField("CS TFT", tft_cs, HW_CONFIG_SET_TFT_DEFAULT_CS, 1);
    html_InputIntField("DC TFT", tft_dc, HW_CONFIG_SET_TFT_DEFAULT_DC, 0);
    html_InputIntField("RST TFT", tft_rst, HW_CONFIG_SET_TFT_DEFAULT_RST, 1);
    HTTPSERVERResponse_P(P_IP_BORDER_END);
  }

  if (bitRead64(station_config, CONFIG_HAS_TOUCH) && (BUILD_SYS != SYS_ESP32_TFT2432R || BUILD_SYS != SYS_ESP32_TFT3248R || BUILD_SYS != SYS_ESP32_TFT8048C || BUILD_SYS != SYS_ESP32_TFT4880C))
  {
    html_InputIntField("TOUCH_CS", touch_cs, HW_CONFIG_SET_TOUCH_CS, 1);
    html_InputIntField("TOUCH_IRQ", touch_irq, HW_CONFIG_SET_TOUCH_IRQ, 0);
  }
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {

    html_InputIntField("OLED I2C Adresse ", oled_addr, HW_CONFIG_SET_OLED_ADDRESS, 0);
  }
  if (bitRead64(ext_station_config, CONFIG_HAS_NRF24L01))
  {
    HTTPSERVERResponse(htmlborder(760, 5, "#4A9B1F", "#29BFDE"));

    html_InputIntField("NRF24L01 CE ", nrf_ce, HW_CONFIG_SET_NRF_CE, 0);
    html_InputIntField("NRF24L01 CS", nrf_cs, HW_CONFIG_SET_NRF_CS, 1);
    HTTPSERVERResponse_P(P_IP_BORDER_END);
  }

  html_std_xbutton_end();
  html_config2();
  HTTPSERVERResponse_P(P_IP_BORDER_END);
}

#endif

void html_email()
{
  String sResponse;
  char dumsel[32];

  HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
  html_home();
  // sResponse = "<FONT SIZE=-1>";
  html_InputStringField("SMTP Host Name", smtp_host, SYS_SMTP_HOST, 1);
  html_InputStringField("Sender Email Adress", sender_email, SYS_SENDER_EMAIL, 1);
  html_InputStringField("Sender Pass", sender_pass, SYS_SENDER_PASS, 1);
  html_InputStringField("Receiver Email Adress", receiver_email, SYS_RECEIVER_EMAIL, 1);

  HTTPSERVERResponse("<p></p>");
  if (email_is_active)
    html_std_button("Mail is active", SYS_MAIL_TOGGLE, 255, "Red");
  else
    html_std_button("Mail is INactive", SYS_MAIL_TOGGLE, 255, "BLUE");
  html_std_button("Send TestMail", SYS_TESTMAIL, 255, "Red");
  html_std_xbutton_intro();
  html_std_xbutton("Config speichern", SYS_SAVE_EMAIL_CONFIG, 255, "Green");
  html_std_xbutton("Config loeschen", SYS_REMOVE_EMAIL_CONFIG, 255, "Green");
  html_std_xbutton_end();
  //
  // HTTPSERVERResponse("<form action='/form'> <label for='fname'>First name:</label><input type='text' id='fname' name='fname'><br><br> <label for='lname'>Last name:</label> <input type='text' id='lname' name='lname'><br><br> <input type='submit' value='Submit'></form>");

  HTTPSERVERResponse_P(P_IP_BORDER_END);
  // HTTPSERVERResponse(webalert_str);
}

void html_target_list(_rtask *rtemp)
{
  String sResponse;
  char dumsel[64];
  char chip1[] = "<option value=";
  sResponse = "<p>";
  HTTPSERVERResponse(sResponse);
  HTTPSERVERResponse_P(P_PART1_1);
  //      <form margin:0; style='display:inline;' method='get' action=''>
  sResponse = "<label>Zielgeraet </label><input value='";
  sprintf(dumsel, "%03d", rtemp->target);
  sResponse += dumsel;
  sResponse += "' type='search' list='Zielgeraet' name='task_target";
  sprintf(dumsel, "%03d", rtemp->id);
  sResponse += dumsel;
  sResponse += "' > <datalist id='Zielgeraet'>";
  // Predefined List
  sprintf(dumsel, "<option value='%03dNO_DEVICE'> ", TASK_TARGET_IDLE);
  sResponse += dumsel;
  HTTPSERVERResponse(sResponse);

  sprintf(dumsel, "%s'%03dRelais1'> ", chip1, TASK_TARGET_RELAIS1);
  sResponse = dumsel;
  sprintf(dumsel, "%s'%03dRelais2'> ", chip1, TASK_TARGET_RELAIS2);
  sResponse += dumsel;
  sprintf(dumsel, "%s'%03dServo'> ", chip1, TASK_TARGET_SERVO);
  sResponse += dumsel;
  sprintf(dumsel, "%s'%03dDimmer'> ", chip1, TASK_TARGET_DIMMER);
  sResponse += dumsel;
  HTTPSERVERResponse(sResponse);
  sprintf(dumsel, "%s'%03dRelais3'> ", chip1, TASK_TARGET_RELAIS3);
  sResponse = dumsel;
  sprintf(dumsel, "%s'%03dRelais4'> ", chip1, TASK_TARGET_RELAIS4);
  sResponse += dumsel;
  for (int u = 0; u < 8; u++)
  {
    sprintf(dumsel, "%s'%03dPCF3_Port%d ON'> ", chip1, HW_KC868_A16_D3P0_ON + u, u);
    HTTPSERVERResponse(dumsel);
    sprintf(dumsel, "%s'%03dPCF3_Port%d OFF'> ", chip1, HW_KC868_A16_D3P0_OFF + u, u);
    HTTPSERVERResponse(dumsel);
  }
  for (int u = 0; u < 8; u++)
  {
    sprintf(dumsel, "%s'%03dPCF4_Port%d'> ON", chip1, HW_KC868_A16_D4P0_ON + u, u);
    HTTPSERVERResponse(dumsel);
    sprintf(dumsel, "%s'%03dPCF4_Port%d'> OFF", chip1, HW_KC868_A16_D4P0_OFF + u, u);
    HTTPSERVERResponse(dumsel);
  }

  HTTPSERVERResponse(sResponse);

  for (int u = 0; u < 8; u++)
  { // Relais 8fach
    sprintf(dumsel, "%s'%03dRelais1_%d'> ", chip1, TASK_TARGET_RELAIS1_1 + u, u + 1);
    HTTPSERVERResponse(dumsel);
  }
  HTTPSERVERResponse("</datalist> <button>Set</button type='submit'> </form>");
}

void html_mqtt_list(_rtask *rtemp)
{
  String sResponse;
  char dumsel2[128], dumsel[80];
  char chip1[] = "<option value=";
  sResponse = "<p>";
  rem_stat *rs_begin = rem_base;
  int evt_base = HW_MQTT_CONTROL;
  int zaehl = 0, device_zaehl = 0, findi = 0;
  int cnts = 0;

  if (rs_begin == NULL)
    return;
  HTTPSERVERResponse(sResponse);
  HTTPSERVERResponse_P(P_PART1_1);
  //      <form margin:0; style='display:inline;' method='get' action=''>
  sResponse = "<label>MQTTLISTE </label><input value='";
  sprintf(dumsel, "%03d", rtemp->target);
  sResponse += dumsel;
  sResponse += "' type='search' list='MQTTLISTE' name='task_target";
  sprintf(dumsel, "%03d", rtemp->id);
  sResponse += dumsel;
  sResponse += "' > <datalist id='MQTTLISTE'>";
  // Predefined List
  HTTPSERVERResponse(sResponse);

  while (rs_begin->prev != NULL)
    rs_begin = rs_begin->prev;

  do
  {
    werte *messi = rs_begin->messung;
    if (messi != NULL)
    {
      int funi = 0;
      while (messi->prev != NULL)
        messi = messi->prev;
      do
      {
        sprintf(dumsel2, "<option value='%03d-REXAPPS/remote/%s/%s/%s/%s/OUT'>", cnts++, rs_begin->ort, rs_begin->stname, rs_begin->geraetegruppe, messi->devicename);
        HTTPSERVERResponse(String(dumsel2));

        if (messi->next != NULL)
          messi = messi->next;
        else
          funi = 1;
        device_zaehl++;
      } while (!funi);
    }

    if (rs_begin->next != NULL)
    {
      rs_begin = rs_begin->next;
      evt_base++;
    }
    else
      findi = 1;
  } while (!findi);
  HTTPSERVERResponse("</datalist> <button>Set</button type='submit'> </form>");
}

int action_id = HW_REMSTAT_DEVICE;
rem_stat *remstat_focus;

void remstat_control(int eventid)
{
  // String ziel,command;
  char ziel[32], command[32];
  sprintf(ziel, "http://%s/?%03d=255", remstat_focus->IP, eventid - HW_REMSTAT_DEVICE);
  RexPrintfQ((char *) "\rPOST an %s , Command: %s", ziel, command);
  post_data(String(ziel), "");
}

void Remstat_DelStation()
{
  rem_stat *rs_begin = rem_base, dumsel;
  int zaehl = 0, device_zaehl = 0, findi = 0;

  if (rs_begin == NULL || remstat_subpage < 1)
    return;
  while (rs_begin->prev != NULL)
    rs_begin = rs_begin->prev;
  do
  {
    if (zaehl++ == remstat_subpage) // found
    {
      if (rs_begin->next != NULL)
      {
        rs_begin->prev->next = rs_begin->next;
        rs_begin->next->prev = rs_begin->prev;
      }
      else // last element
      {
        rs_begin->prev->next = rs_begin->next;
      }
      rem_base = rs_begin->prev;
      RexPrintfQ((char *) "\r Delete Station %s\n", rs_begin->stname);
      delete rs_begin;
      return;
    }
    if (rs_begin->next != NULL)
    {
      rs_begin = rs_begin->next;
    }
    else
      findi = 1;
  } while (!findi);
}

char *name_to_ip(char *name)
{

  rem_stat *rs_begin = rem_base;
  RexPrintfQ((char *) "Suche %s", name);
  if (rs_begin == NULL)
    return ("000.000.000.000");
  while (rs_begin->prev != NULL)
    rs_begin = rs_begin->prev;
  while (rs_begin->next != NULL)
  {
    if (!strcmp(rs_begin->stname, name))
    {
      RexPrintfQ((char *) " IP : %s", rs_begin->IP);
      return rs_begin->IP;
    }
    rs_begin = rs_begin->next;
  }
  return ("000.000.000.000");
}

void id_list(char *listname, int field_id, int evt_base)
{
  rem_stat *rs_begin = rem_base;
  String sResponse;
  char dumsel[62];
  // int evt_base = HW_REMSTAT_CONTROL;
  int zaehl = 0, device_zaehl = 0, findi = 0;

  int taskid;

  char chip1[] = "<option value=";
  // Predefined List

  if (rs_begin == NULL)
    return;
  HTTPSERVERResponse_P(P_PART1_1);
  while (rs_begin->prev != NULL)
    rs_begin = rs_begin->prev;
  sResponse = "<p><label>";
  sResponse += listname;
  sResponse += "</label><input isize='62' style='background-color:Yellow;' value='";
  sprintf(dumsel, "%03d", field_id);
  sResponse += dumsel;
  sResponse += "' list='";
  sResponse += listname;
  sResponse += "' name='", // sResponse += listname; sResponse  +="'";
      sprintf(dumsel, "%03d", evt_base);
  sResponse += dumsel;
  sResponse += "'> <datalist id='";
  sResponse += listname;
  sResponse += "'>";
  HTTPSERVERResponse(sResponse);
  sprintf(dumsel, "<option value='%03dNO_DEVICE'> </option>", TASK_TARGET_IDLE);
  sResponse = dumsel;
  HTTPSERVERResponse(sResponse);

  do
  {
    // sprintf(dumsel

    if (1)
    {

      if (bitRead64(rs_begin->rem_station_config, CONFIG_HAS_RELAIS1_1))
      {
        sprintf(dumsel, "%s'%03d%s:Relais1 ON'> </option>", chip1, RELAIS1_ON, rs_begin->stname);
        sResponse = dumsel;
        sprintf(dumsel, "%s'%03d%s:Relais1 OFF'></option>", chip1, RELAIS1_OFF, rs_begin->stname);
        sResponse += dumsel;
        HTTPSERVERResponse(sResponse);
      }
      if (bitRead64(rs_begin->rem_station_config, CONFIG_HAS_RELAIS1_2))
      {
        sprintf(dumsel, "%s'%03d%s:Relais2 ON'> </option>", chip1, RELAIS2_ON, rs_begin->stname);
        sResponse = dumsel;
        sprintf(dumsel, "%s'%03d%s:Relais2 OFF'> </option>", chip1, RELAIS2_OFF, rs_begin->stname);
        sResponse += dumsel;
        HTTPSERVERResponse(sResponse);
      }

      if (bitRead64(rs_begin->rem_station_config, CONFIG_HAS_RELAIS2_1))
      {
        sprintf(dumsel, "%s'%03d%s:Relais3 ON'> </option>", chip1, RELAIS3_ON, rs_begin->stname);
        sResponse = dumsel;
        sprintf(dumsel, "%s'%03d%s:Relais3 OFF'> </option>", chip1, RELAIS3_OFF, rs_begin->stname);
        sResponse += dumsel;
        HTTPSERVERResponse(sResponse);
      }
      if (bitRead64(rs_begin->rem_station_config, CONFIG_HAS_RELAIS2_2))
      {
        sprintf(dumsel, "%s'%03d%s:Relais4 ON'> </option>", chip1, RELAIS4_ON, rs_begin->stname);
        sResponse = dumsel;
        sprintf(dumsel, "%s'%03d%s:Relais4 OFF'> </option>", chip1, RELAIS4_OFF, rs_begin->stname);
        sResponse += dumsel;
        HTTPSERVERResponse(sResponse);
      }
    }
    if (rs_begin->next != NULL)
    {
      rs_begin = rs_begin->next;
      evt_base++;
    }
    else
      findi = 1;
  } while (!findi);
  HTTPSERVERResponse("</datalist>"); // <button>Set</button type='submit'> </form>");
  //    HTTPSERVERResponse(webalert_str);
}

void html_remstat()
{
  rem_stat *rs_begin = rem_base;
  String sResponse;
  char dumsel[32];
  int evt_base = HW_REMSTAT_CONTROL;
  int zaehl = 0, device_zaehl = 0, findi = 0;

  if (rs_begin == NULL)
    return;
  HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
  html_home();

  html_std_xbutton_intro();
  while (rs_begin->prev != NULL)
    rs_begin = rs_begin->prev;

  do
  {
    // sprintf(dumsel
    html_std_fatbutton(rs_begin->stname, evt_base, 255, "GREEN");
    if (zaehl++ == remstat_subpage)
    {
      HTTPSERVERResponse("Server IP:");
      HTTPSERVERResponse(rs_begin->IP);
      HTTPSERVERResponse("<br>");
      werte *messi = rs_begin->messung;
      remstat_focus = rs_begin;
      html_std_xbutton_intro();
      if (messi != NULL)
      {
        int funi = 0;
        while (messi->prev != NULL)
          messi = messi->prev;
        do
        {
          char coli[] = "GREEN";
          if (strlen(messi->wert) == 2)
            strcpy(coli, "RED");

          html_std_xbutton(messi->devicename, evt_base, 255, "CYAN");
          // HTTPSERVERResponse(messi->devicename);

          if (!strcmp(messi->devicename, "RELAIS1"))
          {
            html_std_xbutton("ON", action_id + RELAIS1_ON, 255, coli);
            html_std_xbutton("OFF", action_id + RELAIS1_OFF, 255, "BROWN");
          }
          else if (!strcmp(messi->devicename, "RELAIS2"))
          {
            html_std_xbutton("ON", action_id + RELAIS2_ON, 255, coli);
            html_std_xbutton("OFF", action_id + RELAIS2_OFF, 255, "BROWN");
          }
          else if (!strcmp(messi->devicename, "RELAIS3"))
          {
            html_std_xbutton("ON", action_id + RELAIS3_ON, 255, coli);
            html_std_xbutton("OFF", action_id + RELAIS3_OFF, 255, "BROWN");
          }
          else if (!strcmp(messi->devicename, "RELAIS4"))
          {
            html_std_xbutton("ON", action_id + RELAIS4_ON, 255, coli);
            html_std_xbutton("OFF", action_id + RELAIS4_OFF, 255, "BROWN");
          }
          else
          {
            html_std_xbutton(messi->wert, evt_base, 255, "WHITE");
            // HTTPSERVERResponse(messi->wert);
          }

          if (messi->next != NULL)
            messi = messi->next;
          else
            funi = 1;
          device_zaehl++;
        } while (!funi);
      }
      if (remstat_subpage)
      {
        HTTPSERVERResponse("<p>");
        html_std_xbutton("Delete Station !!!!", HW_REMSTAT_DEL_STATION, 255, "YELLOW");
        html_std_xbutton("Station Config !!!!", HW_REMSTAT_STATION_CONFIG, 255, "RED");
      }
      html_std_xbutton_end();
    }
    if (rs_begin->next != NULL)
    {
      rs_begin = rs_begin->next;
      evt_base++;
    }
    else
      findi = 1;
  } while (!findi);

  html_std_xbutton_end();
  HTTPSERVERResponse_P(P_IP_BORDER_END);
  //    HTTPSERVERResponse(webalert_str);
}

void html_radiobutton(String rid, String labelo, int event, int wert, bool checki)
{
  HTTPSERVERResponse("<input type='radio' id='" + rid + "' name='" + String(event) + "' value='" + String(wert) + " ' ");
  if (checki)
    HTTPSERVERResponse("checked ");
  HTTPSERVERResponse("> <label for='" + rid + "'>" + labelo + "</label>");
}

#if HAS_IR == 1 || FILEBROWSER == 1
void filelist_select(int eventid, int deviceid)
{
  char dumsel[48];
  int evt_base = FILE_LIST_MENU;

  int xy = 0;
  while (xy < filelist.filecnt)
  {
    if (evt_base == file_event)
    {
      sprintf(dumsel, "/%s", filelist.files[xy]->filename);
      html_std_xbutton(dumsel, evt_base, 255, "RED");
      switch (deviceid)
      {
      case 0:
#if HAS_IR == 1
        load_IR(dumsel);
#endif
        break;

      case 1:
#if eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eC3OLED && eTFT_DEVICE != eJC4880

        RexPrintfQ((char *) "\n Draw Pic on x:%d y:%d  File : %s", touchi_x, touchi_y, dumsel);
        if (filemode != REXO_FS_HTTP)
        {
          if (strstr(dumsel, ".jpg"))
            tft.drawJpgFile(ACTIVE_DISK, dumsel);
          else if (strstr(dumsel, ".bmp"))
            tft.drawBmpFile(ACTIVE_DISK, dumsel, touchi_x, touchi_y);
        }
        else
        {
          sprintf(dumsel, "http://%s/%s", html_pic_url, filelist.files[xy]->filename);
          //         tft.drawJpgUrl(dumsel);
        }
#endif
        break;
      default:
        break;
      }
    }
    evt_base++;
    xy++;
  }
}

void html_IRMenu()
{
  // static byte isloaded = 0;

  int evt_base = IR_BUTTONS, x;
  if (desktop == NULL)
    return;
  touch_btn *anfang = desktop;

  if (anfang != NULL)
  {
    while (anfang->prev != NULL)
    {
      anfang = anfang->prev;
    }
  }

  // 320x240 Display x 2 =640x480;
  int tft_h = DUB_FAKTOR * TFT_HEIGHT, tft_w = DUB_FAKTOR * TFT_WIDTH;
  if (tft_rotation == 1 || tft_rotation == 3)
  {
    x = tft_h;
    tft_h = tft_w;
    tft_w = x;
  }
  HTTPSERVERResponse(html_div(tft_h, tft_w, 5, tft_w, "BLUE", "BLACK"));
  // HTTPSERVERResponse(html_buttonxy(anfang[x1]->ix, ,anfang[x1]->ix,anfang[x1]->action_id,"anfang[x1]->itext,anfang[x1]->acolor));
  HTTPSERVERResponse("<form method='get' action='' >");
  int goon = 1;
  while (goon)
  {
    if (evt_base == ir_event)
    {
      HTTPSERVERResponse(html_buttonxy(anfang->iw * DUB_FAKTOR, anfang->ih * DUB_FAKTOR, anfang->ix * DUB_FAKTOR, anfang->iy * DUB_FAKTOR, anfang->action_id,
                                       anfang->itext, String(anfang->acolor), String(anfang->itcolor), anfang->itsize * 10 * DUB_FAKTOR));
    }
    else
    {
      HTTPSERVERResponse(html_buttonxy(anfang->iw * DUB_FAKTOR, anfang->ih * DUB_FAKTOR, anfang->ix * DUB_FAKTOR, anfang->iy * DUB_FAKTOR, anfang->action_id, anfang->itext,
                                       String(anfang->icolor), String(anfang->itcolor), anfang->itsize * 10 * DUB_FAKTOR));
    }
    if (anfang->next != NULL)
      anfang = anfang->next;
    else
      goon = 0;
  }
  HTTPSERVERResponse("</form></div>");
}

void html_filelist(int deviceid)
{
  static byte isloaded = 255;

  // String sResponse;
  char dumsel[32];
  int evt_base = FILE_LIST_MENU;
  //    if(filemode == REXO_FS_HTTP) { http_getDir(html_pic_url,file_filter); return; }
  //   listDir(SD, "/",file_filter,0);
  //   if(!isloaded) listDir(LittleFS, "/",file_filter,0);
  if (isloaded != filemode)
  {
    if (filemode == REXO_FS_HTTP)
    {
      http_getDir(html_pic_url, file_filter);
    }
    else
      listDir(ACTIVE_DISK, "/", file_filter, 0);
    isloaded = filemode;
  }
  if (deviceid == 0)
  {
    HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
    html_home();
    html_std_xbutton_intro();
  }
  int xy = 0;
  while (xy < filelist.filecnt)
  {
    sprintf(dumsel, "/%s", filelist.files[xy]->filename);
    if (evt_base == file_event)
    {
      if (deviceid == 0)
        html_std_xbutton(dumsel, evt_base++, 255, "RED");
      RexPrintfQ((char *) "---------Selected :%s", dumsel);
    }
    else
      html_std_xbutton(dumsel, evt_base++, 255, "WHITE");
    xy++;
  }
  if (deviceid == 0)
  {
    html_std_xbutton_end();
    html_std_xbutton_intro();
    if (bitRead64(station_config, CONFIG_HAS_IR))
    {
      html_std_xbutton("Load seleted IR file", FILE_LIST_IRLOAD, 255, "GREEN");
      html_std_xbutton("SAVE IR Buttons", IR_BUTTONS_SAVE, 255, "BLUE");
    }
    html_std_xbutton("Load Background", FILE_LIST_BGLOAD, 255, "YELLOW");
    html_std_xbutton("Refresh List", FILE_LIST_REFRESH, 255, "BLUE");
    html_std_xbutton_end();
    html_InputStringField("Datei Filter", file_filter, FILE_LIST_MENU_FILTER, 1);
    html_std_xbutton_intro();

    if (bitRead64(station_config, CONFIG_HAS_IR))
    {
      html_std_xbutton("IR Tasten Programmierung, Alle TASTEN wenn nicht unten eine Taste selektiert ist", IR_PROGRAMMIUNG, 255, "CYAN");
    }
    HTTPSERVERResponse("<br>");
    if (bitRead64(station_config, CONFIG_HAS_SDCARD))
      html_std_xbutton("SDCARD", HW_SET_ACTIVE_DISK_SD, 255, "WHITE");
    html_std_xbutton("LittleFS", HW_SET_ACTIVE_DISK_LittleFS, 255, "WHITE");
    html_std_xbutton("HTTP", HW_SET_ACTIVE_DISK_HTTP, 255, "WHITE");
    if (bitRead64(station_config, CONFIG_HAS_SCREEN))
      html_std_xbutton("WEBCAM", HW_SET_VIDEOCAM, 255, "WHITE");

#if HAS_IR == 1
    if (ir_event)
      html_InputStringField("Rename selected button", rem_data[ir_event - IR_BUTTONS].keyname, IR_BUTTONS_RENAME, 1);
#endif
    HTTPSERVERResponse_P(P_IP_BORDER_END);
    HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
    html_std_xbutton_intro();
  }
  //   HTTPSERVERResponse(html_buttonxy(400, 500,200,9999,"TEST123","BROWN"));

  /*   evt_base=IR_BUTTONS;
     for(int x1=0; x1 < IR_CHANNEL_CNT; x1++)
     {

                    if(evt_base == ir_event) { html_std_xbutton(rem_data[x1].keyname,evt_base++,255,"YELLOW"); HTTPSERVERResponse(" "); }
                    else { html_std_xbutton(rem_data[x1].keyname,evt_base++,255,"RED"); HTTPSERVERResponse(" "); }
  //       sprintf(dumsel,"0X%X<br>",myIR.keylist[x1].keycode); HTTPSERVERResponse(dumsel);

     }
     html_std_xbutton_end();
      html_std_xbutton_intro();
 //   HTTPSERVERResponse("button { background-color: blue; width: 200px; font-size: 20px; padding: 10px; border-radius: 5px; border: 3px solid yellow; color: white; cursor: pointer;");
     HTTPSERVERResponse("<button style='width: 200px; position:absolute; left:240; top:440; font-size: 20px; padding: 10px; border-radius: 5px;' name='9999' type='submit' value='Iam The TEST Button' </button>");
  */
  html_std_xbutton_end();
  HTTPSERVERResponse_P(P_IP_BORDER_END);

  html_IRMenu();

  //    HTTPSERVERResponse(webalert_str);
}

#endif

#if BUILD_SYS == SYS_SOLAR || STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_SOLAR2 || BUILD_SYS == SYS_ESP32_TFT3248R || BUILD_SYS == SYS_ESP32_TFT2424C || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_WEBRADIO || BUILD_SYS == SYS_ESP32_TFT4848C || eTFT_DEVICE == eI2C_REMOTE_TFT || BUILD_SYS == SYS_P4_DEV
// #define ENTRIES_PER_BUTTON  12    // Anzahl variablen im array touch_btn, bei Änderungen anpassen

void touchbtn_control(int eventid, String istring)
{
  touchbtn_control(eventid, istring.c_str());
}
/*
  touch_btn *btn_begin = desktop;
  int cnti = 0, bid;
  int field_nr = eventid - HW_TOUCH_BUTTONS;
  bid = ((int)field_nr / ENTRIES_PER_BUTTON); // Nummer
  while (btn_begin->prev != NULL) btn_begin = btn_begin->prev;
  while (btn_begin->next != NULL && bid != cnti)
  {
    btn_begin = btn_begin->next;
    cnti++;
    RexPrintfQ((char *) "\n bid :%d cnti:%d", bid, cnti);
  }
  RexPrintfQ((char *) "\rTOUCH Event %d -> Nbid: %d -> FieldNr:%d Switched:%d  ISTRING:%s\n", eventid, bid, field_nr, field_nr - (cnti * 10), istring);
  // for(int x=0;x < ENTRIES_PER_BUTTON; x++)
  {
    switch ((field_nr) - (cnti * ENTRIES_PER_BUTTON))
    {
    case 0:
      strcpy(btn_begin->itext, istring.c_str());
      break;
    case 1:
      btn_begin->ix = istring.toInt();
      break;
    case 2:
      btn_begin->iy = istring.toInt();
      break;
    case 3:
      btn_begin->iw = istring.toInt();
      break;
    case 4:
      btn_begin->ih = istring.toInt();
      break;
    case 5:
      btn_begin->icolor = istring.toInt();
      break;
    case 6:
      btn_begin->acolor = istring.toInt();
      break;
    case 7:{
      char ext_dum[32];
      String stri;
      stri=istring.startsWith(":");
                RexPrintfQ((char *) "\nSTRING :");

     RexPrintflnQ(stri);
      if(stri.length())
      {
          RexPrintflnQ(stri);
      }
      else btn_begin->action_id = istring.toInt();
    }
      break;
    case 8:
      btn_begin->itsize = istring.toInt();
      break;
    case 9:
      btn_begin->itcolor = istring.toInt();
      break;
    case 10:
      btn_begin->radius = istring.toInt();
      break;
    case 11:
      strcpy(btn_begin->target_IP, istring.c_str());
      break;
    case 12:
      btn_begin->typ = istring.toInt();
      break;
    case 13:
      btn_begin->off_action_id = istring.toInt();
      break;

    default:
      break;
    }
  }
  repaint_buttons = 1;
}
*/

void touchbtn_control(int eventid, char *istring)
{
  static byte noip = 0;

  touch_btn *btn_begin = desktop;
  int cnti = 0, bid;
  int field_nr = eventid - HW_TOUCH_BUTTONS;
  bid = ((int)field_nr / ENTRIES_PER_BUTTON); // Nummer
  while (btn_begin->prev != NULL)
    btn_begin = btn_begin->prev;
  while (btn_begin->next != NULL && bid != cnti)
  {
    btn_begin = btn_begin->next;
    cnti++;
    RexPrintfQ((char *) "\n bid :%d cnti:%d", bid, cnti);
  }
  RexPrintfQ((char *) "\rTOUCH Event %d -> Nbid: %d -> FieldNr:%d Switched:%d  ISTRING:%s\n", eventid, bid, field_nr, field_nr - (cnti * 10), istring);
  // for(int x=0;x < ENTRIES_PER_BUTTON; x++)
  {
    switch ((field_nr) - (cnti * ENTRIES_PER_BUTTON))
    {
    case 0:
      strcpy(btn_begin->itext, istring);
      break;
    case 1:
      btn_begin->ix = atoi(istring);
      break;
    case 2:
      btn_begin->iy = atoi(istring);
      break;
    case 3:
      btn_begin->iw = atoi(istring);
      break;
    case 4:
      btn_begin->ih = atoi(istring);
      break;
    case 5:
      btn_begin->icolor = atoi(istring);
      break;
    case 6:
      btn_begin->acolor = atoi(istring);
      break;
    case 7:
    {
      char dummy[32];
      // String stri;
      if (strlen(istring) > 4)
      {
        for (int i = 0; i < strlen(istring) - 3; i++)
        {

          if (istring[3 + i] != ':')
          {
            dummy[i] = istring[3 + i];
            dummy[i + 1] = 0;
          }
          else
            i = 32;
        }
        RexPrintfQ((char *) "\nSTRING :%s ++ ", dummy);
        strcpy(btn_begin->target_IP, name_to_ip(dummy));
        noip = 1;
      }
      RexPrintfQ((char *) "\nSTRING :%s ++ ", dummy);

      RexPrintflnQ(istring);
      btn_begin->action_id = atoi(istring);
    }
      noip = 1;
      break;
    case 8:
      btn_begin->itsize = atoi(istring);
      break;
    case 9:
      btn_begin->itcolor = atoi(istring);
      break;
    case 10:
      btn_begin->radius = atoi(istring);
      break;
    case 11:
     // if (!noip)
        strcpy(btn_begin->target_IP, istring);
      noip = 0;
      break;
    case 12:
      btn_begin->typ = atoi(istring);
      break;
    case 13:
      btn_begin->off_action_id = atoi(istring);
      break;

    default:
      break;
    }
  }
  repaint_buttons = 1;
}

void html_touchbtn()
{
  touch_btn *btn_begin = desktop;
  String sResponse;
  char dumsel[32];
  int evt_base = HW_TOUCH_BUTTONS;
  int zaehl = 0, device_zaehl = 0;

  HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
  html_home();
  HTTPSERVERResponse_P(P_IP_BORDER_END);
  int goon = 1;
  if (btn_begin != NULL)
  {

    //      html_std_xbutton_intro();
    while (btn_begin->prev != NULL)
      btn_begin = btn_begin->prev;
    do
    {
      HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
      html_form1("/buttonform");
      //      html_std_xbutton_intro();
      HTTPSERVERResponse("<h1>Button " + String(zaehl) + "</h1>");
      /* html_radiobutton("ButtonType","buttontype",1,true);
       html_radiobutton("ButtonType","buttontype",2,false);
       */
      html_xInputStringField("Bezeichnung:", btn_begin->itext, evt_base++, X_BLANK);
      html_xInputIntField("X:", btn_begin->ix, evt_base++, X_BLANK);
      html_xInputIntField("Y:", btn_begin->iy, evt_base++, X_BLANK);
      html_xInputIntField("Laenge:", btn_begin->iw, evt_base++, X_BLANK);
      html_xInputIntField("Hoehe:", btn_begin->ih, evt_base++, 0);
      char tusch[] = "ON;001;OFF;000";
      html_xInputIntField("Farbe aktiv:", btn_begin->icolor, evt_base++, X_BLANK);
      html_xInputIntField("Farbe inaktiv:", btn_begin->acolor, evt_base++, X_BLANK);
      html_xInputIntField("Action ID:", btn_begin->action_id, evt_base++, X_BLANK);
      // id_list("ActionID", btn_begin->action_id, evt_base++);
      html_xInputIntField("Text Size:", btn_begin->itsize, evt_base++, X_BLANK);
      html_xInputIntField("Text Farbe:", btn_begin->itcolor, evt_base++, 0);
      html_xInputIntField("Radius(>=180 = Kreis) :", btn_begin->radius, evt_base++, X_BLANK);
      html_xInputStringField("IP Adresse Remote Station:", btn_begin->target_IP, evt_base++, X_BLANK);
      html_xInputIntField("Button TYP: 0 = Button,1 = Switch", btn_begin->typ, evt_base++, X_CR);
      html_xInputIntField("OFF Action_ID", btn_begin->off_action_id, evt_base++, X_BLANK);

      if (btn_begin->next != NULL)
        btn_begin = btn_begin->next;
      else
        goon = 0;
      HTTPSERVERResponse("<p>");
      HTTPSERVERResponse(html_button(9999, "Speichern", "BROWN"));
      html_std_xbutton_end();
      HTTPSERVERResponse_P(P_IP_BORDER_END);
      zaehl++;
      //       evt_base+=10;
    } while (goon);
    //    html_std_xbutton_end();
    HTTPSERVERResponse("</form");
  }

  html_form1("");
  html_std_xbutton_intro();

  html_std_xbutton("ADD new Buttons", HW_TOUCH_BUTTONS_ADD, 255, "WHITE");
  html_std_xbutton("SAVE Buttons", HW_TOUCH_BUTTONS_SAVE, 255, "WHITE");
  html_std_xbutton("LOAD Buttonlist", HW_TOUCH_BUTTONS_LOAD, 255, "WHITE");
  html_std_xbutton("DEL Button", HW_TOUCH_BUTTONS_DEL, 255, "WHITE");
  html_std_xbutton("Reload Screen", HW_TOUCH_BUTTONS_RELOADSCREEN, 255, "WHITE");
  HTTPSERVERResponse("<p>");
  //   html_std_xbutton("TOUCH Recalibration",HW_TOUCH_CALIBRATION,255,"RED");

  html_std_xbutton_end();
  HTTPSERVERResponse_P(P_IP_BORDER_END);
  if (BUILD_SYS != SYS_SOLAR2){

#if HAS_IR == 1 || FILEBROWSER == 1  
    html_IRMenu();
#endif    
  }
  //    HTTPSERVERResponse(webalert_str);
}
#endif

int kellertuerstatus;

void html_stdpage()
{
  unsigned long ultimeout = millis() + 250;
  char dumsel[120];
  String message = "", sCmd;
  String sResponse;
  int http_request_id = 0;
  int taskid = 0;
  int skippy = 0;
  {
    { // Standard Start Home Page --------------------------------------------------------------------------------------------

      //      HTTPSERVERResponse_P(P_IP_PAGE_INTRO);
      HTTPSERVERResponse(htmlborder(800, 5, "#4A9B1F", "#29BFDE"));
      if (onewires_found)
      {
        sResponse = "<FONT SIZE=4>";
        int x1 = 0;
        while (x1 < onewires_found)
        {
          sResponse += "<p><h2> Temp";
          sResponse += x1 + 1;
          sResponse += ": ";
          sResponse += onewirepool[x1].messwert;
          sResponse += " Grad </a></p>";
          x1++;
        }
        sResponse += "<FONT SIZE=3>";
        HTTPSERVERResponse(sResponse);
      }
      if (extern_temp != 0)
      {
        sResponse = "<p><h2> Temperature Terrasse ";
        sResponse += extern_temp;
        sResponse += " Grad </a></p>";
        HTTPSERVERResponse(sResponse);
      }
      if (intern_temp != 0)
      {
        sResponse = "<p><h2> Temperature Wohnzimmer ";
        sResponse += intern_temp;
        sResponse += " Grad </a></p>";
        HTTPSERVERResponse(sResponse);
      }
      if (bitRead64(station_config, CONFIG_HAS_LIGHTSENSOR))
      {
        sResponse += "<h2>  Light :";
        sprintf(dumsel, "%d", light_value);

        sResponse += dumsel;
        sResponse += " LUX </a></p>";
        HTTPSERVERResponse(sResponse);
      }
      if (bitRead64(station_config, CONFIG_HAS_ENS160))
      {
        sResponse = "<h2>  CO2:";
        sprintf(dumsel, "%d", esn160_co2);
        sResponse += dumsel;
        sResponse += " PPM </a></p>";
        HTTPSERVERResponse(sResponse);
        sResponse = "TEMP ENS160:";
        sprintf(dumsel, "%2.1f", esn160_temp);
        sResponse += dumsel;
        sResponse += " Grad</a></p>";
        HTTPSERVERResponse(sResponse);
        sResponse = "Humidity:";
        sprintf(dumsel, "%d", esn160_humi);
        sResponse += dumsel;
        sResponse += " %</a></p>";
        HTTPSERVERResponse(sResponse);
        sResponse = "TVOC:";
        sprintf(dumsel, "%d", esn160_tvoc);
        sResponse += dumsel;
        sResponse += " PPB </a></p>";
        HTTPSERVERResponse(sResponse);
      }
#if HAS_RS485 == 1

      if (bitRead64(station_config, CONFIG_HAS_EPEVER_RS485)) //
      {
        if (rs485DataReceived)
        {
          sResponse = "<FONT SIZE=3><p><form style='display:inline;' method='get' action=''><table id=coll><caption>Epever via RS485</caption><tr><th> Batterie Spannung";
          sResponse += " : ";
          sprintf(dumsel, "%2.2f V", bvoltage);
          sResponse += dumsel;
          sResponse += " </th>";
          HTTPSERVERResponse(sResponse);
          sResponse = "<p><th> Batterie Lade Strom";

          sResponse += " : ";
          sprintf(dumsel, "%2.2f A", battChargeCurrent);
          sResponse += dumsel;
          sResponse += " </th>";
          HTTPSERVERResponse(sResponse);
          sResponse = "<p><th> Batterie Verbleibend";
          sResponse += " : ";
          sprintf(dumsel, "%2.2f %", bremaining);
          sResponse += dumsel;
          sResponse += " </th>";
          HTTPSERVERResponse(sResponse);
          sResponse = "<p><th> Load Leistung";
          sResponse += " : ";
          sprintf(dumsel, "%2.2f Watt", lpower);
          sResponse += dumsel;
          sResponse += " </th></tr><tr>"; // Umbruch
          HTTPSERVERResponse(sResponse);
          sResponse = "<p><th> Load Strom";
          sResponse += " : ";
          sprintf(dumsel, "%2.2f A", lcurrent);
          sResponse += dumsel;
          sResponse += " </th>";
          HTTPSERVERResponse(sResponse);
          sResponse = "<p><th> Panel Spannung";
          sResponse += " : ";
          sprintf(dumsel, "%2.2f V", pvvoltage);
          sResponse += dumsel;
          sResponse += " </th>";
          HTTPSERVERResponse(sResponse);
          sResponse = "<p><th> Panel Strom";
          sResponse += " : ";
          sprintf(dumsel, "%2.2f A", pvcurrent);
          sResponse += dumsel;
          sResponse += " </th>";
          HTTPSERVERResponse(sResponse);
          sResponse = "<p><th> Panel Leistung";
          sResponse += " : ";
          sprintf(dumsel, "%2.2f Watt", pvpower);
          sResponse += dumsel;
          sResponse += " </th>";
          HTTPSERVERResponse(sResponse);
        }
        else
          HTTPSERVERResponse("<p><th> !!! CONNECTION TO EPEVER FAILED !!!</th>");
        HTTPSERVERResponse("</tr></table></form></p>");
      }
#endif
#if BUILD_SYS == SYS_FEUCHTE_LICHT
      {
        //   sResponse="<FONT SIZE=3><p><table id=sepa><caption>Messwerte</caption><tr>";
        HTTPSERVERResponse("<FONT SIZE=3><p><table id=sepa><caption>Messwerte</caption><tr>");

        for (int x = 0; x < ACTIVE_ADCS; x++)
        {
          sResponse = "<th>";
          switch (x)
          {
          case 0:
            sResponse += " Feuchte 1";
            break;
          case 1:
            sResponse += " Feuchte 2";
            break;
          case 2:
            sResponse += " Feuchte 3";
            break;
          case 3:
            sResponse += " Feuchte 4";
            break;

          default:
            break;
          }
          if (adc_data_mode)
            sprintf(dumsel, ":%2.2f ", analog_printables[x]);
          else
            sprintf(dumsel, ":%2.2f ", analog_values[x]);
          sResponse += dumsel;
          sResponse += " </th>";
          if (x == 3)
            sResponse += "</tr><tr>";
          HTTPSERVERResponse(sResponse);
        }
        HTTPSERVERResponse("</tr></table></p>");

        //    sResponse ="<FONT SIZE=3>";
        //    HTTPSERVERResponse(sResponse);
#if BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLAR2
        if (solar_automode == TRUE)
          HTTPSERVERResponse_P(P_SOLARMODE2);
        else
          HTTPSERVERResponse_P(P_SOLARMODE1);
#endif
      }

#elif ACTIVE_ADCS > 1
      {
        //   sResponse="<FONT SIZE=3><p><table id=sepa><caption>Messwerte</caption><tr>";
        HTTPSERVERResponse("<FONT SIZE=3><p><table id=sepa><caption>Messwerte</caption><tr>");

        for (int x = 0; x < ACTIVE_ADCS; x++)
        {
          sResponse = "<th>";
          switch (x)
          {
          case 0:
            sResponse += " Batterie A:";
            break;
          case 1:
            sResponse += " Lipo A:";
            break;
          case 2:
            sResponse += " Panel A:";
            break;
          case 3:
            sResponse += " Inverter A:";
            break;
          case 4:
            sResponse += " Batterie1 V:";
            break;
          case 5:
            sResponse += " Batterie2 V:";
            break;
          case 6:
            sResponse += " Batterie3 V:";
            break;
          case 7:
            sResponse += " Panel V:";
            break;

          default:
            break;
          }
          if (adc_data_mode)
            sprintf(dumsel, "%2.2f ", analog_printables[x]);
          else
            sprintf(dumsel, "%2.2f ", analog_values[x]);
          sResponse += dumsel;
          sResponse += " </th>";
          if (x == 3)
            sResponse += "</tr><tr>";
          HTTPSERVERResponse(sResponse);
        }
        HTTPSERVERResponse("</tr></table></p>");

        //    sResponse ="<FONT SIZE=3>";
        //    HTTPSERVERResponse(sResponse);

        if (solar_automode == TRUE)
          HTTPSERVERResponse_P(P_SOLARMODE2);
        else
          HTTPSERVERResponse_P(P_SOLARMODE1);
      }
#endif

#if BUILD_SYS != SYS_ROLLO_KOMBI && BUILD_SYS != SYS_2xROLLO && BUILD_SYS != SYS_WEBRADIO
      if (bitRead64(station_config, CONFIG_HAS_I2C_CLIENT) && MAX_ADCS > 0)
      {
        sResponse = "<h2><p> Feuchtemessungszyklus ";
        sprintf(dumsel, "%d Sekunden", adc_sleep);
        sResponse += dumsel;

        for (int x = 0; x < MAX_ADCS; x++)
        {
          sResponse += "<h2><p>  Feuchte";
          sprintf(dumsel, "%d: %d   Offset: %d", x, feuchte.sensor[x].messwert, feuchte.sensor[x].offset);
          sResponse += dumsel;
          if (feuchte.sensor[x].adc_opt == ADC_REVERSE)
            sResponse += " REVERSE";
          else
            sResponse += " Normal";
          sResponse += " % </a></p>";
        }
        sResponse += "<FONT SIZE=-2>";
        HTTPSERVERResponse(sResponse);
      }
      if (bitRead64(station_config, CONFIG_HAS_VOLTMETER))
      {

        sResponse = "<FONT SIZE=+2><p> Batterie Voltage : <FONT SIZE=+3>";
        sprintf(dumsel, "%.1f Volt", voltage1);
        sResponse += dumsel;
        sResponse += "</a></p><FONT SIZE=1>";
        if (is_running_at24)
          sprintf(dumsel, "<p>System running in 24 Voltage Mode");
        else
          sprintf(dumsel, "<p>System running in 12 Voltage Mode");
        sResponse += dumsel;

        HTTPSERVERResponse(sResponse);
      }

      if (bitRead64(station_config, CONFIG_HAS_VOLTMETER12))
      {

        sResponse = "<FONT SIZE=+2><p> Batterie / Vin Voltage : <FONT SIZE=+3>";
        sprintf(dumsel, "%.1f Volt", voltage1);
        sResponse += dumsel;
        sResponse += "<FONT SIZE=+2><p> Panel Spannung : <FONT SIZE=+3>";
        sprintf(dumsel, "%.1f Volt", voltage2);
        sResponse += dumsel;
        sResponse += "</a></p><FONT SIZE=1>";
        if (is_running_at24)
          sprintf(dumsel, "<p>System running in 24 Voltage Mode");
        else
          sprintf(dumsel, "<p>System running in 12 Voltage Mode");
        sResponse += dumsel;

        HTTPSERVERResponse(sResponse);
      }
      if (bitRead64(station_config, CONFIG_HAS_SINGLE_ADC))
      {

        sResponse = "<FONT SIZE=+2><p> Batterie / Vin Voltage : <FONT SIZE=+3>";
        sprintf(dumsel, "%.1ld Volt", adc_value);
        sResponse += dumsel;
        HTTPSERVERResponse(sResponse);
      }

      if (bitRead64(station_config, CONFIG_HAS_VENTIL))
      {
        /*       sResponse = "<p>Heizung <a href=\"?pin=002VENTIL1PLUS\"><button>waermer</button></a>&nbsp;<a href=\"?pin=001VENTIL1MINUS\"><button>kaelter</button></a>&nbsp;";
               sResponse += "<a href=\"?pin=003VENTIL1AUS\"><button>aus</button></a>&nbsp;<a href=\"?pin=004VENTIL1VOLL\"><button>voll</button></a>";
               sResponse += "&nbsp;<a href=\"?pin=807REFRESH\"><button>REFRESH PAGE</button></a</p>";
               sResponse += "<p>Heizung ";*/
        sResponse = "";
        HTTPSERVERResponse_P(P_VENT1);
        for (int x = 0; x < 11; x++)
        {
          if (x != ventil_stand)
            sprintf(dumsel, "<a href=\"?pin=016VENTIL1_%d\"><button>%d</button></a>&nbsp;", x + 30, x);
          else
            sprintf(dumsel, "<a href=\"?pin=016VENTIL1_%d\"><button  style=\"background-color:#128888;\">%d</button></a>&nbsp;", x + 30, x);
          sResponse += dumsel;
        }
        HTTPSERVERResponse(sResponse);
        // sResponse += "<a href=\"?pin=100VENTIL1KALI\"><button>KALIBRIERUNG</button></a>&nbsp;";
        // sResponse += "&nbsp;<a href=\"?pin=005FORCECLOSE\"><button>Force close</button></a></p>";
        HTTPSERVERResponse_P(P_VENT2);
        if (motor_toggle)
          HTTPSERVERResponse_P(P_VENT3);
        else
          HTTPSERVERResponse_P(P_VENT4);
        //       sResponse += "</p>";
        //       HTTPSERVERResponse(sResponse);
      }

      //      if (servo_port != 0xff)
      if (bitRead64(station_config, CONFIG_HAS_SERVO))
      {
        sResponse = "<p>Dachfenster <a href=\"?pin=020SERVOPLUS\"><button>hoch</button></a>&nbsp;<a href=\"?pin=021SERVOMINUS\"><button>runter</button></a>&nbsp;";
        sResponse += "<a href=\"?pin=024SERVOZU\"><button>zu</button></a>&nbsp;<a href=\"?pin=025SERVOAUF\"><button>auf</button></a>";
        sResponse += "<a href=\"?pin=026SERVOMID1\"><button>mid1</button></a>&nbsp;<a href=\"?pin=027SERVOMID2\"><button>mid2</button></a>";
        sResponse += " Aktuelle Position :";
        sResponse += servopos;
        sResponse += "</p>";
        HTTPSERVERResponse(sResponse);
      }
      if (bitRead64(station_config, CONFIG_HAS_STEPPER))
      {
        sResponse = "<p>Dachfenster Stepper <a href=\"?pin=070STEPPERPLUS\"><button>hoch 1</button></a>&nbsp;<a href=\"?pin=071STEPPERMINUS\"><button>runter 1</button></a>&nbsp;";
        sResponse += "<a href=\"?pin=074STEPPERZU\"><button>runter 100</button></a>&nbsp;<a href=\"?pin=075STEPPERAUF\"><button>auf 100</button></a>";
        sResponse += "<a href=\"?pin=076STEPPER_15DEG\"><button>15 Grad</button></a>&nbsp;<a href=\"?pin=077STEPPER_MINUS15DEG\"><button>-15Grad</button></a>";
        sResponse += " Aktuelle Position :";
        sResponse += servopos;
        sResponse += "</p>";
        HTTPSERVERResponse(sResponse);
      }
      if (bitRead64(station_config, CONFIG_HAS_IRF520))
      {
        sResponse = "<p>DIMMER <a href=\"?pin=060IRF520_OFF\"><button>AUS</button></a>&nbsp;<a href=\"?pin=061IRF520_ON\"><button>AN</button></a>&nbsp;";
        sResponse += "<a href=\"?pin=062IRF520_MIN\"><button>MIN</button></a>&nbsp;<a href=\"?pin=063IRF520_MID\"><button>Mitte</button></a>";
        HTTPSERVERResponse(sResponse);

        //        sResponse += "<a href=\"?pin=026SERVOMID1\"><button>mid1</button></a>&nbsp;<a href=\"?pin=027SERVOMID2\"><button>mid2</button></a>";
        sResponse = "<p><form method='get' action=''><label>Set IRF to: </label><input name='irf_trigger' length=64><input type='submit'></form>";

        sResponse += " Aktuelle Position :";
        sResponse += irfpos;
        sResponse += "</p>";
        HTTPSERVERResponse(sResponse);
      }
      if (bitRead64(station_config, CONFIG_HAS_PIRx3))
      {
        if (pir1_detect)
          sprintf(dumsel, "<p>PIRx3_1 <a href=\"?pin=121\"><button  style=\"background-color:#CBD815;\">ON</button></a>&nbsp;");
        else
          sprintf(dumsel, "<p>PIRx3_1 <a href=\"?pin=121\"><button  style=\"background-color:#128888;\">OFF</button></a>&nbsp;");
        sResponse = dumsel;
        if (pir2_detect)
          sprintf(dumsel, "<p>PIRx3_2 <a href=\"?pin=122\"><button  style=\"background-color:#CBD815;\">ON</button></a>&nbsp;");
        else
          sprintf(dumsel, "<p>PIRx3_2 <a href=\"?pin=122\"><button  style=\"background-color:#128888;\">OFF</button></a>&nbsp;");
        sResponse += dumsel;
        if (pir3_detect)
          sprintf(dumsel, "<p>PIRx3_3 <a href=\"?pin=123\"><button  style=\"background-color:#CBD815;\">ON</button></a>&nbsp;");
        else
          sprintf(dumsel, "<p>PIRx3_3 <a href=\"?pin=123\"><button  style=\"background-color:#128888;\">OFF</button></a>&nbsp;");
        sResponse += dumsel;
        if (relais1_man_set)
          sprintf(dumsel, "<p>PIRx3_AUTO_MODUS <a href=\"?pin=124\"><button  style=\"background-color:#CBD815;\">OFF</button></a>&nbsp;");
        else
          sprintf(dumsel, "<p>PIRx3_AUTO_MODUS<a href=\"?pin=124\"><button  style=\"background-color:#128888;\">ON</button></a>&nbsp;");
        sResponse += dumsel;
        HTTPSERVERResponse(sResponse);
      }
#endif

#if USE_MHZ433 == 1
      if (station_typ != WITTYCLOUD && (bitRead64(station_config, CONFIG_HAS_433_TX)))
      {
        for (int xt = 0; xt < 12; xt++)
        {
          if (rex_switches[xt].onoff)
            sprintf(dumsel, "<p>Schalter %d <a href=\"?pin=010SWITCHON%d\"><button  style=\"background-color:#CBD815;\">ON</button></a>&nbsp;", xt + 1, xt);
          else
            sprintf(dumsel, "<p>Schalter %d <a href=\"?pin=010SWITCHON%d\"><button  style=\"background-color:#128888;\">ON</button></a>&nbsp;", xt + 1, xt);
          sResponse += dumsel;
          sprintf(dumsel, "<a href=\"?pin=011SWITCHOFF%d\"><button  style=\"background-color:#128888;\">OFF</button></a>&nbsp;", xt);
          sResponse += dumsel;
        }
        HTTPSERVERResponse(sResponse);
      }
#endif
      if (bitRead64(station_config, CONFIG_HAS_SWITCH))
      {
        if (window_status)
          sprintf(dumsel, "<p>Fenster ZU </p>");
        else
          sprintf(dumsel, "<p>Fenster AUF </p>");
        HTTPSERVERResponse(dumsel);
        html_std_xbutton_intro();
        if (switch_inverted)
          html_std_xbutton("SWITCH Invert AUS", SWITCH_INVERT_OFF, 255, "Red");
        else
          html_std_xbutton("SWITCH Invert AN", SWITCH_INVERT_ON, 255, "Green");
        // html_std_xbutton("SWITCH Invert AUS",SWITCH_INVERT_OFF,255,"Green");
        html_std_xbutton_end();
      }

      if (bitRead64(station_config, CONFIG_HAS_FROSTWAECHTER))
      {
        html_InputFloatField("Frostwaechter Heizung EIN Temperatur", temp_on, SET_FROST_EIN, 0);
        HTTPSERVERResponse("</p>");
        html_InputFloatField("Frostwaechter Heizung AUS Temperatur", temp_off, SET_FROST_AUS, 0);
        HTTPSERVERResponse("</p>");
        sprintf(dumsel, "<p>Aktuelle FROST Einstellung : EIN %f  -- AUS %f ", temp_on, temp_off);
        sResponse = dumsel;
        HTTPSERVERResponse(sResponse);
      }

      // Rahmen Anfang
      HTTPSERVERResponse_P(P_IP_BORDER_INTRO);

      if (bitRead64(station_config, CONFIG_HAS_RELAISx8) || bitRead64(station_config, CONFIG_HAS_I2C_RELAISx8))
      {
        HTTPSERVERResponse("<p>");

        for (int x = 0; x < relais_cnt; x++)
        {
          html_std_xbutton_intro();
          HTTPSERVERResponse(relais_name[x]);
          HTTPSERVERResponse("    ");
          if (pinmode[x] == INACTIVE_STATE)
            html_std_xbutton("ON", RELAIS1_1_ON + x, 255, "#CBD815");
          else
            html_std_xbutton("OFF", RELAIS1_1_OFF + x, 255, "#128888");
          /*          html_std_xbutton("ON", RELAIS1_1_ON + x, 255, "#128888");
                  HTTPSERVERResponse("<tab align=left>");
                  html_std_xbutton("OFF", RELAIS1_1_OFF + x, 255, "#128888");
            */

          html_std_xbutton_end();
        }
        HTTPSERVERResponse("</p>");
      }

      if (bitRead64(station_config, CONFIG_HAS_RELAIS1_1))
      {
        if (bitRead64(station_config, CONFIG_HAS_ROLLO))
        {
          html_std_xbutton_intro();
          if (relais1_onoff)
            html_std_xbutton("Rollo Hoch", RELAIS1_ON, 255, "Red");
          else
            html_std_xbutton("Rollo Hoch", RELAIS1_ON, 255, "Green");
          html_std_xbutton("STOP", RELAIS1_OFF, 255, "Green");
          html_std_xbutton_end();
        }
#if BUILD_SYS == SYS_KELLERTUER
        else
        {
          html_std_xbutton_intro();
          if (!relais1_onoff)
            html_std_xbutton("Aussenstrahler Aus", RELAIS1_ON, 255, "GREEN");
          else
            html_std_xbutton("Aussenstrahler Aus", RELAIS1_OFF, 255, "RED");
          html_std_xbutton_end();
        }
#else
        else
        {
          html_std_xbutton_intro();
          if (relais1_onoff)
            html_std_xbutton("Relais1 An", RELAIS1_ON, 255, "Red");
          else
            html_std_xbutton("Relais1 An", RELAIS1_ON, 255, "Green");
          html_std_xbutton("Relais1 Aus", RELAIS1_OFF, 255, "Green");
          html_std_xbutton_end();
        }
#endif
      }
#if (USE_LTE)      
      if (bitRead64(ext_station_config, CONFIG_HAS_LTEMODUL))
      {
        html_std_xbutton_intro();
        html_InputStringField("SMS NUMMER", (String)lte_nummer, SYS_LTE_NUMBER, 0);
        html_InputStringField("SMStext, Set schickt ab", lte_sms_text, SYS_LTE_TEXT, 0);
        html_std_xbutton_end();
      }
#endif
      if (bitRead64(station_config, CONFIG_HAS_RELAIS1_2))
      {
        if (bitRead64(station_config, CONFIG_HAS_ROLLO))
        {
          html_std_xbutton_intro();
          if (relais2_onoff)
            html_std_xbutton("Rollo Runter", RELAIS2_ON, 255, "Red");
          else
            html_std_xbutton("Rollo Runter", RELAIS2_ON, 255, "Green");
          html_std_xbutton("Stop", RELAIS2_OFF, 255, "Green");
          html_std_xbutton_end();
        }
#if BUILD_SYS == SYS_KELLERTUER 
        if(bitRead64(ext_station_config, CONFIG_HAS_FINGERPRINTREADER))
        {
          html_std_xbutton_intro();
          if (!relais2_onoff && !kellertuerstatus)
            html_std_xbutton("Tueroeffner AN", SYS_PREP_TUER_PASS, 255, "GREEN");
          else
          {

            html_std_xbutton("Tueroeffner Aus", RELAIS2_OFF, 255, "RED");
            if (kellertuerstatus)
              html_InputStringField("Passwort", "", SYS_TUER_PASS, 0);
          }
          html_std_xbutton_end();
        }
#else
        else
        {
          html_std_xbutton_intro();
          if (relais2_onoff)
            html_std_xbutton("Relais1 An", RELAIS2_ON, 255, "Red");
          else
            html_std_xbutton("Relais2 An", RELAIS2_ON, 255, "Green");
          html_std_xbutton("Relais2 Aus", RELAIS2_OFF, 255, "Green");
          html_std_xbutton_end();
        }
#endif
      }
      if (bitRead64(station_config, CONFIG_HAS_RELAIS2_1))
      {
        if (!bitRead64(station_config, CONFIG_HAS_STELLMOTOR))
        {

          if (bitRead64(station_config, CONFIG_HAS_ROLLO))
          {
            html_std_xbutton_intro();
            if (relais3_onoff)
              html_std_xbutton("Rollo Hoch", RELAIS3_ON, 255, "Red");
            else
              html_std_xbutton("Rollo Hoch", RELAIS3_ON, 255, "Green");
            html_std_xbutton("Stop", RELAIS3_OFF, 255, "Green");
            html_std_xbutton_end();
          }
          else
          {
            html_std_xbutton_intro();
            if (relais3_onoff)
              html_std_xbutton("Relais3 An", RELAIS3_ON, 255, "Red");
            else
              html_std_xbutton("Relais3 An", RELAIS3_ON, 255, "Green");
            html_std_xbutton("Relais3 Aus", RELAIS3_OFF, 255, "Green");
            html_std_xbutton_end();
          }
        }
        else
        {
          html_std_xbutton_intro();
          if (relais3_onoff)
            html_std_xbutton("Heizung AN", RELAIS3_ON, 255, "Red");
          else
            html_std_xbutton("Heizung AN", RELAIS3_ON, 255, "Green");
          html_std_xbutton("Heizung Aus", RELAIS3_OFF, 255, "Green");
          html_std_xbutton_end();
        }
      }
      if (bitRead64(station_config, CONFIG_HAS_RELAIS2_2))
      {
        if (bitRead64(station_config, CONFIG_HAS_ROLLO))
        {
          html_std_xbutton_intro();
          if (relais4_onoff)
            html_std_xbutton("Rollo Hoch", RELAIS4_ON, 255, "Red");
          else
            html_std_xbutton("Rollo Hoch", RELAIS4_ON, 255, "Green");
          html_std_xbutton("Stop", RELAIS4_OFF, 255, "Green");
          html_std_xbutton_end();
        }
        else
        {
          html_std_xbutton_intro();
          if (relais4_onoff)
            html_std_xbutton("Relais4 An", RELAIS4_ON, 255, "Red");
          else
            html_std_xbutton("Relais4 An", RELAIS4_ON, 255, "Green");
          html_std_xbutton("Relais4 Aus", RELAIS4_OFF, 255, "Green");
          html_std_xbutton_end();
        }
      }
      if (bitRead64(station_config, CONFIG_HAS_2BUTTON) && BUILD_SYS == SYS_KELLERTUER)
      {
        if (digitalRead(buttonx2_1_port))
          html_std_text("Tuer zu", "BLUE", "YELLOW");
        else
          html_std_text("Tuer auf", "RED", "BLACK");
      }

      // Ende Rahmen
      HTTPSERVERResponse_P(P_IP_BORDER_END);

      if (bitRead64(station_config, CONFIG_HAS_STELLMOTOR))
      {
        char dumseli[6];
        HTTPSERVERResponse_P(P_IP_BORDER_INTRO);
        html_InputFloatField("Tag Soll", stellmotor_temp_aus, M_STELL_MAX, 0);
        sprintf(dumseli, "%.2d:%.2d", dhour, dmin);
        html_InputStringField("TAG:", dumseli, M_STELL_DAY_TIME, 1);
        html_InputFloatField("Nacht Soll", stellmotor_night_temp_aus, M_STELL_NIGHT_MAX, 0);
        sprintf(dumseli, "%.2d:%.2d", nhour, nmin);
        html_InputStringField("NACHT:", dumseli, M_STELL_NIGHT_TIME, 1);

        // html_InputFloatField("Nacht MIN:",stellmotor_night_temp_an,M_STELL_NIGHT_MIN,1);
        html_std_xbutton_intro();
        if (heizungs_check)
          html_std_xbutton("HEIZUNG_AUTO", HEIZUNG_AUTO_ON, 255, "Red");
        else
          html_std_xbutton("HEIZUNG_AUTO", HEIZUNG_AUTO_ON, 255, "Green");
        html_std_xbutton("Heizung OFF", HEIZUNG_AUTO_OFF, 255, "Green");
        html_std_xbutton_end();
        HTTPSERVERResponse_P(P_IP_BORDER_END);
      }
#if BUILD_SYS == SYS_WEBRADIO || BUILD_SYS == SYS_P4_DEV || BUILD_SYS == SYS_ESP32p4MipiLCD
      html_webradio();
#endif
      //     html_home(); goes up

      HTTPSERVERResponse_P(P_IP_BORDER_END);
    }
    //   sResponse = "";
    sResponse = "&nbsp;<BR> <FONT SIZE=-2><BR>Aufrufz&auml;hler=";
    sResponse += ulReqcount;
    HTTPSERVERResponse(sResponse);
    sResponse = " - Verbindungsz&auml;hler=";
    sResponse += ulReconncount;
#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
    sResponse += (String)freemem(dumsel);
#else
    sResponse += freeMemory();
#endif
    sResponse += "<BR>REXAPPS 2014 - 12/2024 <BR></body></html>";
    HTTPSERVERResponse(sResponse);
  } //! skippy
}

int show_settings = 0;

bool loadPrintHTML()
{
  /*
  // open file for reading.
  File configFile = LittleFS.open("/index.html", "r");
  if(logmodus) RexPrintflnQ((char *) "\n\n HTML FILE index.html");
  if (!configFile)
  {
    if(logmodus) RexPrintflnQ((char *) "Failed to open index.html.");

    return false;
  }

  // Read content from config file.
  String content = configFile.readString();
  configFile.close();
  if(logmodus) RexPrintflnQ(content);
  */
  return true;
}

#include <Wire.h>

void scanPorts_www()
{

#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
  char dumsel[60];
  for (uint8_t i = 0; i < 11; i++)
  {
    for (uint8_t j = 0; j < 11; j++)
    {
      if (i != j)
      {
        sprintf(dumsel, "<p>Scanning (SDA : SCL) - %s : %s", (char *)&portMap[i], (char *)&portMap[j]);
        HTTPSERVERResponse(dumsel);
        Wire.begin(portArray[i], portArray[j]);
        check_if_exist_I2C_www();
        yield();
      }
    }
  }
#endif
}

void html_i2c()
{
  // I2C_init(oled_sda, oled_scl); // Wire Ports

  scanPorts_www();
}

void check_if_exist_I2C_www()
{
  byte error, address;
  int nDevices;
  char dumsel[40];

  nDevices = 0;

  for (address = 1; address < 127; address++)
  {
    // The i2c_scanner uses the return value of
    // the Write.endTransmisstion to see if
    // a device did acknowledge to the address.
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0)
    {
      HTTPSERVERResponse("<p>I2C device found at address 0x");
      if (address < 16)
        HTTPSERVERResponse("0");
      sprintf(dumsel, "%d ", address);
      HTTPSERVERResponse(dumsel);
      nDevices++;
    }
    else if (error == 4)
    {
      //      HTTPSERVERResponse(" Unknow error at address 0x ");
      sprintf(dumsel, "%x HEX", address);
      HTTPSERVERResponse(dumsel);
    }
    yield();
  } // for loop
  if (nDevices == 0)
    HTTPSERVERResponse("No I2C devices found");
  else
    HTTPSERVERResponse("**********************************\n");
  // delay(100);           // wait 1 seconds for next scan, did not find it necessar

  // #endif
}

// HTMlADMInm PAGE

void html_admin() // Main Navigation/Page Buttons
{
  static byte isrun = 0;
  String hcolor = "#FACC2E";
  if (!loadPages(""))
  {

    seite.member_cnt = 1;
    strcpy(seite.members[0].field_name, "Rollo1 hoch");
    strcpy(seite.members[0].action, "http://192.168.2.70/?12=%FF");
    savePages("");
  }
  int x = 0;

  HTTPSERVERResponse_P(P_IP_PAGE_INTRO);

  while (x < seite.member_cnt)
  {
    html_std_POST_button(seite.members[x].field_name, seite.members[x].action, HW_ADMIN_PAGES + x, hcolor);
    if (admin_editmode)
    {
      html_InputStringField("Zieladresse und Action", seite.members[x].action, HW_ADMIN_PG_ACTION + x, 0);
      html_InputStringField("Anzeigename", seite.members[x].field_name, HW_ADMIN_PG_NAME + x, 0);
    }
    // html_std_POST_button(seite.members[x].action,"",HW_ADMIN_PAGES+100+x,hcolor);
    HTTPSERVERResponse("</p>");
    x++;
  }
  // html_std_POST_button_intro();
  html_std_button("EDIT MODE", HW_ADMIN_PG_EDIT, 1, hcolor);
  html_home();
  //  savePages("");
}
// Standard Button , kann Wert zurückgeben(avalue)

void html_std_POST_button(String caption, String post_code, int retcode, String color)
{
  String dumstr;
  HTTPSERVERResponse("<p><form method='get' action='' ><button style='display:inline; background-color:");
  dumstr = color + ";' name='";
  //  HTTPSERVERResponse(caption);
  dumstr += retcode;
  dumstr += "' value='";
  HTTPSERVERResponse(dumstr);
  dumstr = post_code;
  // dumstr+="' type='submit'>" + caption  + "</button></form></p>"; HTTPSERVERResponse(dumstr);
  dumstr += "' type='submit'>" + caption + "</button></form>";
  HTTPSERVERResponse(dumstr);
}

void post_data(String target, String message)
{
  int port = HTTP_POST_PORT;
#if defined ARDUINO_ARCH_AVR || defined ARDUINO_ARCH_SAM

#else
  WiFiClient wifiClient;
  HTTPClient http; // Declare object of class HTTPClient
#ifdef ARDUINO_ARCH_ESP32
  http.begin(target); // Specify request destination
#else
  http.begin(wifiClient, target); // Specify request destination
#endif
  http.addHeader("Content-Type", "application/x-www-form-urlencoded"); // Specify content-type header

  int httpCode = http.POST(message); // Send the request
  if (logmodus)
    RexPrintfQ((char *) "TArget :");
  if (logmodus)
    RexPrintfQ(target);
  if (logmodus)
    RexPrintfQ((char *) "  Mess :");
  if (logmodus)
    RexPrintfQ(message);
  String payload = http.getString(); // Get the response payload
  if (logmodus)
    RexPrintfQ(payload);
#endif
  http.end();
}

char *buffelbuff;

void http_get(String target, String message)
{
  int httpCode;
#if defined ARDUINO_ARCH_AVR || defined ARDUINO_ARCH_SAM

#else
  // WiFiClient wifiClient;
  HTTPClient http; // Declare object of class HTTPClient
#ifdef ARDUINO_ARCH_ESP32
  http.begin(target, HTTP_GET_PORT); // Specify request destination
#else
  WiFiClient wifiClient;
  http.begin(wifiClient, String(target + message)); // Specify request destination
#endif
  // http.addHeader("Content-Type", "application/x-www-form-urlencoded");    //Specify content-type header
  httpCode = http.GET(); // Send the request
  if (logmodus)
    RexPrintfQ((char *) "TArget :");
  if (logmodus)
    RexPrintfQ(target);
  if (logmodus)
    RexPrintfQ((char *) " HTTPCODE: %d  Mess :%s  ", httpCode, message.c_str());
  String payload = http.getString(); // Get the response payload
  buffelbuff = (char *)malloc(payload.length());
  memcpy(buffelbuff, payload.c_str(), payload.length());
  if (logmodus)
    RexPrintfQ(payload);
  if (logmodus)
    RexPrintfQ(buffelbuff);
  free(buffelbuff);
  http.end();
#endif
}

#if !(ESP8266)

uint8_t *jpg_buffer=NULL;
uint32_t jpg_size=0;

#define JPG_CHUNK_SIZE  1024

#define JPGADDI 8

int get_http_file(char *target,char *myuri)
{
uint32_t tim1,tim2;
    HTTPClient http;
    http.setReuse(0);
    http.setTimeout(0);
   // http.begin(target); // Replace with your URL
    http.begin(target, HTTP_GET_PORT,myuri);// Specify request destination
    //File fp=SD_DUMMY.open("/dummy.jpg","w");
    //if(LittleFS.exists("/dummy.jpg")) LittleFS.remove("/dummy.jpg");
    //File sdfile=LittleFS.open("/dummy.jpg","w");
    //if(!sdfile) return 0;
    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK) {

       // http.writeToStream(&sdfile);
        jpg_size = http.getSize(); // Total file size
        int len=jpg_size ;
        if (jpg_size > 0) {
            //if(jpg_buffer != NULL) 
            //jpg_buffer=(uint8_t  *) lv_realloc(jpg_buffer,len);  // free(jpg_buffer);
            //jpg_buffer=(uint8_t *) malloc(len); // Pre-allocate memory to avoid reallocations
            //jpg_buffer=(uint8_t *)lv_malloc(len); // Pre-allocate memory to avoid reallocations
            if(jpg_buffer) heap_caps_free(jpg_buffer);
            jpg_buffer=(uint8_t *)heap_caps_malloc(jpg_size, MALLOC_CAP_SPIRAM);
            if(jpg_buffer != NULL) RexPrintf("\nMalloc %d Bytes erfolgreich",len);
            else { RexPrintf("\nMalloc failed"); return 0;}
        }
        else return 0;
        // Preapare buffer for LVGL Memory usage
        tim1=millis(); 
        WiFiClient* stream = http.getStreamPtr();

        size_t size;
        len=0;
        delay(5);
        while (http.connected() && jpg_size > len) 
        {
            size = stream->available();
            if (size) 
            {
                //LV_LOG_WARN("\r\nStream Size : %d Pos %d",size,cnt);
                // Read a chunk of data
                len += stream->readBytes(&jpg_buffer[len], size);
                //cnt+=len;
            }
            delay(1); 
        }
        http.end();
        tim2=millis();
        RexPrintfln((char *) "Download complete! Loaded %d bytes %d ms.\r\n", jpg_size,tim2-tim1);
        //sdfile.write(jpg_buffer,jpg_size);
        //sdfile.close();
        return 1;
        // Your binary data is now in the 'buffer' variable
    } else {
        RexPrintfln((char *) "HTTP GET failed, error: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end();
    return 0;
}

int http_fill_filelist(char *target,char *fileurl,int pos)
{
#if (USE_LVGL)
uint32_t tim1,tim2;
    HTTPClient http;
    if(pos >= JBUFFERSIZE) return 0;
   // http.begin(target); // Replace with your URL
    char myuri[64];
    sprintf(myuri, "%s%s",URL_SUB_PATH, fileurl);
    http.begin(target, HTTP_GET_PORT,myuri);// Specify request destination
    int httpCode = http.GET();
    if (httpCode == HTTP_CODE_OK) {

       // http.writeToStream(&sdfile);
        jpg_size = http.getSize(); // Total file size
        int len=jpg_size ;
        if (jpg_size > 0) {
            images[pos].imagebuffer =(uint8_t *)heap_caps_realloc(images[pos].imagebuffer,jpg_size, MALLOC_CAP_SPIRAM);
            if(images[pos].imagebuffer != NULL) RexPrintf("\nMalloc %d Bytes erfolgreich",len);
            else { RexPrintf("\nMalloc failed"); return 0;}
            images[pos].imagesize=jpg_size;
        }
        else return 0;
        // Preapare buffer for LVGL Memory usage
        tim1=millis(); 
        WiFiClient* stream = http.getStreamPtr();

        size_t size;
        len=0;
        delay(5);
        while (http.connected() && jpg_size > len) 
        {
            size = stream->available();
            if (size) 
            {
                //LV_LOG_WARN("\r\nStream Size : %d Pos %d",size,cnt);
                // Read a chunk of data
                len += stream->readBytes(&images[pos].imagebuffer[len], size);
                //cnt+=len;
            }
            delay(1); 
        }
        http.end();
        tim2=millis();
        RexPrintfln((char *) "Download complete! Loaded %d bytes %d ms.\r\n", jpg_size,tim2-tim1);
        //sdfile.write(jpg_buffer,jpg_size);
        //sdfile.close();
        return 1;
        // Your binary data is now in the 'buffer' variable
    } else {
        RexPrintfln((char *) "HTTP GET failed, error: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end();
#endif
    return 0;

  }


#define MAX_DIR_ENTRY 1024

uint8_t *cambuffer=NULL;
int cambufflen;

void http_CAMStream(char *url)
{
  int httpCode;
  int nixe, xx = 0, fcnt = 0, fflag;
  char ch, fname[33];
  int port=81;
  if(cambuffer == NULL) cambuffer=(uint8_t *) heap_caps_realloc(cambuffer,320*240*3, MALLOC_CAP_SPIRAM);
#if defined ARDUINO_ARCH_AVR || defined ARDUINO_ARCH_SAM

#else
  // WiFiClient wifiClient;
  HTTPClient http; // Declare object of class HTTPClient
#ifdef ARDUINO_ARCH_ESP32
  http.begin(url, port,"/capture");// Specify request destination
#else
  WiFiClient wifiClient;
  http_client.begin(wifiClient, target); // Specify request destination
#endif
                                   //  http_client.addHeader(message.c_str());    //Specify content-type header
 httpCode = http.GET();                                
 if (httpCode == HTTP_CODE_OK) {

       // http.writeToStream(&sdfile);
        cambufflen = http.getSize(); // Total file size
        int len=cambufflen ;
        if (cambufflen == 0) {
          return;
        }
        // Preapare buffer for LVGL Memory usage
        WiFiClient* stream = http.getStreamPtr();
        size_t size;
        len=0;
        while (http.connected() && cambufflen > len) 
        {
            size = stream->available();
            if (size) 
            {
                //LV_LOG_WARN("\r\nStream Size : %d Pos %d",size,cnt);
                // Read a chunk of data
                len += stream->readBytes(&cambuffer[len], size);
                //cnt+=len;
            }
            delay(1); 
        }
        http.end();
        RexPrintfln((char *) "Download complete! Loaded %d bytes .\r\n", cambufflen);
        rex_lvgl_CAM_show();
        return ;
    } else {
        RexPrintfln((char *) "HTTP GET failed, error: %s\n", http.errorToString(httpCode).c_str());
    }

  http.end();

#endif
}

void http_getDir(String target, String message)
{
  int httpCode;
  int nixe, xx = 0, fcnt = 0, fflag;
  char ch, fname[33];
#if defined ARDUINO_ARCH_AVR || defined ARDUINO_ARCH_SAM

#else
  // WiFiClient wifiClient;
  HTTPClient http_client; // Declare object of class HTTPClient
#ifdef ARDUINO_ARCH_ESP32
  http_client.begin(target, HTTP_GET_PORT,URL_SUB_PATH);// Specify request destination
#else
  WiFiClient wifiClient;
  http_client.begin(wifiClient, target); // Specify request destination
#endif
                                   //  http_client.addHeader(message.c_str());    //Specify content-type header

  reset_filename(URL_SUB_PATH);
  httpCode = http_client.GET(); // Send the request
  // if (logmodus) RexPrintfQ((char *) "TArget :");
  // if (logmodus) RexPrintfQ(target);
  //if logmodus) RexPrintfQ((char *) " HTTPCODE: %d  Mess :%s  Path: %s", httpCode, message.c_str(),URL_SUB_PATH);
  String payload = http_client.getString(); // Get the response payload
  //RexPrintfQ(payload);
  int k=0;
  //while(payload.c_str()[k] != 0) RexPrintfQ("%c",payload.c_str()[k++]);
  nixe = payload.indexOf("<a href=");
  while (nixe > 0 && fcnt < MAX_DIR_ENTRY && nixe < payload.length())
  {
    //RexPrintfQ((char *) "\rFound at %d", nixe);
    nixe += 9;
    xx = 0;
    do
    {
      ch = payload.charAt(nixe++);
      if (ch != '"')
        fname[xx++] = ch;

      //RexPrintfQ(ch);
    } while (ch != '"' && xx < MAXFILELENGTH);
    if (fname[xx - 1] == '/')
    {
      fflag = REXO_FS_DIR;
      fname[xx - 1] = 0;
      //RexPrintflnQ((char *) "--DIRECTORY");
    }
    else fflag = REXO_FS_FILE;
    fname[xx] = 0;
    if (xx && strstr(fname, message.c_str()))
    {
      //RexPrintfQ("Name:%s",fname);
      char dumsel[32];
      int yy = 0;
      nixe = payload.indexOf("</a>", nixe) + 4;
      do
      {

        ch = payload.charAt(nixe++);
        if (ch != ' ' && ch != 'K')
          dumsel[yy++] = ch;

        //RexPrintfQ(ch);
      } while (ch != 'K' && yy < 32);
      dumsel[yy] = 0;

      add_filename(fname, atoi(dumsel), fflag);
      //     filelist.files[fcnt]->fsize=atoi(dumsel);
      //RexPrintfQ((char *) "Size : %s \r", fname);
      fcnt++;
    }
    nixe = payload.indexOf("<a href=", nixe);

  }
  // filelist.filecnt=fcnt;
  //  filelist.pathname="/";
  http_client.end();
  for (int z = 0; z < fcnt; z++) 
  {
    RexPrintflnQ(filelist.files[z]->filename);
    http_fill_filelist(html_pic_url, filelist.files[z]->filename ,z);
  }

#endif
}

#endif
// New Webpage , handles HTTP & HTTPS for ESP8266(only HTTP at the moment) & ESP32

void one_rex_web()
{
  unsigned long ultimeout = millis() + 250;
  char dumsel[32];
  String message = "", sCmd = "";
  String sResponse;
  String sPath = "/";
  String sParam = "";
  int http_request_id = 0;
  int taskid = 0;
  int skippy = 0;
#if USE_HTTPS == 1
  ResourceParameters *my_resi = my_req->getParams();
  //= String(my_req->getRequestString().c_str());

  char wie;
  char tt[3];
  int yy = 0;
  int xr;
  // if(logmodus) RexPrintfQ((char *) "Web : %s\n",&sRequest[0]);
  char buffel[my_req->getRequestString().length() + 1];
  strcpy(buffel, my_req->getRequestString().c_str());
  if (strlen(buffel) > 0)
  {
    sParam = &buffel[2];
  }
  sCmd = sParam.substring(sParam.indexOf('=') + 1);
  RexPrintfQ((char *) "sCMD Len:%d  ", strlen(sCmd.c_str()));
  {

    for (xr = 0; xr < sCmd.length(); xr++)
    {
      wie = sCmd[xr];
      if (wie == '%')
      {
        tt[0] = sCmd[xr + 1];
        tt[1] = sCmd[xr + 2];
        tt[2] = 0;
        wie = atohex(tt);
        xr += 2;
      }
      // RexPrintfQ((char *) "Wie %d - %c  ",wie,wie);
      buffel[yy++] = wie;
    }
    buffel[yy] = 0;
    sCmd = buffel;
    // RexPrintfQ((char *) "\rSCmd %s Tempi %s",sCmd,buffel);
  }

  // int kk=0; while(kk < https_server->args()) RexPrintfQ((char *) "\nARG %d Name:%s %s --",kk,https_server->argName(kk).c_str(),https_server->arg(kk++).c_str());

  // if (my_req->getMethod() == HTTP_POST) RexPrintfQ((char *) "\rHTTP_POST %s\n", sCmd);
#else

  sPath = http_server->uri();
  sParam = http_server->argName(0);
  // if(logmodus) RexPrintfQ((char *) "Web : %s\n",&sRequest[0]);
  sCmd = http_server->arg(0);

#endif
  if (logmodus)
    RexPrintfQ((char *) "Param :");
  if (logmodus)
    RexPrintfQ(sParam);
  if (logmodus)
    RexPrintfQ((char *) "  sPath :");
  if (logmodus)
    RexPrintfQ(sPath);
  if (logmodus)
    RexPrintfQ((char *) "  sCmd :");
  if (logmodus)
    RexPrintfQ(sCmd);
  if (logmodus)
    RexPrintfQ((char *) "  Len : %d\n", sParam.length());
  if (logmodus)
    //  RexPrintf((char *) "   Free Mem:%d   SPIRAM:%d ", ESP.getFreeHeap(), ESP.getFreePsram());
    if (sParam.indexOf("/upload") >= 0)
    {
      RexPrintfQ((char *) "\rUPLOAD");
      //     https_clien (200);
      handleFileUpload();
      return;
    }

  if (sParam.length())
    http_request_id = sParam.toInt();
  RexPrintfQ((char *) "EventID :%d:", http_request_id);
  // Filter some Pathes before

#if USE_ALEXA == 1
  // Look for Alexa API calls. Works only with modified espalexa.
  // Look at saved file in espalexa
  if (sPath.indexOf("/api") >= 0)
  {
    espalexa.handleAlexaApiCall(http_server->uri(), http_server->arg(0));
    return;
  }
#endif

#if (eTFT_DEVICE == eTFT350 || eTFT_DEVICE == ili9341 || eTFT_DEVICE == eGC9A01 || eTFT_DEVICE == eTFT430 || eTFT_DEVICE == eTFT700 || eTFT_DEVICE == eTFT480 || eTFT_DEVICE == eI2C_REMOTE_TFT) && BUILD_SYS != SYS_8266_CLOCK && BUILD_SYS != SYS_TEST 

  if (sPath.indexOf("/buttonform") >= 0) // Touchbutton formulardaten
  {
    RexPrintfQ((char *) "\n FORM called\n");
    int kk = 0;
#if USE_HTTPS == 0
    while (kk < (http_server->args() - 1))
    {
      char dummy[32];
      strcpy(dummy, http_server->arg(kk).c_str());
      RexPrintfQ((char *) "\nARG %d Name:%s %s -- dummy : %s", kk, http_server->argName(kk).c_str(), http_server->arg(kk).c_str(), dummy);
      touchbtn_control(http_server->argName(kk).toInt(), dummy);
      kk++;
    }
#else
    /*   while (kk < (http_server->args() - 1))
       {
         char dummy[32];
         strcpy(dummy,http_server->arg(kk).c_str());
         RexPrintfQ((char *) "\nARG %d Name:%s %s -- dummy : %s",kk,http_server-> argName(kk).c_str(),http_server->arg(kk).c_str(),dummy);
         touchbtn_control(http_server->argName(kk).toInt(), dummy);
         kk++;
       }*/MQTT Setup
#endif
  }
#endif

  if (http_request_id <= 0 && sParam.indexOf("task") < 0)
  {
    int z;
    char tmp[6];
    tmp[0] = sCmd[0];
    tmp[1] = sCmd[1];
    tmp[2] = sCmd[2];
    tmp[3] = 0;
    /*
       /*  while(z < 5)
        {
          if( sCmd[z] >=48 && sCmd[z] <=57)
          {
            tmp[z] = sCmd[z]; tmp[z+1] = 0;
            z++;
          }
          else z=5;
        }*/
    http_request_id = atoi(tmp);
    RexPrintfQ((char *) "EventID Phase2 %s ->:%d:", tmp, http_request_id);
  }
  if (http_request_id >= 1500 && http_request_id <= 2000)
  {
    show_settings = HTML_PORTS; // - HTML_HOME;
    RexPrintfQ((char *) "Show Settings :%d", show_settings);
  }

  // HTML PAGES
  if (http_request_id >= HTML_HOME && http_request_id <= HTML_END_PAGES)
  {
    show_settings = http_request_id; // - HTML_HOME;
    RexPrintfQ((char *) "Show Settings :%d", show_settings);
  }
  if (http_request_id == SYS_INFOTEXT)
  {
    infotext = sCmd;
    //      if(logmodus) {RexPrintfQ((char *) "Infotext bekomme %s gemacht ",sCmd.c_str()); RexPrintflnQ(infotext);}
    sensor_has_changed = 1;
    saveInfo();
    http_request_id = 0; // skip weitere bearbeitung
  }

  if (show_settings >= HTML_END_PAGES || show_settings < HTML_HOME)
    show_settings = 0;
  if (sParam.indexOf("task_target") >= 0)
  {
    sprintf(dumsel, "%03d%03d", TASK_SET_TARGET, read_taskid("task_target", sParam));
    http_request_id = TASK_SET_TARGET;
    sCmd = dumsel + sCmd;
  }

  if (http_request_id > 0)
  {
    RexPrintfQ((char *) "\rHTTP Request %d : Wert : %s", http_request_id, &sCmd[0]);
    rex_http_response(http_request_id, sCmd);
  }
  else if (sPath.indexOf("favicon") >= 0)
  {
    // RexPrintfQ((char *) "\rSKIP");
    skippy = 1;
  }
  // spezial Handling of tasks
  else if (sParam.length() > 0 && sParam.indexOf("task_target") <= 0)
  {
    if (sParam.indexOf("taskstart") >= 0)
    {
      sprintf(dumsel, "%03d%03d", TASK_SET_START_TIME, read_taskid("taskstart", sParam));
      http_request_id = TASK_SET_START_TIME;
      sCmd = dumsel + sCmd;
    }
    /*  if (sParam.indexOf("TPause") >= 0) {
         sprintf(dumsel, "%03d%03d", TASK_SET_RUNFLAGS_PAUSED,read_taskid("TPause", sParam));
        sCmd = dumsel + sCmd;
      }
      if (sParam.indexOf("TAktiv") >= 0) {
        sprintf(dumsel, "%03d%03d", TASK_SET_RUNFLAGS_AKTIV,read_taskid("TAktiv", sParam));
        sCmd = dumsel + sCmd;
      }
  */
    if (sParam.indexOf("taskend") >= 0)
    {
      sprintf(dumsel, "%03d%03d", TASK_SET_END_TIME, read_taskid("taskend", sParam));
      http_request_id = TASK_SET_END_TIME;
      sCmd = dumsel + sCmd;
    }
    else if (sParam.indexOf("task_target") >= 0)
    {
      sprintf(dumsel, "%03d%03d", TASK_SET_TARGET, read_taskid("task_target", sParam));
      http_request_id = TASK_SET_TARGET;
      sCmd = dumsel + sCmd;
    }
    else if (sParam.indexOf("task_action") >= 0)
    {
      sprintf(dumsel, "%03d%03d", TASK_SET_ACTION, read_taskid("task_action", sParam));
      http_request_id = TASK_SET_ACTION;
      sCmd = dumsel + sCmd;
    }
    else if (sParam.indexOf("task_trigger") >= 0)
    {
      sprintf(dumsel, "%03d%03d", TASK_SET_TRIGGER, read_taskid("task_trigger", sParam));
      http_request_id = TASK_SET_TRIGGER;
      sCmd = dumsel + sCmd;
    }
    else if (sParam.indexOf("task_value") >= 0)
    {
      sprintf(dumsel, "%03d%03d", TASK_SET_VALUE, read_taskid("task_value", sParam));
      http_request_id = TASK_SET_VALUE;
      sCmd = dumsel + sCmd;
    }
    /*
    else if (sParam.indexOf("SYS_VOLTAGE24_ON") >= 0 ) {
      http_request_id=SYS_VOLTAGE24_ON;
      sCmd = "906" + sCmd; //
    }
   else if (sParam.indexOf("SYS_VOLTAGE24_OFF") >= 0 ) {
      sCmd = "907" + sCmd; //
      http_request_id=SYS_VOLTAGE24_OFF;
    }*/
    else if (sParam.indexOf("EINGABEFELD") >= 0)
    {
      sCmd = "102" + sCmd; // ADD SET_PASS to String
      http_request_id = EINGABEFELD;
      // if(logmodus) RexPrintfQ((char *) "SETTINGS PASS:%s",&sCmd[0]);  if(logmodus) RexPrintflnQ(sCmd);
    }
    else if (sParam.indexOf("SET_THERMY_TEMP") >= 0)
    {
      sCmd = "106" + sCmd; // ADD SET_PASS to String
      http_request_id = SET_THERMY_TEMP;
      // if(logmodus) RexPrintfQ((char *) "SETTINGS PASS:%s",&sCmd[0]);  if(logmodus) RexPrintflnQ(sCmd);
    }
    else if (sParam.indexOf("irf_trigger") >= 0)
    {
      http_request_id = IRF520_SET;
      sCmd = "064" + sCmd; // IRF_Settings
    }
    if (http_request_id)
      rex_http_response(http_request_id, sCmd);
  }
  //////////////////////
  // Standard section
  //////////////////////
  if (!skippy)
  {
    if (show_settings < 4096)
    {
      ulReqcount++;
      //   read_ds1820();
      if (show_settings == HTML_HOME || show_settings == 0)
      {
        //     if(logmodus) RexPrintfQ((char *) "\n in Web response");

        sResponse = "<html><head><title>";
        sResponse += raum;
        sResponse += " ";
        sResponse += myWiFiIP[3];
        sResponse += "</title>";
        HTTPSERVERResponse(sResponse);
        HTTPSERVERResponse_P(P_TABLE_STYLE_1);

        sResponse = "</head>";
        HTTPSERVERResponse(sResponse);

        sResponse = "<meta style='display:inline;' http-equiv=\"refresh\" content=\"";
        if (show_settings)
          sprintf(dumsel, "120");
        else
          sprintf(dumsel, "%d", http_refresh);
        sResponse += dumsel;
        sResponse += ";url=/\"></meta>";
        HTTPSERVERResponse(sResponse);

        HTTPSERVERResponse_P(P_HTML1_1);
        html_home();
        HTTPSERVERResponse_P(P_IP_HWINF_INTRO);
        sResponse = "<h2>Rexomat " + machine + " " + VERSION + "  " + raum + " BuildSys: " + BUILD_SYS + "   Platform: " + PLATFORM;
        if (bitRead64(station_config, CONFIG_HAS_VENTIL))
        {
          sprintf(dumsel, " CUR_DIFF : %d ", cur_diff);
          sResponse += dumsel;
        }
        HTTPSERVERResponse(sResponse);

        sResponse = "<p> Systemzeit :";
        sprintf(dumsel, "%02d.", days());
        sResponse += dumsel;
        sprintf(dumsel, "%02d.", months());
        sResponse += dumsel;
        sprintf(dumsel, "%02d   -   ", years());
        sResponse += dumsel;
        sprintf(dumsel, "%02d:", hours());
        sResponse += dumsel;
        sprintf(dumsel, "%02d:", minutes());
        sResponse += dumsel;
        sprintf(dumsel, "%02d", seconds());
        sResponse += dumsel;
        HTTPSERVERResponse(sResponse);
        sResponse = "<BR>Sonnenaufgang : ";
        myhome.min2str(dumsel, Sunrise);
        sResponse += dumsel;
        sResponse += " Sonnenuntergang : ";
        myhome.min2str(dumsel, Sunset);
        sResponse += dumsel;
        sResponse += "</p>";
        HTTPSERVERResponse(sResponse);

        if (bitRead64(station_config, CONFIG_HAS_THERMY))
        {
          sResponse = " Zieltemperatur:";
          sprintf(dumsel, "%02d", cur_temp_set);
          sResponse += dumsel;
          //       sResponse += "<FONT SIZE=+2>";
          //      sResponse += "<form method='get' action='settings'><label>Zieltemperatur: </label><input name='SET_THERMY_TEMP' length=64><input value='Set' type='submit'></form>";
          HTTPSERVERResponse(sResponse);
          HTTPSERVERResponse_P(P_HTML1_2);
        }
        HTTPSERVERResponse_P(P_IP_BORDER_END);
      }
    }
    switch (show_settings)
    {
    case HTML_PORTEXPANDER:
      html_portexp();
      break;
    case HTML_ADC:
      html_adc();
      break;
#if HAS_WEBSERIAL == 1
    case HTML_WEBSERIAL:
      html_webserial();
      break;
#endif
    case HTML_EMAIL:
      html_email();
      break;
    case HTML_REMSTAT:
      html_remstat();
      break;
#if BUILD_SYS == SYS_SOLAR || STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_SOLAR2 || BUILD_SYS == SYS_ESP32_TFT3248R || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32_TFT4848C || BUILD_SYS == SYS_WEBRADIO
    case HTML_TOUCHBTN:
      html_touchbtn();
      break;
#endif
    case HTML_ADMIN:
      html_admin();
      break;
#if HAS_IR == 1 || FILEBROWSER == 1
    case HTML_IR:
      html_filelist();
      break;
#endif
#if USE_HWCONFIG == 1
    case HTML_HW:
      html_config();
      break;
#endif
    case HTML_SETTINGS:
      html_settings();
      html_infopage();
      break;
    case HTML_I2C:
      html_i2c();
      break;
    case HTML_PORTS:
      html_config2();
      break;
    case HTML_TASK:
      html_task();
      break;
    default:
      html_stdpage();
      break;
    }
    // }
    // and stop the client
    // https_server->stop();
    if (logmodus)
      RexPrintflnQ((char *) "Client disconnected");
  }
}

#if USE_HTTPS == 0
void stationconfig()
{
  unsigned long ultimeout = millis() + 250;
  char dumsel[120];
  String message = "", sCmd;
  String sResponse;
  int http_request_id = 0;
  int taskid = 0;
  int skippy = 0;

  // Read the first line of the request

  // String sRequest = http_server->uri();
  // if(logmodus) RexPrintflnQ(sRequest);
  String sPath = http_server->uri();
  String sParam = http_server->argName(0);
  // if(logmodus) RexPrintfQ((char *) "Web : %s\n",&sRequest[0]);
  sCmd = http_server->arg(0);

  if (logmodus)
    RexPrintfQ((char *) "Param :");
  if (logmodus)
    RexPrintfQ(sParam);
  if (logmodus)
    RexPrintfQ((char *) "  sPath :");
  if (logmodus)
    RexPrintfQ(sPath);
  if (logmodus)
    RexPrintfQ((char *) "  sCmd :");
  if (logmodus)
    RexPrintfQ(sCmd);
  if (logmodus)
    RexPrintfQ((char *) "  Len : %d\n", sParam.length());
  if (logmodus)
    // RexPrintfQ((char *) "   Free Mem:%d   SPIRAM:%d ", ESP.getFreeHeap(), ESP.getFreePsram());

    if (sParam.length())
      http_request_id = sParam.toInt();
  RexPrintfQ((char *) "EventID :%d:", http_request_id);

  if (http_request_id >= 1500 && http_request_id <= 2000)
  {
    show_settings = HTML_PORTS; // - HTML_HOME;
    RexPrintfQ((char *) "Show Settings :%d", show_settings);
  }

  // HTML PAGES
  if (http_request_id >= HTML_HOME && http_request_id <= HTML_END_PAGES)
  {
    show_settings = http_request_id; // - HTML_HOME;
    RexPrintfQ((char *) "Show Settings :%d", show_settings);
  }

  if (show_settings >= HTML_END_PAGES || show_settings < HTML_HOME)
    show_settings = 0;

  if (http_request_id > 0)
  {
    RexPrintfQ((char *) "\rHTTP Request %d : Wert : %s", http_request_id, &sCmd[0]);
    rex_http_response(http_request_id, sCmd);
  }
  else if (sPath.indexOf("favicon") >= 0)
  {
    RexPrintfQ((char *) "\rSKIP");
    skippy = 1;
  }
  // spezial Hand

  //////////////////////
  // react on parameters
  //////////////////////
  if (!skippy)
  {
    if (show_settings < 4096)
    {
      ulReqcount++;
      //   read_ds1820();

      {
        //     if(logmodus) RexPrintfQ((char *) "\n in Web response");

        sResponse = "<html><head><title>";
        sResponse += raum;
        sResponse += " ";
        sResponse += myWiFiIP[3];
        sResponse += "</title>";
        HTTPSERVERResponse(sResponse);
        HTTPSERVERResponse_P(P_TABLE_STYLE_1);

        sResponse = "</head>";
        HTTPSERVERResponse(sResponse);

        sResponse = "<meta style='display:inline;' http-equiv=\"refresh\" content=\"";
        if (show_settings)
          sprintf(dumsel, "120");
        else
          sprintf(dumsel, "%d", http_refresh);
        sResponse += dumsel;
        sResponse += ";url=/\"></meta>";
        HTTPSERVERResponse(sResponse);

        HTTPSERVERResponse_P(P_HTML1_1);
        HTTPSERVERResponse_P(P_IP_HWINF_INTRO);
        sResponse = "<h2>Rexomat " + machine + " " + VERSION + "  " + raum;
        HTTPSERVERResponse(sResponse);
      }

      html_settings();

      //   sResponse = "";
      sResponse = "&nbsp;<BR> <FONT SIZE=-2><BR>Aufrufz&auml;hler=";
      sResponse += ulReqcount;
      HTTPSERVERResponse(sResponse);
      sResponse = " - Verbindungsz&auml;hler=";
      sResponse += ulReconncount;
      sResponse += " Free Mem : ";
#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
      sResponse += (String)freemem(dumsel);
#else
      sResponse += freeMemory();
#endif
      sResponse += "<BR>REXAPPS 02/2024 <BR></body></html>";
      HTTPSERVERResponse(sResponse);
    } //! skippy
    else
      HTTPSERVERResponse("<p></p>");

    // }
    // and stop the client
    // http_server->stop();
    if (logmodus)
      RexPrintflnQ((char *) "Client disconnected");
  }
}
#endif