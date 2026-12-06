//
//REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
//based on several libraries and snippets from the internet
//
// V0.96 extra file do hold static html Konstants
#if not defined _PRESET_H_
#define _PRESET_H_ 1
#include "rex.h"
//Static HTML
// Forms & Styles & Frames
//const ir_Data P_CHANNEL[24] PROGMEM = {};

//const char P_IP_HWINF_INTRO[] PROGMEM = "<div style='width: 800px; position:absolute; left:240; top:240; background-color: #A589BE; border-color: #1F27C3; border: 7px solid #999;'>";
const char P_IP_HWINF_INTRO[] PROGMEM = "<div style='width: 1100px; background-color: #A589BE; border-color: #1F27C3; border: 7px ;'>";
const char P_IP_PAGE_INTRO[] PROGMEM = "<div style='width: 800x; background-color: #16BBC9; border-color: #4c16c9; border: 7px ;'>";
const char P_IP_TASKPAGE_INTRO[] PROGMEM = "<div style='width: 1100px; background-color: Black; border-color: #C98816; border: 3px ;'>";
const char P_IP_SINGLETASK_INTRO[] PROGMEM = "<div style='width: 1060px; background-color: #16BBC9; bordercolor: Blue; border: 5px ;'>";
const char P_IP_BORDER_INTRO[] PROGMEM = "<div style='width: 700px; background-color: #BDC147; border-color: green; border: 7px ;'>";
const char P_IP_BORDER_END[] PROGMEM = "</div>";
const char P_IP_BORDER2_INTRO[] PROGMEM = "<div style='width: 600px; background-color: #4A9B1F; border-color: #1F529B ; border: 7px ;'>";
const char P_UPLOADBUTTON[] PROGMEM ="<a href=\"/upload\"><button>Upload a file</button></a>";
const char P_UPLOAD[] PROGMEM = "<form method='post' enctype='multipart/form-data'><input type='file' name='name'><input class='button' type='submit' name='/upload' value=''></form>";
const char P_UPLOADBUTTON2SD[] PROGMEM ="<a href=\"/upload2sd\"><button>Upload a file to SDCARD</button></a>";
const char P_UPLOAD2SD[] PROGMEM = "<form method='post' enctype='multipart/form-data'><input type='file' name='name'><input class='button' type='submit' name='/upload2sd' value=''></form>";

const char P_IP_FIELD_INTRO[] PROGMEM = "<form style='display:inline; background-color: #5028c0; border-color:Black; ;border-width:2px; border-style:solid; color:Black;' method='get' action='/'><label>";
const char P_IP_FIELD_END[] PROGMEM = "><input value='Set' style='background-color:DarkGreen; color:Red' type='submit'></form>";
const char P_IP_FIELD_END_NO_SET[] PROGMEM = "><input value='Set' style='background-color:DarkGreen; color:Red' >";
const char P_ADC_DISPLAY[] PROGMEM = "<tab align=right><form style='display:inline; background-color:CadetBlue; border-color:Black; border-width:2px; border-style:solid; color:White;' method='get' action='/'><label> ADC";
const char P_ADC_BUTTON[] PROGMEM = "<p><form method='get' action='' ><button name='99' value='99' type='submit'> Save ADC Config </button>"\
      " <button name='98' value='98' type='submit'> Load ADC Config</button> <button name='88' value='88' type='submit'>";

const char P_SOLARMODE1[] PROGMEM = "<p>Solar_automode is Off, switch to <a href=\"?pin=125\"><button style=\"background-color:#128888;\">ON</button></a></p>";
const char P_SOLARMODE2[] PROGMEM = "<p>Solar_automode is ON , switch to <a href=\"?pin=126\"><button style=\"background-color:#CBD815;\">OFF</button></a></p>";

// Put some HTML Output Constants to PROGMEM -> V0.93, to get more free RAM
const char P_HTML1_1[] PROGMEM = "<font color=\"#000000\"><body bgcolor=\"#d0d0f0\">"\
       "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=yes\"></meta>";

const char P_HTML1_2[] PROGMEM = "<FONT SIZE=2>"\
       "<form method='get' action='settings'><label>Zieltemperatur: </label><input name='SET_THERMY_TEMP' length=64><input value='Set' type='submit'></form>";
/*
const char P_HTML1_2_1[] PROGMEM = "<FONT SIZE=1>"\
       "<form method='get' action=''><label>Frostwächter Heizung EIN Temperatur: </label><input name='SET_FROST_EIN' length=64><input value='Set' type='submit'></form>"\
       "<form method='get' action=''><label>Frostwächter Heizung AUS Temperatur: </label><input name='SET_FROST_AUS' length=64><input value='Set' type='submit'></form>";
*/
#define HTML_INPUT_FIELD(ilabel,iretcode) "<form method='get' action=''><label>"ilabel": </label><input name='"iretcode"' length=64><input value='Set' type='submit'></form>"
       
const char P_VENT1[] PROGMEM = "<p>Heizung <a href=\"?pin=002VENTIL1PLUS\"><button>waermer</button></a>&nbsp;<a href=\"?pin=001VENTIL1MINUS\"><button>kaelter</button></a>&nbsp;"\
        "<a href=\"?pin=003VENTIL1AUS\"><button>aus</button></a>&nbsp;<a href=\"?pin=004VENTIL1VOLL\"><button>voll</button></a>"\
        "&nbsp;<a href=\"?pin=807REFRESH\"><button>REFRESH PAGE</button></a</p><p>Heizung ";

const char P_VENT2[] PROGMEM = "<a href=\"?pin=100VENTIL1KALI\"><button>KALIBRIERUNG</button></a>&nbsp;&nbsp;<a href=\"?pin=005FORCECLOSE\"><button>Force close</button></a></p>";        

const char P_VENT3[] PROGMEM = "&nbsp;<a href=\"?pin=101MOTORTOGGLE\"><button style=\"background-color:#128888;\">Motor Toggle(Achtung)</button></a></p>";
const char P_VENT4[] PROGMEM = "&nbsp;<a href=\"?pin=101MOTORTOGGLE\"><button>Motor Toggle(Achtung)</button></a></p>";
    
const char P_PART1_1[] PROGMEM = "<form margin:0; style='display:inline;' method='get' action=''>";   

const char P_TABLE_STYLE_1[] PROGMEM = "<style> table, th, td { border: 2px solid; padding: 5px; background-color: #df6c20;} #coll{ border-collapse: collapse; background-color: #8db243; color: #ffffff;} #sepa{ border-collapse: separate; margin-top: 2em; }caption { text-align: left; }</style> ";

#endif
