

//
// REXOMAT , software for ESP8266 & ESP32 - 2017-2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"

// Wichtig hier damit OLED richtig kompiliert
#include <OLEDDisplay.h>
#include <OLEDDisplayFonts.h>
#include <OLEDDisplayUi.h>
#include H_WEBSERVER

#if USE_HTTPS == 1
extern A_WEBSERVER *https_server;
#else
extern A_WEBSERVER *http_server;
#endif

disp_field ui_hour(10,10,20,40,"12"),ui_min(20,20,20,40,"24"),ui_sec(30,30,20,40,"36");
ui_object uhrzeit(&ui_hour,&ui_min,&ui_sec);


void PrintFileNameDateTime()
{
  RexPrintfln(F("Code running comes from file "));
  RexPrintfln(F(__FILE__));
  RexPrintf(F("  compiled "));
  RexPrintf(F(__DATE__));
  RexPrintf(F(" "));
  RexPrintfln(F(__TIME__));
}

// ---------------------------------------------------------------------------
// Example NewPingESP8266 library sketch that does a ping about 20 times per second.
// ---------------------------------------------------------------------------

// #include <NewPingESP8266.h>
/*
#define TRIGGER_PIN  12  // Arduino pin tied to trigger pin on the ultrasonic sensor.
#define ECHO_PIN     11  // Arduino pin tied to echo pin on the ultrasonic sensor.
#define MAX_DISTANCE 200 // Maximum distance we want to ping for (in centimeters). Maximum sensor distance is rated at 400-500cm.

NewPingESP8266 sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE); // NewPingESP8266 setup of pins and maximum distance.


void np1_loop() {
  delay(50);                     // Wait 50ms between pings (about 20 pings/sec). 29ms should be the shortest delay between pings.
  RexPrintf((char *) "Ping: ");
  RexPrintf(sonar.ping(150)); // Send ping, get distance in cm and print result (0 = outside set distance range)
  RexPrintfln((char *) "cm");
}

const unsigned int TRIG_PIN=2; //RX
const unsigned int ECHO_PIN=1;
//const unsigned int BAUD_RATE=9600;

void np_setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
//  Serial.begin(BAUD_RATE);
}

void np_loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  const unsigned long duration= pulseIn(ECHO_PIN, HIGH);
  int distance= duration/29/2;
  if(duration==0){
    RexPrintfln((char *) "Warning: no pulse from sensor");
  } else {
    RexPrintf((char *) "distance to nearest object:");
    RexPrintfln(distance);
    RexPrintfln((char *) " cm");
  }
  delay(100);
}

*/

#include <Wire.h>
// define your build in rex.h

// #define HOSTNAME "ESP8266-"
// #define HOSTNAME "REXMCU-"
// String hostname(HOSTNAME);#define PLATFORM  ESP8266
#ifdef ARDUINO_ARCH_ESP8266
#include <ESP8266WiFi.h>
#include <WiFiClient.h>
// #include <ETH.h>
int status = WL_IDLE_STATUS; // the Wifi radio's status
#include H_WEBSERVER
#elif defined ARDUINO_ARCH_ESP32
#include <ETH.h>
#include "soc/soc.h"
#if not defined(CONFIG_IDF_TARGET_ESP32P4) && not defined(CONFIG_IDF_TARGET_ESP32C5)
#include "soc/rtc_cntl_reg.h"
#endif
#include <WiFi.h>
#include <WiFiClient.h>
#include <esp_wifi.h>
int status = WL_IDLE_STATUS; // the Wifi radio's status
#include H_WEBSERVER
#if HAS_BLUETOOTH_SERIAL == 1
                             // ab  V 1.094
#endif
#else
#include H_WEBSERVER
int status = 0;
byte mac[] = {
    0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED};
#endif

#if USE_MHZ433 == 1
#include <RCSwitch.h>
#endif
//////////////////////////////

#include <Dusk2Dawn.h>
Dusk2Dawn myhome(51.5537, 7.5090, 1);
int Sunrise, Sunset;
#ifdef ARDUINO_ARCH_ESP8266
int bootCount = 0;
#elif CONFIG_IDF_TARGET_ESP32
#define THRESHOLD 500  /* Greater the value, more the sensitivity */
RTC_DATA_ATTR int bootCount = 0;
#else                  // ESP32-S2 and ESP32-S3 + default for other chips (to be adjusted) */
#define THRESHOLD 5000 /* Lower the value, more the sensitivity */
RTC_DATA_ATTR int bootCount = 0;
#endif

char ip_address[16] = "xxx.xxx.xxx.xxx";
int sensor_has_changed = 0, motor_toggle;
String HOSTNAME;
int alexa_search = 0;
char ChipID[16];

String new_ssid, new_pass;
String machine = MACHINENAME;
char raum[16] = RAUMNAME;
int keyIndex = 0; // your network key Index number
int redbluetemp, is_beeping, alarm_isoff;
int wifi_is_connected = 0, use_network = 1;
/*has_piezo;
  int has_433, has_relais1_2, has_ventil, has_relais1_1, has_pir, has_gassensor, has_new_ventil;
  int has_pirx3, has_light_sensor, has_rgb_led, has_i2c_client = 0;
  int has_oled = 0;
*/
int load_html = 0;
int servopos = 0;
int irfpos = 0;
signed long cur_ref; // ADC REF Value to determine if overloaded -> motor Control
int cur_diff;
int osec, o_hour = 255;
int multi_adc_is_up = 0;
int station_wifi_mode = 0; // Station 1 == AP
byte logmodus = LOGMODUS;
int solar_automode = FALSE;
const int stepsPerRevolution = 200;
long disp_switch = 0;
int luupi = 0;
int esntimer = 10;
#define ESN160_TIMER 10
// Dont Use this Motor Pins with TFT
/*
  #define PIN_VALVE_ZU 12
  #define PIN_VALVE_AUF 14
*/

// #define PIN_RELAIS1 CONFIG_RELAIS1_1_DEFAULT_PORT
// #define PIN_RELAIS2 CONFIG_RELAIS1_2_DEFAULT_PORT
// #define PIN_PIR     CONFIG_PIR_DEFAULT_PORT

// int relais1_onoff = 0, relais2_onoff = 0;
// int relais3_onoff = 0, relais4_onoff = 0;
long pir_tim, pir_delay;
// Witty Cloud Ports , for documentation ,
// const int RED = CONFIG_RGBLED_DEFAULT_PORT1;
// const int GREEN = CONFIG_RGBLED_DEFAULT_PORT2;
// const int BLUE = CONFIG_RGBLED_DEFAULT_PORT3;
const int BEEPER = CONFIG_BEEPER_DEFAULT_PORT;
int run_internal = 0, run_internal2 = 0;
#define REDBLUETEMP 37 // temp when switch from Blue to RED, REDBLUETEMP is minimum water temp , only on Witty Cloud Boiler needed
// #define WINDOW_SWITCH 5
volatile int ventil_stand;
int ventil_unit;
long grenzwert;
int max_pow;
int window_status, close_valve, open_valve;
int station_typ;
int extern_sensor;
int color;
int messwert[8];
int state_2b1 = 0, state_2b2 = 0, state_3b1 = 0, state_3b2 = 0, state_3b3 = 0;
// Sleeptimer
uint32_t timeto_black = 10000, timeto_stop = 60000, timeto_sleep = 300000;
byte ttb_is_set = 0, tts_is_set = 0, plz_wakeup = 0;

byte step_in1, step_in2, step_in3, step_in4;

int servo_max = CONFIG_SERVO_MAX, servo_min = CONFIG_SERVO_MIN;
unsigned long ulReqcount;
unsigned long ulReconncount;

// ESP8266WebServer server(80);
float sensor_value, middled_value;
int gas_loop;
long entprell = 0;
// float voltage_mul=0;
// volatile long long station_config = 0;
// volatile uint64_t station_config = 0, loaded_station_config=0;

long secure_millis = 0;      // Used for Rollo Relais timeout
long secure_timeout = 30000; // Timeout
int build_typ = BUILD_SYS;

int r_x = 0, b_x = 0, g_x = 0, rgb_flow = 0;
int pir1_detect = 0, pir2_detect = 0, pir3_detect = 0, pir_detect = 0;
int light_value = 1024;
#define LIGHT_ON_VALUE 25
int relais1_man_set = 0, relais2_man_set = 0;
int relais3_man_set = 0, relais4_man_set = 0;
int pir_on = 0;
unsigned long mqtt_sleep = 0, ds_1820_millis = millis();
int rbytes = 0, rbytes2 = 0, xx = 0, old_ventil, o_2b1 = 0xff, o_2b2 = 0xff, o_pir = 0xff;
int fenster_change = window_status;
int o_3b1 = 1, o_3b3 = 1, o_3b2 = 1;
signed long rvalue;
long cur_control = millis() + 1000;
unsigned char recv1, recv2;
char rstring[MAX_TOPIC_LEN + 1];
char subbi[MAX_TOPIC_LEN + 1] = "";
#if BUILD_SYS == SYS_P4_DEV 

#endif
int xc, wifi_retries = 0;
long looping = 0;
int httptest;
int oomin = 255;
long ads_timer;
long AP_ticker = 0;

#ifdef ARDUINO_ARCH_ESP32
/*
namespace Mitov
{
uint8_t CESP32PWMTimers[ 2 ] = {0};
uint8_t CESP32PWMPinMap[ 40 ] = {0};
}

int analogWrite( uint8_t APin, uint16_t AValue )
{
  //    if(logmodus) RexPrintfln( "analogWrite" );
  //    if(logmodus) RexPrintfln( AValue );
  if ( AValue == 0 || AValue == 255 )
  {
    if ( Mitov::CESP32PWMPinMap[ APin ] != 0 )
    {
      ledcWrite( Mitov::CESP32PWMPinMap[ APin ] - 1, AValue );
      //        if(logmodus) RexPrintfln( "ledcDetachPin" );
      digitalWrite( APin, (AValue == 255 ) ? HIGH : LOW );
      ledcDetachPin( APin );
      uint8_t AChannel = Mitov::CESP32PWMPinMap[ APin ] - 1;
      Mitov::CESP32PWMTimers[ AChannel >> 3 ] &= ~ ( 1 << ( AChannel & 7 ) );
      Mitov::CESP32PWMPinMap[ APin ] = 0;
    }

    digitalWrite( APin, (AValue == 255 ) ? HIGH : LOW );
    return 0;
  }

  if ( Mitov::CESP32PWMPinMap[ APin ] == 0 )
  {
    uint8_t AChannel = 0;
    for ( AChannel = 0; AChannel < 16; ++AChannel )
      if ( ! ( Mitov::CESP32PWMTimers[ AChannel >> 3 ] & ( 1 << ( AChannel & 7 ) ) ))
        break;

    if ( AChannel == 16 )
      return 0; // Can't allocate channel

    Mitov::CESP32PWMPinMap[ APin ] = AChannel + 1;
    Mitov::CESP32PWMTimers[ AChannel >> 3 ] != ( 1 << ( AChannel & 7 ) );
    ledcSetup( AChannel, 1000, 8 ); // 1KHz 8 bit
    ledcWrite( AChannel, AValue );
    ledcAttachPin( APin, AChannel );
    //      if(logmodus) RexPrintf( "ledcAttachPin: " ); if(logmodus) RexPrintf( APin ); if(logmodus) RexPrintf( " " ); if(logmodus) RexPrintfln( AChannel );
    return 0;
  }

  ledcWrite( Mitov::CESP32PWMPinMap[ APin ] - 1, AValue );
  //    if(logmodus) RexPrintf( "ledcWrite: " ); if(logmodus) RexPrintf( Mitov::CESP32PWMPinMap[ APin ] - 1 ); if(logmodus) RexPrintf( " " ); if(logmodus) RexPrintfln( AValue );
}
*/
#endif

#if (0)
#include <Arduino.h>
#include <LovyanGFX.h>
#include <lvgl.h>
#include "tft_device.h"

/*Change to your screen resolution*/
static const uint16_t screenWidth  = 480;
static const uint16_t screenHeight = 480;

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[2][ screenWidth * 10 ];

LGFX gfx;
lv_obj_t *led;
boolean led_status = true;

/* Display flushing */
void my_disp_flush( lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p )
{
    if (gfx.getStartCount() == 0)
    {   // Processing if not yet started
        gfx.startWrite();
    }
    gfx.pushImageDMA( area->x1
                    , area->y1
                    , area->x2 - area->x1 + 1
                    , area->y2 - area->y1 + 1
                    , ( lgfx::swap565_t* )&color_p->full);
    lv_disp_flush_ready( disp );
}

/*Read the touchpad*/
void my_touchpad_read( lv_indev_drv_t * indev_driver, lv_indev_data_t * data )
{
    uint16_t touchX, touchY;

    data->state = LV_INDEV_STATE_REL;

    if( gfx.getTouch( &touchX, &touchY ) )
    {
        data->state = LV_INDEV_STATE_PR;

        /*Set the coordinates*/
        data->point.x = touchX;
        data->point.y = touchY;
    }
}

static void btn_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *btn = lv_event_get_target(e);
    if (code == LV_EVENT_CLICKED)
    {
        static uint8_t cnt = 0;
        cnt++;

        lv_obj_t *label = lv_obj_get_child(btn, 0);
        lv_label_set_text_fmt(label, "COUNTER: %d", cnt);
        if (led_status)
        {
            lv_led_off(led);
            led_status = false;
        } else {
            lv_led_on(led);
            led_status = true;
        }
    }
}

void lv_example_btn(void)
{
    /*Init the style for the default state*/
    static lv_style_t style;
    lv_style_init(&style);

    lv_style_set_radius(&style, 3);

    lv_style_set_bg_opa(&style, LV_OPA_100);
    lv_style_set_bg_color(&style, lv_palette_main(LV_PALETTE_BLUE));
    lv_style_set_bg_grad_color(&style, lv_palette_darken(LV_PALETTE_BLUE, 2));
    lv_style_set_bg_grad_dir(&style, LV_GRAD_DIR_VER);

    lv_style_set_border_opa(&style, LV_OPA_40);
    lv_style_set_border_width(&style, 2);
    lv_style_set_border_color(&style, lv_palette_main(LV_PALETTE_GREY));

    lv_style_set_shadow_width(&style, 8);
    lv_style_set_shadow_color(&style, lv_palette_main(LV_PALETTE_GREY));
    lv_style_set_shadow_ofs_y(&style, 8);

    lv_style_set_outline_opa(&style, LV_OPA_COVER);
    lv_style_set_outline_color(&style, lv_palette_main(LV_PALETTE_BLUE));

    lv_style_set_text_color(&style, lv_color_white());
    lv_style_set_pad_all(&style, 10);

    /*Init the pressed style*/
    static lv_style_t style_pr;
    lv_style_init(&style_pr);

    /*Add a large outline when pressed*/
    lv_style_set_outline_width(&style_pr, 30);
    lv_style_set_outline_opa(&style_pr, LV_OPA_TRANSP);

    lv_style_set_translate_y(&style_pr, 5);
    lv_style_set_shadow_ofs_y(&style_pr, 3);
    lv_style_set_bg_color(&style_pr, lv_palette_darken(LV_PALETTE_BLUE, 2));
    lv_style_set_bg_grad_color(&style_pr, lv_palette_darken(LV_PALETTE_BLUE, 4));

    /*Add a transition to the outline*/
    static lv_style_transition_dsc_t trans;
    static lv_style_prop_t props[] = {LV_STYLE_OUTLINE_WIDTH, LV_STYLE_OUTLINE_OPA};
    lv_style_transition_dsc_init(&trans, props, lv_anim_path_linear, 300, 0, NULL);

    lv_style_set_transition(&style_pr, &trans);

    lv_obj_t *btn1 = lv_btn_create(lv_scr_act());
    lv_obj_remove_style_all(btn1); /*Remove the style coming from the theme*/
    lv_obj_add_style(btn1, &style, 0);
    lv_obj_add_style(btn1, &style_pr, LV_STATE_PRESSED);
    lv_obj_set_size(btn1, 380, 120);
    lv_obj_set_pos(btn1, 50, 120);

    lv_obj_add_event_cb(btn1, btn_event_cb, LV_EVENT_ALL, NULL);

    lv_obj_t *label = lv_label_create(btn1);
    lv_label_set_text(label, "COUNTER");
    lv_obj_set_style_text_font(label, &lv_font_montserrat_44, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_center(label);
}

void setup()
{
    gfx.begin();

    lv_init();
    lv_disp_draw_buf_init( &draw_buf, buf[0], buf[1], screenWidth * 10 );

    /*Initialize the display*/
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init( &disp_drv );
    /*Change the following line to your display resolution*/
    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register( &disp_drv );

    /*Initialize the input device driver*/
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init( &indev_drv );
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register( &indev_drv );

    lv_obj_t *label2 = lv_label_create(lv_scr_act());
    lv_label_set_long_mode(label2, LV_LABEL_LONG_SCROLL_CIRCULAR); /*Circular scroll*/
    lv_obj_set_width(label2, 350);
    lv_label_set_text(label2, "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Nullam eu molestie nibh. Nunc dignissim sem elementum imperdiet scelerisque. Fusce molestie eros sed orci maximus, vel iaculis quam facilisis. Donec dapibus enim elit, in luctus mauris cursus venenatis. Curabitur viverra ante id lectus suscipit, vitae molestie ");
    lv_obj_set_style_text_color(label2, lv_color_hex(0xF00022), LV_PART_MAIN | LV_STATE_DEFAULT );
    lv_obj_align(label2, LV_ALIGN_CENTER, 0, 40);

    led = lv_led_create(lv_scr_act());
    lv_obj_set_width(led, 50);
    lv_obj_set_height(led, 50);
    lv_obj_align(led, LV_ALIGN_CENTER, 0, 100);
    lv_led_set_color(led, lv_color_hex(0x00FF00));
    lv_led_on(led);

    lv_example_btn();

}

void loop()
{
  lv_tick_inc(5);  
  lv_timer_handler(); /* let the GUI do its work */
  delay(5);
}
#endif

#if (1)

byte sleepmode = 0;

void check_sleep_state()
{

  uint32_t curtime = millis();

  if (sleepmode == 3) // wakeup
  {
    RexPrintf((char *) "\n\n\n             WAKEUP from sleepmode");

    //   analogWrite(TFT_BL,0);
    //   if(sleepmode == 2) {esp_wifi_start(); delay(500);}
    deepsleep_timer = millis();
    sleepmode = 0;
#if BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C
    // psram_reload_bg();
#endif
#if BUILD_SYS == SYS_ESP32_TFT3248R || STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32_TFT4848C || BUILD_SYS == SYS_ESP32S3_GMT020 || BUILD_SYS == SYS_ESP32_TDISPLAY
    DesktopReLoad();
    sensor_has_changed = 1;
#endif
    return;
  }
  if ((deepsleep_timer + timeto_black) < curtime)
  {
    if (sleepmode)
    {
      if (sleepmode == 1 && ((deepsleep_timer + timeto_stop) < curtime))
      {
        RexPrintf((char *) "\n\n\n             GOING to Soft Sleep Mode 2");
        // Wifi.Disconnect();
        //        esp_wifi_stop();
        //        esp_deep_sleep_start();*/
        sleepmode = 2;
      }
      else if (sleepmode == 2 && ((deepsleep_timer + timeto_sleep) < curtime)) // go to deepsleep, reset to wakeup
      {

        /*        RexPrintf((char *) "\n\n\n             GOING to Deep Sleep");
                esp_sleep_enable_ext0_wakeup(GPIO_NUM_27,1); //1 = High, 0 = Low
                delay(100);
                esp_wifi_stop();
                delay(500);
                esp_deep_sleep_start();*/
      }
    }
    else
    {
      if (!sleepmode)
      {

        RexPrintf((char *) "\n\n\n             GOING to Screen Sleep");
#if BUILD_SYS == SYS_ESP32_TFT3248R || STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C
        //  tft_helligkeit(10);
#endif
        sleepmode = 1;
      }
    }
  }
}

unsigned long beep_len, beep_interval_len, beep_cur_pos;

int toggle_beeper(int resi = 2)
{
  static byte bibo;
  if (resi == 0)
  {
    bibo = 0;
    digitalWrite(beeper_port, 0);
    return 0;
  }
  else if (resi == 1)
  {
    bibo = 1;
    digitalWrite(beeper_port, 1);
    return 1;
  }
  else if (resi == 3)
  {
    return bibo;
  }
  if (bibo == 0)
  {
    digitalWrite(beeper_port, 1);
    RexPrintf((char *) "\rBeeper AN");
    bibo = 1;
  }
  else
  {
    digitalWrite(beeper_port, 0);
    RexPrintf((char *) "\rBeeper AUS");
    bibo = 0;
  }
  return bibo;
}

void beeper_set(unsigned long len, int interval)
{
  static byte is_set;
  if (len == 0)
  {
    beep_len = 0;
    return;
  }
  beep_interval_len = interval;
  beep_len = millis() + len;
  beep_cur_pos = millis() + beep_interval_len;
  toggle_beeper(2);
}

void beeper_loop()
{
  static byte is_set;

  if (beep_len > millis())
  {
    if (beep_cur_pos < millis())
    {
      toggle_beeper(2);
      beep_cur_pos = millis() + beep_interval_len;
    }
  }
  else
    toggle_beeper(0);
}

// Set Pins/Devices according to station_config values
// Parts are also done in setup
void setup_ports()
{
  if (BUILD_SYS == SYS_WEBRADIO)
    return;
  if (station_typ == BASE)
  {
    if (logmodus)
      RexPrintfln((char *) "Is Base");
#if not defined SMALL_NO_TFT
    //    bitSet64(station_config, CONFIG_HAS_SCREEN);

    ventil_stand = 0; // BASE , NOT Calibration
#endif
  }
  else if (station_typ == WITTYCLOUD)
  {
    if (logmodus)
      RexPrintfln((char *) "Is Witty Cloud unmodified with 1 Wire");
    ventil_stand = 0; // BASE , NOT Calibration
    bitSet64(station_config, CONFIG_HAS_RGBLED);
    pinMode(beeper_port, OUTPUT);
    pinMode(WITTY_BUTTON, INPUT);
    //  noTone(beeper_port);
    analogWrite(beeper_port, 0);
  }

  //  ############################  Set Ports ############################
  if (bitRead64(station_config, CONFIG_HAS_1WIRE))
  {
    if (logmodus)
      RexPrintf((char *) "\rHas 1Wire using Port %d\n", onewire_port);
    onewire_init();
    ds1820_discover();
  }
#if eTFT_DEVICE == eSSD1306 // && BUILD_SYS != SYS_P4_DEV
                            //  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {
    if (logmodus)
      RexPrintfln((char *) "Has Oled");
    // tft_setup();
    oled_setup();

    OLED_booting_mess("Booting");
    RexPrintf((char *) "\r\n NACH OLE");
  }
#endif
#if eTFT_DEVICE == eSSD1306_V2 // && BUILD_SYS != SYS_P4_DEV
                               //  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {
    if (logmodus)
      RexPrintfln((char *) "Has Oled V2");
    oled_V2_setup();
    // oled_setup();

    tft.print("Booting");
  }
#endif
  if (bitRead64(station_config, CONFIG_HAS_MOTORSHIELD))
  {

    pinMode(CONFIG_MOTOR_A, OUTPUT);
    pinMode(CONFIG_MOTOR_B, OUTPUT);
    pinMode(CONFIG_MOTOR_A_DIR, OUTPUT);
    pinMode(CONFIG_MOTOR_B_DIR, OUTPUT);
    digitalWrite(CONFIG_MOTOR_A, LOW);
    digitalWrite(CONFIG_MOTOR_B, LOW);
  }

#if eTFT_DEVICE == eTFT144
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {
    //   st7735_setup();
    //   tft_setup();
    pinMode(CONFIG_TFT_144_BUTTON_1, INPUT);
    pinMode(CONFIG_TFT_144_BUTTON_2, INPUT);
    pinMode(CONFIG_TFT_144_BUTTON_3, INPUT);
    //    drawBmpfromLittleFS("/bg.bmp", 0, 0);
  }
#endif

#if eTFT_DEVICE == eTDISPLAY
  if (bitRead64(station_config, CONFIG_HAS_TTGO_TDISPLAY))
  {
    //    TDisplay_setup();
    //    RexPrintf((char *) "\rTTGO TDISPLAY  Init");
  }
#endif

  if (bitRead64(station_config, CONFIG_HAS_IKS01A1))
  {
    //    iks01a1_setup();
    if (logmodus)
      RexPrintf((char *) "\rIKS01A1  Init");
  }

  if (bitRead64(station_config, CONFIG_HAS_PIR) || bitRead64(station_config, CONFIG_HAS_PIRx3))
  {
    pir_tim = 0;
    pir_delay = 30000;
  }
  /*
    if (has_new_ventil)
    {
      pinMode(PIN_IRLED, OUTPUT);
      analogWrite(PIN_IRLED, 1024);
      // Achtung
      bitSet64(station_config, CONFIG_HAS_VENTIL);
    }
  */
  if (bitRead64(station_config, CONFIG_HAS_IRF520))
  {
    if (logmodus)
      RexPrintf((char *) "\n\nHAS IRF\n");
    pinMode(CONFIG_IRF520_PIN, OUTPUT);
    analogWrite(CONFIG_IRF520_PIN, IRF_OFF_V);
  }

  // if (!station_typ == STD_MODULE) switch_setup();  // Default , can be overwiten later in code
#if eTFT_DEVICE == ili9341
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {
    if (logmodus)
      RexPrintf((char *) "\n\nHAS TFT ILI9431\n");
    //     tft_init();  // do it end of setup
  }
#endif
#if eTFT_DEVICE == eTFT350
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {
    if (logmodus)
      RexPrintf((char *) "\n\nHAS TFT 320x480 TFT ST7796\n");
    //     tft_init();  // do it end of setup
  }
#endif

  if (bitRead64(station_config, CONFIG_HAS_I2C_CLIENT))
  {
    /*   pinMode(CONFIG_ADC1_ON_PIN, OUTPUT);
       pinMode(CONFIG_ADC2_ON_PIN, OUTPUT);
       pinMode(CONFIG_ADC3_ON_PIN, OUTPUT);
    */
    feuchte.cur_sens = 0;
    if (logmodus)
      RexPrintfln((char *) "Has I2C Client");
  }
  if (bitRead64(station_config, CONFIG_HAS_RGBLED))
  {
    /* pinMode(rgbled_port1, OUTPUT);
     pinMode(rgbled_port2, OUTPUT);
     pinMode(rgbled_port3, OUTPUT);*/
    if (logmodus)
      RexPrintfln((char *) "Has RGBLED");
  }
  if (bitRead64(station_config, CONFIG_HAS_STEPPER))
  {
    if (logmodus)
      RexPrintf((char *) "\nHAS STEPPER\n");
    pinMode(CONFIG_STEPPER_IN1, OUTPUT);
    pinMode(CONFIG_STEPPER_IN2, OUTPUT);
    pinMode(CONFIG_STEPPER_IN3, OUTPUT);
    pinMode(CONFIG_STEPPER_IN4, OUTPUT);
    //  step_in1=CONFIG_STEPPER_IN1; step_in2=CONFIG_STEPPER_IN2; step_in3=CONFIG_STEPPER_IN3; step_in4=CONFIG_STEPPER_IN4; //Future use
    //  Stepper myStepper(stepsPerRevolution, CONFIG_STEPPER_IN1, CONFIG_STEPPER_IN2, CONFIG_STEPPER_IN3, CONFIG_STEPPER_IN4);
    if (logmodus)
      RexPrintfln((char *) "Has Stepper");
  }
  if (bitRead64(station_config, CONFIG_HAS_VENTIL))
  {
    pinMode(close_valve, OUTPUT);
    pinMode(open_valve, OUTPUT);
    analogWrite(close_valve, 0);
    analogWrite(open_valve, 0);
    if (logmodus)
      RexPrintfln((char *) "Has Ventil");
  }
  else
    ventil_stand = 0; // Ventil not exist

  if (bitRead64(station_config, CONFIG_HAS_SWITCH))
  {
    pinMode(switch_port, INPUT);
    window_status = check_window();
    if (logmodus)
      RexPrintfln((char *) "Has Switch");
  }
  /*
  if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON1))
  {
    pinMode(BUTTON1_PIN, INPUT);
   if(logmodus) RexPrintfln((char *) "Has Button 1");

  }
  if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON2))
  {
    pinMode(BUTTON2_PIN, INPUT);
   if(logmodus) RexPrintfln((char *) "Has Button 2");

  }
  if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON3))
  {
    pinMode(BUTTON3_PIN, INPUT);
   if(logmodus) RexPrintfln((char *) "Has Button 3");

  }
  if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON4))
  {
    pinMode(BUTTON4_PIN, INPUT);
   if(logmodus) RexPrintfln((char *) "Has Button 4");

  }
 if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON5))
  {
    pinMode(BUTTON5_PIN, INPUT);
   if(logmodus) RexPrintfln((char *) "Has Button 5");

  }
 if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON6))
  {
    pinMode(BUTTON6_PIN, INPUT);
   if(logmodus) RexPrintfln((char *) "Has Button 6");

  }
   */
#if ACTIVE_ADCS > 1
  if (bitRead64(station_config, CONFIG_HAS_ADS1015) || bitRead64(station_config, CONFIG_HAS_CLIENT_ADC))
  {
    RexPrintf((char *) "Has ADS1015\n");
    active_adcs = ACTIVE_ADCS;
  }
#endif
  if (bitRead64(station_config, CONFIG_HAS_5BUTTONS))
  {
    /*  pinMode(CONFIG_5BUTTON1, INPUT_PULLUP);
      pinMode(CONFIG_5BUTTON2, INPUT_PULLUP);
      pinMode(CONFIG_5BUTTON3, INPUT_PULLUP);
      pinMode(CONFIG_5BUTTON4, INPUT_PULLUP);
      pinMode(CONFIG_5BUTTON5, INPUT_PULLUP);
  */
    pinMode(CONFIG_4RELAIS_USB, OUTPUT);

    digitalWrite(CONFIG_4RELAIS_USB, 1);
    pinMode(CONFIG_4RELAIS_LED1, OUTPUT);
    digitalWrite(CONFIG_4RELAIS_LED1, 1);
    pinMode(CONFIG_4RELAIS_LED2, OUTPUT);
    digitalWrite(CONFIG_4RELAIS_LED2, 1);
    if (logmodus)
      RexPrintfln((char *) "-Has 5Buttons-");
    //   INACTIVE_STATE=LOW;     // Change Relais to active HIGH
    //   ACTIVE_STATE=HIGH;
  }

  if (bitRead64(station_config, CONFIG_HAS_2BUTTON))
  {
    pinMode(buttonx2_1_port, INPUT);
    pinMode(buttonx2_2_port, INPUT);
    if (logmodus)
      RexPrintfln((char *) "- Has 2Buttons -");
  }

  if (bitRead64(station_config, CONFIG_HAS_3BUTTON))
  {
    pinMode(CONFIG_3BUTTON_B1, INPUT);
    pinMode(CONFIG_3BUTTON_B2, INPUT);
    pinMode(CONFIG_3BUTTON_B3, INPUT);
    if (logmodus)
      RexPrintfln((char *) "- Has 3Buttons -");
  }

  if (bitRead64(station_config, CONFIG_HAS_RELAIS1_1)) // active low
  {
    relais1_onoff = 0;
#if BUILD_SYS != SYS_LCTECHx2
    pinMode(relais1_port, OUTPUT);
    digitalWrite(relais1_port, INACTIVE_STATE);
#endif
    if (logmodus)
      RexPrintfln((char *) "Has Relais 1");
  }

  if (bitRead64(station_config, CONFIG_HAS_RELAIS1_2)) // active low
  {
    relais2_onoff = 0;
#if BUILD_SYS != SYS_LCTECHx2
    pinMode(relais2_port, OUTPUT);
    digitalWrite(relais2_port, INACTIVE_STATE);
#endif
    if (logmodus)
      RexPrintfln((char *) "Has Relais 2");
  }
  if (bitRead64(station_config, CONFIG_HAS_RELAIS2_1)) // active low
  {
    relais3_onoff = 0;
#if BUILD_SYS != SYS_LCTECHx2
    pinMode(relais3_port, OUTPUT);
    digitalWrite(relais3_port, INACTIVE_STATE);
#endif
    if (logmodus)
      RexPrintfln((char *) "Has Relais 3");
  }
  if (bitRead64(station_config, CONFIG_HAS_RELAIS2_2)) // active low
  {
    relais4_onoff = 0;
#if BUILD_SYS != SYS_LCTECHx2
    pinMode(relais4_port, OUTPUT);
    digitalWrite(relais4_port, INACTIVE_STATE);
#endif
    if (logmodus)
      RexPrintfln((char *) "Has Relais 4");
  }

  if (bitRead64(station_config, CONFIG_HAS_PIR)) //
  {
    pinMode(pir_port, INPUT);
    if (logmodus)
      RexPrintf((char *) "Has PIR on Port %d\n", pir_port);
  }
  if (bitRead64(station_config, CONFIG_HAS_BEEPER)) //
  {
    pinMode(beeper_port, OUTPUT);
    digitalWrite(beeper_port, 1);
    delay(300);
    digitalWrite(beeper_port, 0);
    if (logmodus)
      RexPrintf((char *) "\nHas BEEPER on Port %d \n", BEEPER);
  }
  if (bitRead64(station_config, CONFIG_HAS_PIRx3)) //
  {
    pinMode(pir1_port, INPUT);
    pinMode(pir2_port, INPUT);
    pinMode(pir3_port, INPUT);
    if (logmodus)
      RexPrintfln((char *) "\nHas 3xPIR");
  }

  if (bitRead64(station_config, CONFIG_HAS_THERMY)) //
  {
    pinMode(CONFIG_THERMY_ROTARY_1, OUTPUT);
    pinMode(CONFIG_THERMY_ROTARY_2, OUTPUT);
    if (logmodus)
      RexPrintfln((char *) "Has Thermy");
  }

  if (bitRead64(station_config, CONFIG_HAS_I2C_RELAISx8)) //
  {

    if (logmodus)
      RexPrintfln((char *) "Has I2C Relaisx8");
    if (BUILD_SYS == SYS_8266_SENSOR)
      I2C_check_status();
    else
      I2C_check_relais();
  }

  if (bitRead64(station_config, CONFIG_HAS_I2C_CLIENT)) //
  {

    if (logmodus)
      RexPrintfln((char *) "Has I2C Client");
    I2C_check_status();
  }

  if (bitRead64(station_config, CONFIG_HAS_SINGLE_ADC)) //
  {
    pinMode(CONFIG_SINGLE_ADC_PORT, INPUT);
#ifdef ARDUINO_ARCH_ESP8266
#elif ARDUINO_ARCH_ESP32

    //adcAttachPin(CONFIG_SINGLE_ADC_PORT);
    //   adcStart(CONFIG_SINGLE_ADC_PORT);
    analogReadResolution(11);      // Default of 12 is not very linear. Recommended to use 10 or 11 depending on needed resolution.
    analogSetAttenuation(ADC_6db); // Default is 11db which is very noisy. Recommended to use 2.5 or 6.
#else
#endif
  }
  if (bitRead64(station_config, CONFIG_HAS_CLIENT_ADC))
  {
    I2C_check_adc();
  }
  if (bitRead64(station_config, CONFIG_REXOMATEN))
  {
    // mqtt_speed=250;
  }
  if (bitRead64(station_config, CONFIG_HAS_VOLTMETER)) //
  {
    pinMode(CONFIG_VMETER_PORT, INPUT);
#ifdef ARDUINO_ARCH_ESP8266
#elif ARDUINO_ARCH_ESP32
    // adcAttachPin(CONFIG_VMETER_PORT);
    // adcStart(CONFIG_VMETER_PORT);
    analogReadResolution(11);      // Default of 12 is not very linear. Recommended to use 10 or 11 depending on needed resolution.
    analogSetAttenuation(ADC_6db); // Default is 11db which is very noisy. Recommended to   is_running_at24=0;  // force set
#endif
    if (logmodus)
      RexPrintfln((char *) "Has Voltmeter");
  }

  if (bitRead64(station_config, CONFIG_HAS_VOLTMETER12)) //
  {
#ifdef ARDUINO_ARCH_ESP8266
#elif ARDUINO_ARCH_ESP32
    // adcAttachPin(CONFIG_VMETER_PORT);
    // adcStart(CONFIG_VMETER_PORT);
    analogReadResolution(11);      // Default of 12 is not very linear. Recommended to use 10 or 11 depending on needed resolution.
    analogSetAttenuation(ADC_6db); // Default is 11db which is very noisy. Recommended to use 2.5 or 6.
    // adcAttachPin(CONFIG_VMETER2_PORT);  // REMarked BLE test
    //   adcStart(CONFIG_VMETER2_PORT);
    analogReadResolution(11);      // Default of 12 is not very linear. Recommended to use 10 or 11 depending on needed resolution.
    analogSetAttenuation(ADC_6db); // Default is 11db which is very noisy. Recommended to use 2.5 or 6.
#endif
    pinMode(CONFIG_VMETER_PORT, INPUT);

    pinMode(CONFIG_VMETER2_PORT, INPUT);
    pinMode(CONFIG_BATLED1_PORT, OUTPUT);
    digitalWrite(CONFIG_BATLED1_PORT, 1);
    pinMode(CONFIG_BATLED2_PORT, OUTPUT);
    digitalWrite(CONFIG_BATLED2_PORT, 1); // signal initial Mode
    is_running_at24 = 1;                  // force set

    if (logmodus)
      RexPrintfln((char *) "Has Voltmeter");
  }
  if (bitRead64(station_config, CONFIG_HAS_MOTOR)) //
  {
    check_motor_toogle();
    if (logmodus)
      RexPrintfln((char *) "Has Motor");
  }
  if (bitRead64(station_config, CONFIG_HAS_ROLLO)) //
  {
    if (logmodus)
      RexPrintfln((char *) "Has Rollo");
  }
  if (bitRead64(station_config, CONFIG_HAS_THERMY))
  { // Set Thermo to stored temp
    set_temp(cur_temp_set);
  }

  if (bitRead64(station_config, CONFIG_HAS_1WIRE))
    read_ds1820();

#ifdef ARDUINO_ARCH_ESP8266 // No Servo at the monet at ESP32
#if (USE_SERVO)
  if (bitRead64(station_config, CONFIG_HAS_SERVO))
  {
    if (logmodus)
      RexPrintf((char *) "Servo Init\n");
    servo_setup();
    open_window(servo_max);
  }
#endif  
#endif
  /*
    if (ESP.getFlashChipRealSize() == 4194304) // 4 MBite Flash can OverTheAir Update, name this chip REXMCU
    {
    machine = "REXMCU-" + String(ESP.getChipId(), HEX);
    }
    else
    {
    machine = "ESP8266-" + String(ESP.getChipId(), HEX);
    }
  */
}

// Set station_config values according choosed build typ
void setup_config()
{
  // ON , on default
  //  bitSet64(station_config, CONFIG_REXOMATEN);

  switch (build_typ)
  {

  case SYS_KELLER_HEIZUNG:
    //     station_config |= (1 << CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_PIR);
    pir_tim = 0;
    pir_delay = 30000;
    bitSet64(station_config, CONFIG_HAS_GASSENSOR);
    bitSet64(station_config, CONFIG_HAS_BEEPER);
    break;

  case SYS_PIRx3_WOHN:
    if (logmodus)
      RexPrintfln((char *) "\nPIRx3\n");
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_PIRx3);
    bitSet64(station_config, CONFIG_HAS_LIGHTSENSOR);
    bitSet64(station_config, CONFIG_HAS_RGBLED);
    bitClear64(station_config, CONFIG_HAS_HWCONFIG);

    pir_tim = 0;
    pir_delay = 30000;

    break;

  case SYS_WITTYLIGHT:
    if (logmodus)
      RexPrintfln((char *) "\nWIttylight\n");
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    // bitSet64(station_config, CONFIG_HAS_PIRx3);
    bitSet64(station_config, CONFIG_HAS_LIGHTSENSOR);
    bitSet64(station_config, CONFIG_HAS_RGBLED);
    bitClear64(station_config, CONFIG_HAS_HWCONFIG);

    pir_tim = 0;
    pir_delay = 30000;

    break;

  case SYS_GEWAECHSHAUS:
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); // Heizung
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2); // reseve
    bitSet64(station_config, CONFIG_HAS_STEPPER);   // NEW
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    break;

  case SYS_BLEPAD: // Bluetooth Gamepad eigenbau
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    //   bitSet64(ext_station_config,CONFIG_HAS_GAMEPAD);
    break;

  case SYS_ROLLOWOHN:
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); // Heizung
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2); // reseve
    bitSet64(station_config, CONFIG_HAS_ROLLO);
    //      bitSet64(station_config,CONFIG_HAS_HWCONFIG);
    bitClear64(station_config, CONFIG_HAS_HWCONFIG);
    break;
    /*
        case SYS_VENTILTEST:
          pinMode(PIN_IRLED, OUTPUT);
          analogWrite(PIN_IRLED, 1024);
          has_new_ventil = 1;
          break;
    */
    /*  case SYS_ROLLO_KOMBI:   // Standard Rollo CONFIG
         bitSet64(station_config, CONFIG_HAS_RELAIS1_1);  // Heizung/Rollo
           bitSet64(station_config, CONFIG_HAS_RELAIS1_2); // ROLLO
   //       bitSet64(station_config,CONFIG_HAS_THERMY);
            bitSet64(station_config,CONFIG_HAS_ROLLO);
            bitSet64(station_config,CONFIG_HAS_SWITCH);   // Fenster offen detector
            bitSet64(station_config,CONFIG_HAS_2BUTTON);    // Manuelle Bedienung
    //      bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT
            bitSet64(station_config,CONFIG_HAS_HWCONFIG);
        break;
  */
  case SYS_ROLLO_KOMBI:                             //
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); // Heizung/Rollo
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2); // ROLLO
                                                    //       bitSet64(station_config,CONFIG_HAS_THERMY);
    bitSet64(station_config, CONFIG_HAS_ROLLO);
    bitSet64(station_config, CONFIG_HAS_SWITCH);  // Fenster offen detector
    bitSet64(station_config, CONFIG_HAS_2BUTTON); // Manuelle Bedienung
                                                  //      bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    break;

  case SYS_STELLMOTOR_ROLLOKOMBI:
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); // Rollo
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2); // Rollo
    bitSet64(station_config, CONFIG_HAS_RELAIS2_1); // Stellmotor

    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    bitSet64(station_config, CONFIG_HAS_STELLMOTOR);
    bitSet64(station_config, CONFIG_HAS_ROLLO);
    bitSet64(station_config, CONFIG_HAS_SWITCH);  // Fentser offen detector
    bitSet64(station_config, CONFIG_HAS_2BUTTON); // Manuelle Bedienung

    break;

  case SYS_STELLMOTOR_OLED:
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); // Heizung Stellmotor
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    bitSet64(station_config, CONFIG_HAS_STELLMOTOR);
    break;

    /*case SYS_PAPA_AQUA:
        bitSet64(station_config, CONFIG_HAS_SCREEN);
        bitSet64(station_config,CONFIG_HAS_RELAIS1_1);  // Heizung Ein/aus
        bitSet64(station_config,CONFIG_HAS_HWCONFIG);
        bitSet64(station_config,CONFIG_HAS_STELLMOTOR);  // Synonym für Temperaturgesteuiertes Relais mit Min/max werten

        mqtt_is_off=1;
       break;
     */
  case SYS_STELLMOTOR:
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); // Heizung Stellmotor
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    bitSet64(station_config, CONFIG_HAS_STELLMOTOR);
    break;

  case SYS_1RELAIS_HW622:
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); // Heizung Stellmotor
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    bitSet64(station_config, CONFIG_HAS_STELLMOTOR);
    bitSet64(station_config, CONFIG_HAS_SWITCH);
    break;

  case SYS_AOFO4ACUSB:
    relais1_port = CONFIG_4RELAIS1;
    relais2_port = CONFIG_4RELAIS2;
    relais3_port = CONFIG_4RELAIS3;
    relais4_port = CONFIG_4RELAIS4;

    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); // Relais1
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2); //  Relais2
    bitSet64(station_config, CONFIG_HAS_RELAIS2_1); // Relais3
    bitSet64(station_config, CONFIG_HAS_RELAIS2_2); //  Relais4
    bitSet64(station_config, CONFIG_HAS_5BUTTONS);  //
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    break;
  case SYS_LCTECHx2:
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); //
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2); //
    bitSet64(station_config, CONFIG_HAS_RELAIS2_1); //
    bitSet64(station_config, CONFIG_HAS_RELAIS2_2); //
    bitSet64(station_config, CONFIG_HAS_ROLLO);
    bitClear64(station_config, CONFIG_HAS_1WIRE); // on ON DEFAULT
    break;

  case SYS_2xROLLO:
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1); //
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2); //
    bitSet64(station_config, CONFIG_HAS_RELAIS2_1); //
    bitSet64(station_config, CONFIG_HAS_RELAIS2_2); //
    bitSet64(station_config, CONFIG_HAS_ROLLO);
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);

    //         bitSet64(station_config,CONFIG_HAS_2BUTTON);    // Manuelle Bedienung
    //      bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT

    break;

  // Themostate
  case SYS_THERMY:
    bitSet64(station_config, CONFIG_HAS_THERMY);
    break;

  case SYS_HEIZUNG:
  case SYS_WOHNZIMMER2:
  case SYS_KELLERRAUM:
    bitSet64(station_config, CONFIG_HAS_VENTIL);
    break;

  case SYS_TTGO_TS_TFT_144:
    bitClear64(station_config, CONFIG_HAS_1WIRE);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitSet64(station_config, CONFIG_HAS_ENS160);

    break;

  case SYS_ESP32_CLOCK:
    bitClear64(station_config, CONFIG_HAS_1WIRE);
    bitSet64(station_config, CONFIG_HAS_SCREEN_180);
    bitSet64(station_config, CONFIG_HAS_433_RX);
    break;

  case SYS_ESP32_EYES:
    bitClear64(station_config, CONFIG_HAS_1WIRE);
    // bitSet64(station_config, CONFIG_HAS_SCREEN);
    // bitSet64(station_config, CONFIG_HAS_433_RX);
    break;

  case SYS_8266_CLOCK:
    // bitClear64(station_config, CONFIG_HAS_1WIRE);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitSet64(station_config, CONFIG_HAS_433_TX);
    break;

  case SYS_FEUCHTE_LICHT:

    //    bitSet64(station_config, CONFIG_HAS_CLIENT_ADC);
    //     bitSet64(station_config, CONFIG_HAS_I2C_CLIENT); // disabled on new builds
    // bitSet64(station_config, CONFIG_HAS_VOLTMETER12);

    bitSet64(station_config, CONFIG_HAS_SCREEN);
    // void I2C_write_client(char *cstring)
    //        I2C_write_client("30"); // Atmega328 ADC 3 aus
    //       delay(20);

    //bitSet64(station_config, CONFIG_HAS_IRF520);
    //bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    //bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    feuchte.next_run = millis();
    break;

  case SYS_STM_SLAVE:

    bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    break;

  case SYS_WEBRADIO:
    bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitClear64(station_config, CONFIG_HAS_1WIRE); // Alexa OFF
    break;

  case SYS_ESP32_OLED:

    bitSet64(station_config, CONFIG_HAS_SCREEN);
    //     bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    //     bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    //     bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    break;

  case SYS_TOUCHCONTROL:
    //       bitSet64(station_config, CONFIG_HAS_TOUCH);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitClear64(station_config, CONFIG_HAS_1WIRE); // 1Wire off
    bitSet64(station_config, CONFIG_HAS_CONTROL); // Control ON

    break;

  case SYS_SOLARPUMPE:
    bitSet64(station_config, CONFIG_HAS_TOUCH);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    //      bitSet64(station_config, CONFIG_HAS_PCF8574);
    bitSet64(station_config, CONFIG_HAS_ADS1015);

    //     bitClear64(station_config, CONFIG_HAS_1WIRE);
    //       bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    bitClear64(station_config, CONFIG_HAS_HWCONFIG);
    touch_inverted = 1;
    break;

  case SYS_SOLAR:
    //     bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    bitSet64(station_config, CONFIG_HAS_TOUCH);

    //     bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    //      bitSet64(station_config, CONFIG_HAS_PCF8574);

    // Achtung V1.5 work around, fixed
    bitSet64(station_config, CONFIG_HAS_CLIENT_ADC);
    //     bitClear64(station_config, CONFIG_HAS_1WIRE); // Alexa OFF
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitSet64(station_config, CONFIG_HAS_I2C_RELAISx8);
    //     bitSet64(station_config,CONFIG_HAS_EPEVER_RS485);
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    // bitClear64(station_config,CONFIG_HAS_HWCONFIG);
    //      touch_inverted=1;   // set now in config gui
    break;

  case SYS_SOLAR2:
    //     bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    bitSet64(station_config, CONFIG_HAS_TOUCH);

    // bitSet64(ext_station_config, CONFIG_HAS_PCF8575);
    // bitSet64(ext_station_config, CONFIG_HAS_MCP23X17);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitSet64(station_config, CONFIG_HAS_PCF8574);
    bitSet64(station_config, CONFIG_HAS_ADS1015);
    bitClear64(station_config, CONFIG_HAS_1WIRE); // Alexa OFF
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
                                                  // bitSet64(station_config,CONFIG_HAS_I2C_RELAISx8);
    // bitSet64(station_config,CONFIG_HAS_EPEVER_RS485);
    break;

  case SYS_KC868_A16:
    //     bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    //       bitSet64(station_config, CONFIG_HAS_TOUCH);

    // bitSet64(ext_station_config, CONFIG_HAS_PCF8575);
    // bitSet64(ext_station_config, CONFIG_HAS_MCP23X17);
    bitSet64(station_config, CONFIG_HAS_SCREEN); // Oled
    bitSet64(station_config, CONFIG_HAS_PCF8574);
    bitSet64(station_config, CONFIG_HAS_ADS1015);
    bitClear64(station_config, CONFIG_HAS_1WIRE); // Alexa OFF
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitSet64(station_config, CONFIG_HAS_RELAISx8);
    bitSet64(ext_station_config, CONFIG_HAS_LAN);
    break;

  case SYS_P4_DEV:
    //     bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    //  bitSet64(station_config, CONFIG_HAS_TOUCH);

    bitSet64(ext_station_config, CONFIG_HAS_EXTERN_MQTT);
    bitClear64(station_config, CONFIG_HAS_1WIRE); // Alexa OFF
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    // bitSet64(ext_station_config,CONFIG_HAS_LAN);
    break;

  case SYS_KC868_A6:
    //     bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    //       bitSet64(station_config, CONFIG_HAS_TOUCH);

    // bitSet64(ext_station_config, CONFIG_HAS_PCF8575);
    // bitSet64(ext_station_config, CONFIG_HAS_NRF24L01);
    bitSet64(station_config, CONFIG_HAS_SCREEN); // Oled
    bitSet64(station_config, CONFIG_HAS_PCF8574);
    // bitSet64(station_config, CONFIG_HAS_ADS1015);
    bitClear64(station_config, CONFIG_HAS_1WIRE); // Alexa OFF
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
                                                  // bitSet64(station_config,CONFIG_HAS_RELAISx8);
    // bitSet64(ext_station_config,CONFIG_HAS_LAN);
    break;

  case SYS_ESP32_C3:
    bitClear64(station_config, CONFIG_HAS_1WIRE);
    //     bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    //       bitSet64(station_config, CONFIG_HAS_PIR);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    //bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    //      bitSet64(station_config, CONFIG_HAS_SWITCH);
    //      bitSet64(station_config, CONFIG_HAS_BEEPER);

    // bitSet64(ext_station_config, CONFIG_HAS_PCF8575);
    // bitSet64(ext_station_config, CONFIG_HAS_MCP23X17);
    // bitSet64(station_config, CONFIG_HAS_SCREEN);    // Oled
     bitSet64(ext_station_config,CONFIG_HAS_FINGERPRINTREADER);
     bitSet64(ext_station_config,CONFIG_USE_NEOPIXEL);
     
    /*
    bitSet64(station_config, CONFIG_HAS_PCF8574);
    bitSet64(station_config, CONFIG_HAS_ADS1015);
    bitClear64(station_config, CONFIG_HAS_1WIRE); // Alexa OFF
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitSet64(station_config,CONFIG_HAS_RELAISx8);   */
    // bitSet64(station_config,CONFIG_HAS_EPEVER_RS485);
    break;

  case SYS_KELLERTUER:
    // bitClear64(station_config, CONFIG_HAS_1WIRE);
    //     bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    bitSet64(station_config, CONFIG_HAS_PIR);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    bitSet64(station_config, CONFIG_HAS_2BUTTON);
    bitSet64(station_config, CONFIG_HAS_BEEPER);
    bitSet64(ext_station_config,CONFIG_HAS_FINGERPRINTREADER);

    break;

  case SYS_WT99P4C5_C5:
    // bitset64(ext_station_config,CONFIG_HAS_EXTERN_MQTT);
    break;

  case SYS_ESP32_TFT2432R:
    //     bitSet64(station_config, CONFIG_HAS_SDCARD);
    // bitSet64(station_config, CONFIG_HAS_IR);
    bitSet64(station_config, CONFIG_HAS_SLEEP);
    bitSet64(station_config, CONFIG_HAS_TOUCH);
    bitSet64(station_config, CONFIG_HAS_SDCARD);

    //     bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    //      bitSet64(station_config, CONFIG_HAS_PCF8574);
    //      bitSet64(station_config, CONFIG_HAS_ADS1015);
    //  bitSet64(station_config, CONFIG_HAS_ENS160);

    bitClear64(station_config, CONFIG_HAS_1WIRE); //
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
                                                  //      bitSet64(station_config,CONFIG_HAS_I2C_RELAISx8);
                                                  //      bitSet64(station_config,CONFIG_HAS_EPEVER_RS485);

    break;

  case SYS_ESP32_TFT8048C:
    // bitSet64(station_config, CONFIG_HAS_IR);
    // bitSet64(station_config, CONFIG_HAS_SLEEP);
    bitSet64(station_config, CONFIG_HAS_TOUCH);
    bitSet64(station_config, CONFIG_HAS_SDCARD);
    bitSet64(station_config, CONFIG_HAS_SLEEP);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitClear64(station_config, CONFIG_HAS_1WIRE); //
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitSet64(station_config, CONFIG_HAS_ENS160);

    break;

  case SYS_ESP32_TFT4848C:
    // bitSet64(station_config, CONFIG_HAS_SLEEP);
    bitSet64(station_config, CONFIG_HAS_TOUCH);
    bitSet64(station_config, CONFIG_HAS_SDCARD);
    bitSet64(station_config, CONFIG_HAS_SLEEP);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitClear64(station_config, CONFIG_HAS_1WIRE); //
    // bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    bitSet64(station_config, CONFIG_HAS_RELAIS2_1);
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    bitSet64(station_config, CONFIG_HAS_STELLMOTOR);
    bitSet64(station_config, CONFIG_HAS_ROLLO);

    break;

  case SYS_ESP32S3_GMT020:
    // bitSet64(station_config, CONFIG_HAS_IR);
    // bitSet64(station_config, CONFIG_HAS_SLEEP);
    //  bitSet64(station_config, CONFIG_HAS_SDCARD);
    bitSet64(station_config, CONFIG_HAS_SLEEP);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitClear64(station_config, CONFIG_HAS_1WIRE); //
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF

    break;

  case SYS_ESP32_TFT4880C: // 7 Zoll
                           // bitSet64(station_config, CONFIG_HAS_IR);
                           // bitSet64(station_config, CONFIG_HAS_SLEEP);
#if !USB_HOST
    bitSet64(station_config, CONFIG_HAS_TOUCH);
#endif
    // bitSet64(station_config, CONFIG_HAS_SDCARD);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitSet64(station_config, CONFIG_HAS_SLEEP);
    bitClear64(station_config, CONFIG_HAS_1WIRE); //
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    //  bitSet64(station_config, CONFIG_HAS_ENS160);

    break;

  case SYS_ESP32_TFT3248R:
    //  bitSet64(station_config, CONFIG_HAS_IR);
    //  bitSet64(station_config, CONFIG_HAS_RGBLED);
    bitSet64(station_config, CONFIG_HAS_SLEEP);
    bitSet64(station_config, CONFIG_HAS_TOUCH);
    // bitSet64(station_config, CONFIG_HAS_SDCARD);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitClear64(station_config, CONFIG_HAS_1WIRE); //
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF

    break;

  case SYS_ESP32_TFT2424C:
    // bitSet64(station_config, CONFIG_HAS_IR);
    //  bitSet64(station_config, CONFIG_HAS_RGBLED);
    bitSet64(station_config, CONFIG_HAS_TOUCH);
    //  bitSet64(station_config, CONFIG_HAS_SDCARD);
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitClear64(station_config, CONFIG_HAS_1WIRE); //
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF

    break;

  case SYS_ALEXA_2XSWITCH:

    //     bitSet64(station_config, CONFIG_HAS_IRF520);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    break;

  case SYS_FEUCHTE:
    //      bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    //          feuchte.pause_time = adc_sleep;
    // Initialize Serial Client
    // 3 ADC Ports , Single Output
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    //     void I2C_write_client(char *cstring)
    //     I2C_write_client("30"); // Atmega328 ADC 3 aus
    //     delay(20);
    //  has_servo=1;
    //      bitSet64(station_config, CONFIG_HAS_SERVO);
    //     servo_port = CONFIG_SERVO_DEFAULT_PORT;   //Fensterheber
    // bitSet64(station_config, CONFIG_HAS_STEPPER);   //NEW

    //     bitSet64(station_config, CONFIG_HAS_IRF520);
    //     bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    //     bitSet64(station_config, CONFIG_HAS_IKS01A1);
    feuchte.next_run = millis();
    break;

  case SYS_IKS01A1:
    bitSet64(station_config, CONFIG_HAS_I2C_CLIENT);
    //     feuchte.pause_time = adc_sleep;
    // Initialize Serial Client
    // 3 ADC Ports , Single Output
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    //     void I2C_write_client(char *cstring)
    //     I2C_write_client("30"); // Atmega328 ADC 3 aus
    //     delay(20);
    //  has_servo=1;
    //      bitSet64(station_config, CONFIG_HAS_SERVO);
    //     servo_port = CONFIG_SERVO_DEFAULT_PORT;   //Fensterheber
    // bitSet64(station_config, CONFIG_HAS_STEPPER);   //NEW

    //     bitSet64(station_config, CONFIG_HAS_IRF520);
    //     bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_IKS01A1);
    feuchte.next_run = millis();
    break;

  case SYS_SPYKEE:
    //     bitSet64(station_config, CONFIG_HAS_SERIELL_ECHO);
    // bitSet64(station_config, CONFIG_HAS_MOTORSHIELD);
    bitClear64(station_config, CONFIG_HAS_1WIRE); // IO MIsmatch , Change 1wire port before use it
    feuchte.next_run = millis();
    break;

  case SYS_INFO: /// deactivatesd
    bitSet64(station_config, CONFIG_HAS_SCREEN);
    //   bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT
    //     bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_ENS160);
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    break;

  case SYS_4xRelais_ESP12F: //
                            //    bitSet64(station_config, CONFIG_HAS_SCREEN);
                            //   bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    bitSet64(station_config, CONFIG_HAS_RELAIS2_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS2_2);
    bitSet64(station_config, CONFIG_HAS_ROLLO);
    bitSet64(station_config, CONFIG_HAS_STELLMOTOR);
    bitSet64(station_config, CONFIG_HAS_2BUTTON);
    bitSet64(station_config, CONFIG_HAS_SWITCH);
    bitSet64(station_config, CONFIG_HAS_HWCONFIG);
    break;

  case SYS_TTGO_TDISPLAY:
    bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT

    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitSet64(station_config, CONFIG_HAS_2BUTTON);
    bitSet64(station_config, CONFIG_HAS_ENS160);
    bitSet64(station_config, CONFIG_HAS_SLEEP);
    break;

  case SYS_SOLARGARAGE:
    bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT

    bitSet64(station_config, CONFIG_HAS_TTGO_TDISPLAY);
    bitSet64(station_config, CONFIG_HAS_SINGLE_ADC);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    bitSet64(station_config, CONFIG_HAS_2BUTTON);

    break;

  case SYS_8266_SENSOR:
    bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT

    // bitSet64(station_config, CONFIG_HAS_SCREEN);
    // bitSet64(station_config, CONFIG_HAS_ENS160);
    // bitSet64(station_config, CONFIG_HAS_I2C_RELAISx8);
    // bitSet64(station_config, CONFIG_HAS_LIGHTSENSOR);
    // bitSet64(station_config, CONFIG_HAS_IR);

    break;

  case SYS_ESPBLUE:
    // bitSet64(station_config, CONFIG_HAS_SCREEN);
    break;

  case SYS_ESP32p4MipiLCD:
    //       bitSet64(station_config, CONFIG_HAS_SCREEN);
    /*bitSet64(ext_station_config, CONFIG_HAS_BUTTON1);
    bitSet64(ext_station_config, CONFIG_HAS_BUTTON2);
    bitSet64(ext_station_config, CONFIG_HAS_BUTTON3);
    bitSet64(ext_station_config, CONFIG_HAS_BUTTON4);
    /*
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT
    bitClear64(station_config, CONFIG_HAS_1WIRE);*/
    // bitSet64(ext_station_config, CONFIG_HAS_LTEMODUL);
    // bitSet64(ext_station_config, CONFIG_HAS_NRF24L01);
    //  bitSet64(ext_station_config,CONFIG_HAS_SQLBASE);
    break;

  case SYS_TEST:
    //       bitSet64(station_config, CONFIG_HAS_SCREEN);
    /*bitSet64(ext_station_config, CONFIG_HAS_BUTTON1);
    bitSet64(ext_station_config, CONFIG_HAS_BUTTON2);
    bitSet64(ext_station_config, CONFIG_HAS_BUTTON3);
    bitSet64(ext_station_config, CONFIG_HAS_BUTTON4);
    /*
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_RELAIS1_2);
    bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT
    bitClear64(station_config, CONFIG_HAS_1WIRE);*/
    // bitSet64(ext_station_config, CONFIG_HAS_LTEMODUL);
    // bitSet64(ext_station_config, CONFIG_HAS_NRF24L01);
    //  bitSet64(ext_station_config,CONFIG_HAS_SQLBASE);
    break;

  case SYS_TROCKENRAUM:
    // PIR Settings
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_PIR);
    pir_tim = 0;
    pir_delay = 90000;
    break;

  case SYS_SONOFF_PIR:
    // PIR Settings
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_PIR);
    pir_tim = 0;
    pir_delay = 30000;
    break;

  case SYS_IRF_RELAIS:
    // Bewegungsmelder with relais settings by default
    // PIR Settings
    bitSet64(station_config, CONFIG_HAS_RELAIS1_1);
    bitSet64(station_config, CONFIG_HAS_PIR);
    pir_tim = 0;
    pir_delay = 30000;
    break;

  case SYS_ETH01:                                 //
                                                  //    bitSet64(station_config, CONFIG_HAS_SCREEN);
    bitClear64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT
                                                  //     bitSet64(station_config,CONFIG_HAS_I2C_RELAISx8);
                                                  //       bitSet64(station_config, CONFIG_HAS_TOUCH);
                                                  //       bitSet64(station_config, CONFIG_HAS_SCREEN);
                                                  //      bitSet64(station_config, CONFIG_HAS_PCF8574);
    bitSet64(ext_station_config, CONFIG_HAS_LAN); // ext

    //     bitClear64(station_config, CONFIG_HAS_1WIRE); // Alexa OFF
    bitClear64(station_config, CONFIG_HAS_ALEXA); // Alexa OFF
                                                  // bitSet64(station_config,CONFIG_HAS_I2C_RELAISx8);
                                                  //    bitSet64(station_config,CONFIG_HAS_EPEVER_RS485);
    bitClear64(station_config, CONFIG_HAS_1WIRE);

    break;

  default:
    if (logmodus)
      RexPrintf((char *) "\r\n !!!!!!!!!!!!!  NO CONFIG in COMPILER set !!!!!!!!!!!!!!!!!!!!!\n\n"); // Nothing defined

    break;
  }
}

// #include "driver/gpio.h"
#define DEEPSLEEP_BUTTON T7           // Touch 6 , Gpio 27 / Pin 15
#define BUTTON_PIN_BITMASK 0x08000000 // 2^27 in hex
uint32_t nochnlumpi=0;

void setup()
{
#ifdef ARDUINO_ARCH_ESP8266
#else
#if not defined(CONFIG_IDF_TARGET_ESP32P4) && not defined(CONFIG_IDF_TARGET_ESP32C5)
//  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); // disable Brownout
#endif
#endif
  // setup globals
  ulReqcount = 0;
  ulReconncount = 0;
  // Init Global varaibles
  setup_variables();
  gas_loop = 0;
  sensor_value = 0.0;
  cur_ref = 0; // ADC REF Value to determine if overloaded -> motor Control
  cur_diff = 0;
  osec = 0;
  // long ads_timer=0;
  // start serial
  Serial.begin(115200);

#if BUILD_SYS == SYS_LCTECHx2
  if (logmodus)
    Serial.begin(115200);
  logmodus = 0;
#else

#endif
  delay(10);
  if (logmodus)
    RexPrintfln((char *) "\nInit\n");
  delay(10);
#if defined ARDUINO_ARCH_ESP32
  ///////////////////////////////////////// DEEP SLEEP
  // Increment boot number and print it every reboot
  RexPrintfln((char *) "Boot number: " + String(bootCount++));
  //   esp_sleep_enable_ext0_wakeup
  // esp_sleep_enable_ext0_wakeup(GPIO_NUM_27,1); //1 = High, 0 = Low
  // touchSleepWakeUpEnable(BUTTON_PIN_BITMASK,THRESHOLD);
  //  touchSleepWakeUpEnable(T0,THRESHOLD);

  // Print the wakeup reason for ESP32
  if (print_wakeup_reason())
  {
    RexPrintf((char *) "\n Aufwachen aus Sleep , Boot : %d", bootCount); /*deepsleep_timer=millis();*/
  }
  // print_wakeup_touchpad();
  /*
  First we configure the wake up source
  We set our ESP32 to wake up for an external trigger.
  There are two types for ESP32, ext0 and ext1 .
  ext0 uses RTC_IO to wakeup thus requires RTC peripherals
  to be on while ext1 uses RTC Controller so doesnt need
  peripherals to be powered on.
  Note that using internal pullups/pulldowns also requires
  RTC peripherals to be turned on.
  */
  // esp_sleep_enable_ext0_wakeup(GPIO_NUM_0,0); //1 = High, 0 = Low
#endif
  // init_hw();
  //  TEST
#if (BUILD_SYS == SYS_INFO)
  //   iks01a1_setup();
#endif
  PrintFileNameDateTime();
  // prepare GPIO2 for 1Wire
  station_config = 0;
  switch_port = CONFIG_SWITCH_DEFAULT_PORT;
  bitSet64(station_config, CONFIG_HAS_1WIRE); // on ON DEFAULT
#ifdef ARDUINO_ARCH_ESP8266
  bitSet64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT
#else                                         // ESP always Alexa on
  bitSet64(station_config, CONFIG_HAS_ALEXA); // on ON DEFAULT
#endif
  color = 0;
  station_typ = STATIONTYP;
  redbluetemp = 45;
  is_beeping = 0;
  alarm_isoff = 0;
  max_pow = 1000; // Set Motor Power of 1024
  sensor_has_changed = 0;
  motor_toggle = 0;
  if (logmodus)
    RexPrintfln((char *) "\n Hostname: " + machine);
  strcpy(mqtt_extern_sensor, EXTERN_TEMP);
  extern_temp = 0;
  strcpy(mqtt_intern_sensor, INTERN_TEMP);
  intern_temp = 0;
#if (USE_LVGL)
  strcpy(mqtt_variotemp[0], KELLER_TEMP);
  variotemp[0] = 0;
  strcpy(mqtt_variotemp[1], "REXAPPS/remote/Labor/MESSSTATION1/SENSOR/ESN160_TEMP/OUT");
  variotemp[1] = 0;
  strcpy(mqtt_variotemp[2], "REXAPPS/remote/Labor/MESSSTATION1/SENSOR/ESN160_HUMI/OUT");
  variotemp[2] = 0;
  strcpy(mqtt_variotemp[3], "REXAPPS/remote/Labor/MESSSTATION1/SENSOR/ESN160_TVOC/OUT");
  variotemp[3] = 0;
  strcpy(mqtt_variotemp[4], "REXAPPS/remote/Labor/MESSSTATION1/SENSOR/ESN160_CO2/OUT");

  variotemp[4] = 0;

#endif

  setup_config(); // 1. run
  // Load config file (or not)
  spiffs_setup();
#if HAS_SD == 1
  sd_setup();
#endif


#if (USE_LVGL)
    if (BUILD_SYS == SYS_ESP32p4MipiLCD)
    {
      tft4840lvgl_setup(); // already done in setup routine
    }
#endif

  delay(500);
#ifdef ARDUINO_ARCH_ESP8266
  sprintf(ChipID, "%x", ESP.getChipId());
#elif ARDUINO_ARCH_ESP32
  sprintf(ChipID, "%x", ESP.getEfuseMac());
#elif ARDUINO_ARCH_AVR
  sprintf(ChipID, "1122334455");
#endif

  // Temp system config , because dynamic not ready

  // if(logmodus) RexPrintf((char *) "\rUDP Buffer Size : %d\n",UDP_TX_PACKET_MAX_SIZE);

  if (loaded_station_config != 0)
    station_config = loaded_station_config;
  else
    setup_config(); // 2. run

  setup_ports();

nochnlumpi=millis();
#if BUILD_SYS == SYS_ESP32_C3     /// Turbo Boot to fingerprinter
  /*delay(200);
  init_fingerprintreader();
  while(!fingerloop() && nochnlumpi + 30000 > millis());
  */
#endif

  ///////////////
  /////// Setup loaded from file , init of variables done
  ////

#if eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eTFTEYES && eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eC3OLED && eTFT_DEVICE != eJC4880
  // if (station_typ == BASE) tft_init();
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {
      tft_setup(); // already done in setup routine
                   //   drawBmp("/jungs1.bmp", 200, 200);
  }
#endif


#if USE_I2C_ADC_CLIENT == 1
  i2c_ADC_init();
#endif

#if eTFT_DEVICE == eI2C_REMOTE_TFT
  I2C_init(oled_sda, oled_scl);
  delay(100);
  i2c_remotedisplay_init();
#endif
#if eTFT_DEVICE == eC3OLED
  c3setup();
  // return;
#endif
#if STATIONTYP == ESP32_8048S043C || STATIONTYP == ESP32_8048S070C
  init_psram();
#endif

#if STATIONTYP == WT32_ETH01
  lan8720_setup();

#endif
#if not defined USE_NO_I2C && BUILD_SYS != SYS_ESP32_C3 && BUILD_SYS != SYS_KELLERTUER
  // XTRAWire.begin(oled_sda,oled_scl);
#endif
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {
    //  pinMode(TFT_BL, OUTPUT);
    //   analogWrite(TFT_BL,128);
  }
  // tm_setup();
  if (bitRead64(station_config, CONFIG_HAS_PCF8574))
  {
    pcf_setup();
  }
  if (bitRead64(station_config, CONFIG_HAS_ADS1015) || bitRead64(station_config, CONFIG_HAS_CLIENT_ADC) || BUILD_SYS == SYS_FEUCHTE_LICHT)
  {
    ads_setup();
  }
#if (BUILD_SYS == SYS_INFO)
  //    iks01a1_setup();
#endif
#if HAS_LAN8270 == 1
  lan8720_setup();
#endif
  // delay(5000);
  if (use_network)
  {
#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
    // wifiInit();
    // if(!eth_connected)
    if (BUILD_SYS != SYS_P4_DEV)
      WiFiStart();
    else
      P4_network_init();
#else

    RexPrintfln((char *) "\n LAN Startup W5100");
    Ethernet.init(10);
    delay(1000);
    Ethernet.begin(mac);
    RexPrintf((char *) "server is at ");
    RexPrintfln(Ethernet.localIP());
    IPAddress myIp = Ethernet.localIP();
    // sprintf(ip_address, "%d.%d.%d.%d", myIp[0], myIp[1], myIp[2], myIp[3]);

    // strcpy(ip_address,(char *) Ethernet.localIP());
#endif
    delay(1000);

    rexota_setup();

    webserver_start();

    create_initial_rem_station_entry();
    delay(1000);
    if (logmodus)
      RexPrintfln((char *) "WEB Server started");
#if USE_ALEXA == 1
    if (bitRead64(station_config, CONFIG_HAS_ALEXA))
      wemos_setup();
#endif
    // Start the server

    ntp_setup();
    ntp_run();
    //  if(time_offset > 3600) dst=true; else dst=false;
    dst_check();
    // SUNSET/SUNRISE 15 min earlier / later V1.82
    Sunrise = myhome.sunrise(years(), months(), days(), dst);
    Sunset = myhome.sunset(years(), months(), days(), dst);
    // RexPrintf((char *) "\rSurise=%d   Sunset =%d\n",Sunrise,Sunset);
    task_set_sunrise_and_dawn();
    mqtt_setup();
    delay(500);
    mqtt_loop(station_config);
    udp_setup();
    RexPrintf((char *) "\n Vor SEND\n");
    mqtt_send(CONFIG_REXOMATEN);
  }

#if HAS_RS485 == 1
  rs485_setup();
#endif
  check_bootup_task_machine();
  RexPrintf((char *) "\n Vor REM\n");

  if (bitRead64(station_config, CONFIG_HAS_ADS1015))
  {
    ads_timer = millis();

    ads_initloop();
  }
#if HAS_BLUETOOTH_SERIAL == 1
  RexPrintf((char *) "\n BLUETOOTH , use < to enable > to disable\n");
  // blue_serial_setup();
#endif
#if BUILD_SYS == SYS_WEBRADIO //|| BUILD_SYS == SYS_P4_DEV
  radio_setup();
#endif
#if HAS_WEBSERIAL == 1
  RexPrintf((char *) "\n Vor WEBSERIAL SETUP\n");
  webserial_setup();
#endif
  RexPrintf((char *) "\n Vor Email\n");
  delay(1000);
#if NO_EMAIL == 0
  loadEmail();
  sendmail("Bootup of " + machine + "@" + myWiFiIP.toString(), "Bootup");
#endif

#if eTFT_DEVICE == eI2C_REMOTE_TFT
  i2c_remotedisplay_init();
#endif
#if FTP_SERVER == 1
  if (use_network)
    ftp_init();
#endif
#if HAS_IR == 1
  if (bitRead64(station_config, CONFIG_HAS_IR))
  {
    ir_init(); // already done in setup routine
    //  drawBmpfromLittleFS("/bg.bmp", 0, 0);
  }
#endif
#if (BUILD_SYS == SYS_INFO)
  //    iks01a1_setup();
#endif

  //  testText();
#if defined ARDUINO_ARCH_AVR || defined ARDUINO_ARCH_SAM
  hwdata2flash();
#endif
#if BUILDSYS == SYS_CAM
  cam_setup();
#endif
//CSI_CAM_setup();

#if USE_EYES == 1
  eyes_setup();
#endif
  if (bitRead64(station_config, CONFIG_HAS_ENS160))
  {
    esn160_setup();
  }
  deepsleep_timer = millis();
#if FILEBROWSER == 1
//    filemgr_setup();
#endif
#if HAS_1WIRE_STORE == 1
  if ((mqtt_extern_sensor[0] != '-')) // Extern Sensor
  {
    externtemp = new ONEW1_mess;
  }
#endif

#if BUILD_SYS == SYS_KC868_A16
  kc868_A16_setup();
#endif
#if BUILD_SYS == SYS_KC868_A6
  kc868_A6_setup();
// rtc_setup();
#endif
#if defined HAS_NRF24
  if (use_network)
    if (bitRead64(ext_station_config, CONFIG_HAS_NRF24L01))
      rfsetup();
#endif
#if (USE_LTE)
  if (bitRead64(ext_station_config, CONFIG_HAS_LTEMODUL)) lte_setup();
#endif
  // if(bitRead64(ext_station_config,CONFIG_HAS_GAMEPAD)) joysetup();
#if (USE_SQL)
  if (use_network) sqlsetup();
#endif
#if BUILD_SYS == SYS_P4_DEV 
  CCstart(); // Start CPUCHAT
             // SerialLine();
  radio_setup();
// kb_main();
// delay(5000); RexPrintf((char *) "\rNext Step USB\r");
// usb_setup();
// kb1_setup();
#endif
#if BUILD_SYS == SYS_P4_DEV  || USB_HOST
  kb_main();
#endif
  // np_setup();
  /*RexPrintf((char *) "\n Found %d files in FTP Dir\n",ftpclient_Test("",".jpg"));
  delay(1000);
  RexPrintf((char *) "\n Found %d files in FTP Dir\n",ftpclient_Test("",".txt"));*/
  //load_filelist();
  // play_httpvideo();
  // http_TEST();
  //   P4_network_init();

  // rss_setup();
#if OLED_CONSOLE
  OLED_booting_mess("Console ready");
  delay(500);
  OLED_console(0); // Init
#endif

#if (HAS_FINGERPRINTREADER)
if (bitRead64(ext_station_config, CONFIG_HAS_FINGERPRINTREADER))
{
  init_fingerprintreader();
}
#endif
#if BUILD_SYS == SYS_ESP32p4MipiLCD

   radio_setup();

#endif

RexPrintf((char *) "\n SETUP END\n");

} // Setup end
///////////// Setup end// Setup end// Setup end// Setup end// Setup end// Setup end// Setup end// Setup end// Setup end// Setup end// Setup end// Setup end// Setup end//
void ble_loop();

void check_motor_toogle()
{
  if (station_typ)
    return;         // No STD_MODULE
  if (motor_toggle) // Motor Pins / Steuerung vertauscht
  {
    close_valve = CONFIG_MOTOR_DEFAULT_PORT2;
    open_valve = CONFIG_MOTOR_DEFAULT_PORT1;
  }
  else
  {
    close_valve = CONFIG_MOTOR_DEFAULT_PORT1;
    open_valve = CONFIG_MOTOR_DEFAULT_PORT2;
  }
}

#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
#define TX_POWER WIFI_POWER_15dBm

void WiFiStart()
{
  int xx = 0;
 RexPrintf("\r\nWIFI START\r\n");
  station_wifi_mode = 0;
  if (logmodus)
    RexPrintf((char *) "\nChip ID: 0x");
  if (logmodus)
    RexPrintf((char *) "%s", ChipID, HEX);
  if (!use_network)
    return;
  ulReconncount++;
  //  hostname += String(ESP.getChipId(), HEX);
  WiFi.mode(WIFI_STA);
#ifdef ARDUINO_ARCH_ESP8266
  WiFi.hostname(machine);
#else
  //  WiFi.hostname(machine);

#endif
#ifndef ARDUINO_ARCH_ESP8266
  esp_wifi_start();
#endif

#if CONFIG_IDF_TARGET_ESP32C3 == 1 // Bug in Hardware , set it manual
  WiFi.setTxPower(WIFI_POWER_15dBm);
#endif
  delay(100);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  { // For ESP Version > 2
    if (logmodus)
      RexPrintf((char *) "Connect to network ");
    if (logmodus)
      RexPrintfln(ssid);
    delay(1000);
    if (xx++ > 10)
    {
      strcpy(ssid, &machine[0]);
      strcpy(password, "12345678");
      WiFi.mode(WIFI_AP);
      status = WiFi.softAP(ssid, password);
      if (logmodus)
        RexPrintf((char *) "\rWIFI AP STATIONMODE started\n Stationname:%s Password :%s", ssid, password);
      station_wifi_mode = 1;
      wifi_is_connected = 0;
      AP_ticker = millis();
      break;
    }
  }

  if (logmodus)
    RexPrintfln((char *) " ... connected");
  wifi_is_connected = 1;
  if (bitRead64(station_config, CONFIG_HAS_SCREEN))
  {
    //    if (station_wifi_mode) OLED_booting_mess("AP Mode");
    //   else OLED_booting_mess("Connected");
    //    delay(1000);
  }

  // Print the IP address
  if (station_wifi_mode)
    myWiFiIP = WiFi.softAPIP();
  else
    myWiFiIP = WiFi.localIP();
  // sprintf(ip_address, "%s", myWifiIp.toString());
  //   strcpy(ip_address,WiFi.localIP());
#if HAS_WEBSERIAL == 1
  sprintf(webserial_address, "http://%s:81/webserial", myWiFiIp.toString());
  ;
#endif
  if (logmodus)
    RexPrintfln(myWiFiIP.toString());
}

void printEncryptionType(int thisType)
{
  // read the encryption type and print out the name:
#ifdef ARDUINO_ARCH_ESP32
  return;
#else
  switch (thisType)
  {
  case ENC_TYPE_WEP:
    if (logmodus)
      RexPrintfln((char *) "WEP");
    break;
  case ENC_TYPE_TKIP:
    if (logmodus)
      RexPrintfln((char *) "WPA");
    break;
  case ENC_TYPE_CCMP:
    if (logmodus)
      RexPrintfln((char *) "WPA2");
    break;
  case ENC_TYPE_NONE:
    if (logmodus)
      RexPrintfln((char *) "None");
    break;
  case ENC_TYPE_AUTO:
    if (logmodus)
      RexPrintfln((char *) "Auto");
    break;
  }
#endif
}
#endif
#if defined ARDUINO_ARCH_ESP32
#include <driver/rtc_io.h>
#include <esp_wifi.h>
#endif

int print_wakeup_reason()
{
#if defined ARDUINO_ARCH_ESP32
  esp_sleep_wakeup_cause_t wakeup_reason;

  wakeup_reason = esp_sleep_get_wakeup_cause();

  switch (wakeup_reason)
  {
  case ESP_SLEEP_WAKEUP_EXT0:
    RexPrintfln((char *) "Wakeup caused by external signal using RTC_IO");
    return 1;
    break;
  case ESP_SLEEP_WAKEUP_EXT1:
    RexPrintfln((char *) "Wakeup caused by external signal using RTC_CNTL");
    break;
  case ESP_SLEEP_WAKEUP_TIMER:
    RexPrintfln((char *) "Wakeup caused by timer");
    break;
  case ESP_SLEEP_WAKEUP_TOUCHPAD:
    RexPrintfln((char *) "Wakeup caused by touchpad");
    break;
  case ESP_SLEEP_WAKEUP_ULP:
    RexPrintfln((char *) "Wakeup caused by ULP program");
    break;
  default:
    RexPrintf((char *) "Wakeup was not caused by deep sleep: %d\n", wakeup_reason);
    break;
  }
#endif
  return 0;
}

#if (USE_LVGL)
char STDCHARTS[]="/data/charts.dta";
#endif

void restart()
{
#if (USE_LVGL)
      rex_lvgl_write_charts_data(STDCHARTS);
#endif

#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
      digitalWrite(2, 1);
#ifdef ARDUINO_ARCH_ESP8266
      ESP.reset(); /// Restart , does not work
#else
      ESP.restart();
#endif
#endif
}

int tetris = 0, starship = 0;
int lupicnt=0;

void loop()
{
  // check if WLAN is connected
#if !defined ARDUINO_ARCH_AVR && !defined ARDUINO_ARCH_SAM
  if (bitRead64(station_config, CONFIG_HAS_SLEEP))
    check_sleep_state();
#if defined HAS_NRF24
  if (bitRead64(ext_station_config, CONFIG_HAS_NRF24L01))
    rfloop();
#endif
//  if (!station_wifi_mode && WiFi.status() != WL_CONNECTED && sleepmode != 2 && !eth_connected)
#if defined HAS_TETRIS
  if (tetris)
  {
    if (!tetris_loop())
      return;
    tetris = 0;
    DesktopReLoad();
    tft_loop();
    return;
  }
#endif
#if defined HAS_STARSHIP
  if (starship)
  {
    if (!starship_loop())
      return;
    starship = 0;
    DesktopReLoad();
    tft_loop();
    return;
  }
#endif
  if (!station_wifi_mode && sleepmode != 2 && !eth_connected)
  {
    if (!wifi_retries)
    {
      // wifiInit();

      if (!wifi_is_connected && use_network && BUILD_SYS != SYS_P4_DEV)
        WiFiStart();
    }
  }
  if (station_wifi_mode && ((AP_ticker + 600000) < millis())) // Reset after 600 Sek in AP-Mode
  {

    //         digitalWrite(2, 1);
    RexPrintfln((char *) "RESET to REBOOT in WIFI MODE");
    delay(1000);
    restart();
  }
#endif

  {
    // Calibrate motor
    if (bitRead64(station_config, CONFIG_HAS_VENTIL) && ventil_stand == 255)
    {
      mqtt_status_mess("Init Valve");
      calibrate_radiator_valve();
      mqtt_status_mess("Normal Operating");
    }
    // ETH.localIP();
    //  Calibrate motor optical
    /*  if (has_new_ventil && ventil_stand == 255)
      {
        mqtt_status_mess("Init Valve");
        new_ventile_setup();
        mqtt_status_mess("Normal Operating");
      }*/
#if USB_HOST
    kb_loop();
#endif
#if BUILD_SYS == SYS_P4_DEV  // CPUCHAT
    //check_ccserial();                                       // Check for CPU Chat
    audio_loop();
#elif BUILD_SYS == SYS_ESP32p4MipiLCD
   audio_loop();
#endif

    serial_loop();
#if USE_EYES == 1
    eyes_loop();
#endif
    // RexPrintf((char *) "Vor BLE LOop");
    ble_loop();

    if (bitRead64(station_config, CONFIG_HAS_PIR)) // && relais1_man_set == 0)
    {
      int ipir = digitalRead(pir_port);
      //  if(o_pir != ipir)
      {
        if (ipir)
        {
          pir_tim = millis();
          if (PIR_Relais_state == 0)
          {
            sensor_has_changed = CONFIG_HAS_PIR;
            PIR_Relais(1);
            RexPrintfln((char *) "PIR event ON");
            delay(100);
          }
        }
        else
        {
          if (pir_tim > 0 && ((pir_tim + pir_delay) < millis()))
          {
            PIR_Relais(0);
            sensor_has_changed = CONFIG_HAS_PIR;
            pir_tim = 0;
            RexPrintfln((char *) "PIR event OFF");
            delay(100);
          }
        }
        o_pir = ipir;
      }
    }

    // sw_relais1_onoff(0);
    if (bitRead64(station_config, CONFIG_HAS_PIRx3))
    {
      if (digitalRead(pir1_port) == 1)
      {
        pir1_detect = 1;
        //     if(logmodus) RexPrintfln((char *) "PIR1");
        pir_detect = 1;
        sensor_has_changed = CONFIG_HAS_PIRx3;
      }
      else
        pir1_detect = 0;

      if (digitalRead(pir2_port) == 1)
      {
        pir2_detect = 1;
        pir_detect = 1;
        //      if(logmodus) RexPrintfln((char *) "PIR2");
        sensor_has_changed = CONFIG_HAS_PIRx3;
      }
      else
        pir2_detect = 0;

      if (digitalRead(pir3_port) == 1)
      {
        pir3_detect = 1;
        pir_detect = 1;
        //      if(logmodus) RexPrintfln((char *) "PIR3");
        sensor_has_changed = CONFIG_HAS_PIRx3;
      }
      else
        pir3_detect = 0;

      if (relais1_man_set == 0) // No Manual Switch set and low light
      {
        if (pir_detect)
        {
          pir_tim = millis();
          if (relais1_onoff == 0)
          {
            sensor_has_changed = CONFIG_HAS_RELAIS1_1;
            if (light_value <= LIGHT_ON_VALUE && !relais1_man_set)
              sw_relais1_onoff(1);
            //         if ( !relais1_man_set ) sw_relais1_onoff(1);
          }
          pir_detect = 0;
        }
        else
        {
          if (pir_tim > 0 && ((pir_tim + pir_delay) < millis()))
          {
            if (!relais1_man_set)
              sw_relais1_onoff(0);

            sensor_has_changed = CONFIG_HAS_RELAIS1_1;
            pir_tim = 0;
          }
        }
      }
    }

    if (station_typ == WITTYCLOUD)
    {
      // Disble/enable alarm
      xc = digitalRead(WITTY_BUTTON);
      //  if(logmodus) RexPrintf((char *) "%d",xc);
      if (xc == LOW)
      {
        if (alarm_isoff)
        {
          if (logmodus)
            RexPrintf((char *) "\nAlarm ON");
          alarm_isoff = 0;
          tone(beeper_port, 2000, 2000);
        }
        else
        {
          if (logmodus)
            RexPrintf((char *) "\nAlarm OFF");
          alarm_isoff = 1;
          noTone(beeper_port);
        }
        delay(500);
      }
    }

    if (bitRead64(station_config, CONFIG_HAS_SCREEN_144) && entprell <= millis()) // has 3 Buttons
    {
      int xc1, xc2, xc3;
      // Disble/enable alarm
      xc1 = digitalRead(CONFIG_TFT_144_BUTTON_1);
      xc2 = digitalRead(CONFIG_TFT_144_BUTTON_2);
      xc3 = digitalRead(CONFIG_TFT_144_BUTTON_3);
      //  if(logmodus) RexPrintf((char *) "%d",xc);
      if (xc1 == LOW)
      {
        entprell = millis() + 500;
        if (logmodus)
          RexPrintf((char *) "Button 1 Pressed");
        //    post_data("http://192.168.2.112/?pin=012RELAIS1_ON","");
        //  mqtt_send_mess(CONFIG_TFT_144_BUTTON_1_TARGET,"1");
      }
      else if (xc2 == LOW)
      {
        entprell = millis() + 500;
        if (logmodus)
          RexPrintf((char *) "Button 2 Pressed");
        //     post_data("http://192.168.2.112/?pin=013RELAIS2_ON","");

        // mqtt_send_mess(CONFIG_TFT_144_BUTTON_2_TARGET,"1");
      }
      else if (xc3 == LOW)
      {
        entprell = millis() + 500;
        if (logmodus)
          RexPrintf((char *) "Button 3 Pressed");
        //      post_data("http://192.168.2.112/?pin=014RELAIS1_OFF","");
        //      post_data("http://192.168.2.112/?pin=015RELAIS2_OFF","");
        //      mqtt_send_mess(CONFIG_TFT_144_BUTTON_1_TARGET,"0");
        //      mqtt_send_mess(CONFIG_TFT_144_BUTTON_2_TARGET,"0");
      }
      else
        entprell = 0;
    }
    if (bitRead64(station_config, CONFIG_HAS_RGBLED) && rgb_flow == 1)
    {
      if (r_x < 1023)
      {
        r_x++;
        //     analogWrite(rgbled_port1, r_x);
      }
      else if (g_x < 1023)
      {
        g_x++;
        //       analogWrite(rgbled_port2, g_x);
      }
      else if (b_x < 1023)
      {
        b_x++;
        //         analogWrite(rgbled_port3, b_x);
      }
      else
      {
        b_x = 0;
        r_x = 0;
        g_x = 0;
      }

      analogWrite(rgbled_port1, r_x);
      analogWrite(rgbled_port2, g_x);
      analogWrite(rgbled_port3, b_x);
      delay(10); // Attention
    }
    // if(logmodus) RexPrintfln(r_x);
#if eTFT_DEVICE == ili9341 || eTFT_DEVICE == eTFT350 || eTFT_DEVICE == eGC9A01 || eTFT_DEVICE == eTFT430 || eTFT_DEVICE == eTFT700 || eTFT_DEVICE == eTFT480
     if (bitRead64(station_config, CONFIG_HAS_TOUCH)) ts_loop();
      tft_loop();
#elif BUILD_SYS == SYS_TTGO_TDISPLAY
    tft_loop();

#elif  BUILD_SYS == SYS_ESP32p4MipiLCD
    lvgl_loop();
#if (USE_ARDUINO_GFX_AND_LVGL)    
    gfx_loop();
#endif
    //lvgl_loop();

#elif eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eC3OLED && eTFT_DEVICE != eSSD1306_V2 && eTFT_DEVICE != eJC4880
      if (bitRead64(station_config, CONFIG_HAS_SCREEN) || station_typ == BASE)
      {
//       lovyan_lvgl_loop();
       tft_loop();
      }

#endif

    if (bitRead64(station_config, CONFIG_HAS_ADS1015) || bitRead64(station_config, CONFIG_HAS_SINGLE_ADC) || bitRead64(station_config, CONFIG_HAS_CLIENT_ADC) ||  BUILD_SYS == SYS_FEUCHTE_LICHT )
    {
      if ((ads_timer + (adc_sleep * 1000)) < millis())
      {
        ads_loop();
        ads_timer = millis();
      }
      check_notfallAUS();
    }
    if (bitRead64(station_config, CONFIG_HAS_IR))
    {
      //  ir_loop();
    }
#if (defined MAX_PORTEXPANDER)

    portext_loop();
#endif

   // CSI_CAM_loop();
    ////////////////////7777777777777777777777777777777777777777777777777777777777777777777777777777777777777777//////////// EVery SECOND
    if (osec != seconds())
    {
      if (bitRead64(station_config, CONFIG_HAS_PCF8574))
        pcf_loop();
      // myudp_write(seconds());
      if (bitRead64(station_config, CONFIG_HAS_1WIRE))
      {
        read_ds1820();
      }
#if BUILD_SYS == SYS_KC868_A6
      // rtc_loop();
#endif
#if HAS_RS485 == 1
      if (bitRead64(station_config, CONFIG_HAS_EPEVER_RS485))
      {

        rs485_loop();
      }
#endif
#if (USE_LVGL)
      //rex_lvgl_clock();
      //     rss_loop();
      //rex_lvgl_memory();
      //tft_diashow();
      //Rex_flush_Monitor();
#endif
// RexPrintf((char *) "\nSeconds LOop");
#if eTFT_DEVICE == eC3OLED
      c3loop();
#endif
#if defined ARDUINO_ARCH_ESP32 && (BUILD_SYS != SYS_WEBRADIO && BUILD_SYS != SYS_SOLAR2) && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eC3OLED && eTFT_DEVICE != eJC4880
      if (bitRead64(station_config, CONFIG_HAS_SCREEN))
        tft_diashow();
#endif
      if (bitRead64(station_config, CONFIG_HAS_ENS160) && esntimer++ >= ESN160_TIMER) // every 10 seconds
      {
        esn160_loop();
        esntimer = 0;
      }
#if eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != eC3OLED && eTFT_DEVICE != eJC4880 && BUILD_SYS != SYS_TTGO_TDISPLAY
      if (bitRead64(station_config, CONFIG_HAS_SCREEN))
        DesktopTouchBtn();
#endif
#if BUILD_SYS == SYS_FEUCHTE_LICHT
      // if(USE_I2C_ADC_CLIENT == 1) i2c_ADC_read();
#endif
#if BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLAR2
      if (solar_automode == TRUE)
        check_switchover();
#endif
      if (bitRead64(station_config, CONFIG_HAS_LIGHTSENSOR))
      {
        light_value = analogRead(WITTY_LIGHT_SENSOR);
        if (logmodus)
          RexPrintfln(light_value);
      }

      // Every hour
      if (o_hour != hours())
      {
        if (use_network)
          mqtt_send(CONFIG_REXOMATEN);
        o_hour = hours();

        switch(hours())
        {
          case 0: 
#if HAS_1WIRE_STORE == 1
              onewire_store_reset();
#endif
#if (USE_LVGL && USE_JC8012)        
        rex_lvgl_switch_series(); 
#endif  
          break;

          default: break;

        }
#if HAS_1WIRE_STORE == 1
        if (o_hour == 0)
          onewire_store_reset();
#endif
        if (use_network)
          ntp_update();
      }
      // Every Minute
      if (oomin != minutes())
      {
#if BUILD_SYS == SYS_P4_DEV 
 //       CCsend("$Keepalive Package vom anderen Computer");
#endif
        if (bitRead64(station_config, CONFIG_HAS_STELLMOTOR))
        {
          check_stellmotor();
        }
#if (use_SQL)
        if (use_network)  sqlloop();
#endif        
#if eTFT_DEVICE == eI2C_REMOTE_TFT

        int x = 0;
        char ttime[9];
        sprintf(ttime, "%.2d:%.2d:%.2d", hours(), minutes(), seconds());
        ext_data[x].xpos = 120;
        ext_data[x].ypos = 172;
        ext_data[x].len = 160;
        ext_data[x].wid = 60;
        ext_data[x].bgcolor = REM_BLACK;
        ext_data[x].nummer = x;
        strcpy(ext_data[x].text, ttime);
        ext_data[x].actionid = 0;
        ext_data[x].tzize = 2;
        ext_data[x].type = EXDATA_BUTTON;
        ext_data[x].tcolor = REM_LIGHTLIGHTBLUE;
        I2C_write_client(&ext_data[x]);
#endif
#if HAS_1WIRE_STORE == 1
        onewire_store();
#endif
#if (BUILD_SYS == SYS_INFO)
        //    iks01a1_loop();
#endif
 //       rex_lvgl_chart_add_data();
        switch (minutes())
        {
        case 0: 
#if (USE_LVGL && USE_JC8012)        
        rex_lvgl_chart_add_data(); 
#endif      
        break;
        case 5: break;
        case 10: break;         
        case 15: 
#if (USE_LVGL && USE_JC8012)        
        rex_lvgl_chart_add_data(); 
#endif   
        break;
        case 20: break;
        case 25: break;           
        case 30: 
#if (USE_LVGL && USE_JC8012)        
        rex_lvgl_chart_add_data(); 
#endif          
        break;
        case 35: break;
        case 40: break;
        
        case 45: 
#if (USE_LVGL && USE_JC8012)        
        rex_lvgl_chart_add_data(); 
#endif  
        break;
        case 50: break;
        case 55: break;
#if HAS_MQTTDB
          remstat_add_daily_value();
#endif
          break;
          case 59: // save Tempvalues when hours() 23
                  if(hours() == 23)
                  {
#if (USE_LVGL && USE_JC8012)                    
                    rex_lvgl_write_daily_data();
#endif
                  }
#if (USE_LVGL && USE_JC8012)                    
                    rex_lvgl_write_charts_data(STDCHARTS);
#endif

                  break;
        default:
          break;
        }

        oomin = minutes();
      }
      // Midnight  event
      if (seconds() == 0 && hours() == 0 && minutes() == 0)
      {
        dst_check();
        Sunrise = myhome.sunrise(years(), months(), days(), dst);
        Sunset = myhome.sunset(years(), months(), days(), dst);
        task_set_sunrise_and_dawn();
#if (USE_SQL)        
        if (bitRead64(ext_station_config, CONFIG_HAS_SQLBASE))
        {
          if (use_network)  SQLCreateLoggerTable();
        }
#endif        
      }   
      task_machine();

      if (bitRead64(station_config, CONFIG_HAS_IKS01A1))
      {
        //  iks01a1_loop();
      }

      if (bitRead64(station_config, CONFIG_HAS_VOLTMETER))
      {
        volt_value = analogRead(CONFIG_VMETER_PORT);
        voltage1 = voltage_calc(volt_value);
        if (voltage1 >= voltage24_on)
          power_is_ok = 1; // Schalte RFN520 auf low , schalte Solid State Relay AN
        if (voltage1 < voltage24_off)
        {
          power_is_ok = 0;
        } // Notfall OFF baTTERRIE SCHWACH
        if (logmodus)
          RexPrintf((char *) "ADC: %d V %.2f\n", volt_value, voltage1);
      }

      if (bitRead64(station_config, CONFIG_HAS_VOLTMETER12))
      {
        volt_value = analogRead(CONFIG_VMETER_PORT);
        volt2_value = analogRead(CONFIG_VMETER2_PORT);
        voltage1 = voltage_calc(volt_value);
        voltage2 = voltage_calc(volt2_value);
        if (voltage2 < voltage24_off || voltage2 > voltage24_on)
          switch_over_batterie(voltage2);
        //    volt3_value = analogRead(CONFIG_VMETER3_PORT);

        if (logmodus)
          RexPrintf((char *) "ADC:  V %.2f   V %.2f\n", voltage1, voltage2);
      }
      // Multi ADC
      if (bitRead64(station_config, CONFIG_HAS_I2C_CLIENT) && MAX_ADCS > 0 && BUILD_SYS != SYS_WEBRADIO && (feuchte.next_run < millis()))
      {
        //      pinMode(CONFIG_ADC1_ON_PIN, OUTPUT);
        I2C_read_client(TARGET_I2C_RELAISx8);
        //      if(logmodus) RexPrintfln((char *) "X");  // Trigger messung an Atmega328
        feuchte.next_run = millis() + (adc_sleep * 1000); // Pausetimer setzen
      }

      if (onewires_found && station_typ == WITTYCLOUD) // KESSEL Überwachung !!
      {
        analogWrite(rgbled_port1, 0);
        analogWrite(rgbled_port2, 0);
        analogWrite(rgbled_port3, 0);
        if (onewirepool[0].messwert > redbluetemp)
        {
          analogWrite(rgbled_port1, 1024);
          noTone(beeper_port);
          is_beeping = 0;
        }
        else
        {
          analogWrite(rgbled_port3, 1024);
          if (is_beeping >= 5)
          {
            if (!alarm_isoff)
              tone(beeper_port, 2000, 500);
            else
              noTone(beeper_port);
          }
          else
            is_beeping++;
          /*      {
                  noTone(beeper_port);
                  is_beeping = 0;
                }*/
        }
      }
      // if(bitRead64(station_config, CONFIG_HAS_PIR)) if(logmodus) RexPrintf((char *) "PIR:%d-",digitalRead(pir_port));
      if (bitRead64(station_config, CONFIG_HAS_ROLLO))
        secure_off(); // At the moment only for Rollo needed , relais aus
      osec = seconds();
    }

    //    clock_loop();
    if (NO_OTA == 0)
      rexota_loop();
    // tm_loop();
#if (eTFT_DEVICE == eSSD1306 && BUILD_SYS != SYS_P4_DEV)
    //   if (bitRead64(station_config, CONFIG_HAS_SCREEN))
    oled_loop();
#endif
#if eTFT_DEVICE == eSSD1306_V2
    if (bitRead64(station_config, CONFIG_HAS_SCREEN))
      oled_V2_loop();
#endif

    // sensor_value += analogRead(A0);
    gas_loop++;

    if ((bitRead64(station_config, CONFIG_HAS_I2C_RELAISx8) || bitRead64(station_config, CONFIG_HAS_I2C_CLIENT)) && (millis() > i2ctimer))
    {
      if (!i2c_remote_config)
        I2C_check_status(); // Read State from I2C slave
      else
        I2C_client_check(); // read response from slave
      // I2C_check_adc();
      if (bitRead64(i2c_remote_config, I2C_CLIENT_HAS_TMC1680))
      {
        if (BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLAR2)
          disp_voltage_i2c(analog_printables[4], analog_printables[5]);
        // else disp_voltage_i2c(15.0,22.0);
      }
      i2ctimer = millis() + i2ctimer_clock;
      set_i2c_graphic();
    }
    if (bitRead64(station_config, CONFIG_HAS_SWITCH))
    {

      window_status = check_window();
      if (switch_inverted)
      {
        if (window_status == 1)
          window_status = 0;
        else
          window_status = 1;
      }
      if (fenster_change != window_status)
      {
        if (logmodus)
          RexPrintf((char *) "Fenster Status gewechselt auf :");
        if (window_status == 1) // windows closed
        {
          //       if (old_ventil > 0 ) ventil_set(old_ventil);
          if (logmodus)
            RexPrintfln((char *) "ZU");
        }
        else
        {
          //        old_ventil = ventil_stand;
          //       ventil_set(0);
          if (logmodus)
            RexPrintfln((char *) "AUF");
        }
        fenster_change = window_status;
        sensor_has_changed = CONFIG_HAS_SWITCH;
      }
    }
    if (bitRead64(station_config, CONFIG_HAS_5BUTTONS))
    {
      int y = 0;
      /*
      cli();
      if(logmodus) RexPrintf((char *) "%.4d # ",analogRead(CONFIG_5BUTTON1));sei();
      cli(); if(logmodus) RexPrintf((char *) "%.4d # ",analogRead(CONFIG_5BUTTON2));sei();
      cli();if(logmodus) RexPrintf((char *) "%.4d # ",analogRead(CONFIG_5BUTTON3));sei();
      cli();if(logmodus) RexPrintf((char *) "%.4d # ",analogRead(CONFIG_5BUTTON4));sei();
      cli();if(logmodus) RexPrintf((char *) "%.4d # ",analogRead(CONFIG_5BUTTON5));sei();
      */
      /*      if(analoglRead(CONFIG_5BUTTON1))
            {
              if(logmodus) RexPrintf((char *) "Button 1 pressed"); y++;
            }
            if(analoglRead(CONFIG_5BUTTON2))
            {
              if(logmodus) RexPrintf((char *) "Button 2 pressed");y++;
            }
            if(analoglRead(!CONFIG_5BUTTON3))
            {
              if(logmodus) RexPrintf((char *) "Button 3 pressed");y++;
            }
            if(analoglRead(CONFIG_5BUTTON4))
            {
              if(logmodus) RexPrintf((char *) "Button 4 pressed");y++;
            }
            if(analoglRead(CONFIG_5BUTTON5))
            {
              if(logmodus) RexPrintf((char *) "Button 5 pressed");y++;
            }
            if(y)
            */
      // if(logmodus) RexPrintfln((char *) "");
    }
    if (bitRead64(station_config, CONFIG_HAS_2BUTTON))
    {
      int button_2b1 = digitalRead(buttonx2_1_port);
      int button_2b2 = digitalRead(buttonx2_2_port);
      // RexPrintf((char *) "bUTTON 1 %d",button_2b1); delay(10);
#if defined HAS_STARSHIP
      if (!button_2b1)
      {
        starship_setup();
        starship = 1;
        return;
      }
#endif
#if defined HAS_TETRIS
      if (!button_2b2)
      {
        tetris_setup();
        tetris = 1;
        return;
      }
#endif
#if BUILD_SYS == SYS_KELLERTUER
      {
        if (o_2b1 != button_2b1)
        {
          if (button_2b1)
          { // sw_relais1_onoff(1);
            if (logmodus)
              RexPrintf((char *) "Button1 pressed, ON");
          }
          else
          { // sw_relais1_onoff(0);
            if (logmodus)
              RexPrintf((char *) "Button1 released, OFF");
          }
          o_2b1 = button_2b1;
          //       doubleclicktimer=millis();
          delay(100);
        }
        if (o_2b2 != button_2b2)
        {
          if (button_2b2)
          { // sw_relais2_onoff(1);
            if (logmodus)
              RexPrintf((char *) "Button2 pressed. ON");
          }
          else
          { // sw_relais2_onoff(0);
            if (logmodus)
              RexPrintf((char *) "Button2 released. OFF");
          }
          o_2b2 = button_2b2;

          delay(100);
        }
      }
    }
    if ((kellertuertimer + 3000) < millis() && relais2_onoff == 1)
      sw_relais2_onoff(0); // secure of nach 4 Sek
    if (bitRead64(station_config, CONFIG_HAS_BEEPER))
    {
      //    if(relais2_onoff == 1 && digitalRead(buttonx2_1_port) == 0)
      if (relais2_onoff == 1 && o_2b1 == 0 && kellertuertimer < millis()) // check if Oppener is busy an Door is open
      {
        sw_relais2_onoff(0);
        beeper_set(20000, 300);
      }
      //    else if(digitalRead(buttonx2_1_port) == 1)
      else if (o_2b1 == 1)
      {
        if (toggle_beeper(3))
        {
          toggle_beeper(0);
        }
        beeper_set(0, 0);
      }
      beeper_loop();
    }

#elif BUILD_SYS == SYS_TTGO_TDISPLAY
      if (o_2b2 != button_2b2 || o_2b1 != button_2b1)
      {
        // tft.startWrite();
        tft.wakeup();
        tft.setBrightness(100);
        tft.endWrite();
        sleepmode = 3;
        o_2b2 = button_2b2;
        o_2b1 = button_2b1;
        RexPrintf((char *) "Button pressed");
      }
    }
#else
      {

        if (o_2b1 != button_2b1)
        {
          if (button_2b1 && state_2b1 == 0)
          {
            sw_relais1_onoff(1);
            if (logmodus)
              RexPrintf((char *) "Button1 pressed, ON");
            state_2b1 = 1;
          }
          else if (button_2b1 && state_2b1 == 1)
          {
            sw_relais1_onoff(0);
            if (logmodus)
              RexPrintf((char *) "Button1 pressed, OFF");
            state_2b1 = 0;
          }
          //       else { sw_relais1_onoff(0); if(logmodus) RexPrintf((char *) "Button1 released"); }
          o_2b1 = button_2b1;
          //       doubleclicktimer=millis();
          delay(100);
        }
        if (o_2b2 != button_2b2)
        {
          if (button_2b2 && state_2b2 == 0)
          {
            sw_relais2_onoff(1);
            if (logmodus)
              RexPrintf((char *) "Button2 pressed. ON");
            state_2b2 = 1;
          }
          else if (button_2b2 && state_2b2 == 1)
          {
            sw_relais2_onoff(0);
            if (logmodus)
              RexPrintf((char *) "Button2 pressed. OFF");
            state_2b2 = 0;
          }
          //      else { sw_relais2_onoff(0); if(logmodus) RexPrintf((char *) "Button2 released"); }
          o_2b2 = button_2b2;
          //     doubleclicktimer=millis();
          delay(100);
        }
      }
    }
    if (bitRead64(station_config, CONFIG_HAS_BEEPER))
    {
      //    if(relais2_onoff == 1 && digitalRead(buttonx2_1_port) == 0)
      if (relais2_onoff == 1 && o_2b1 == 0)
      {
        sw_relais2_onoff(0);
        beeper_set(20000, 300);
      }
      //    else if(digitalRead(buttonx2_1_port) == 1)
      else if (o_2b1 == 1)
      {
        if (toggle_beeper(3))
        {
          toggle_beeper(0);
        }
        beeper_set(0, 0);
      }
      beeper_loop();
    }

#endif
    /*
      if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON1))
      {
        int button_3b1 = digitalRead(BUTTON1_PIN);
        if(!button_3b1) RexPrintf((char *) "Button1 pressed, ON");
      }
      if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON2))
      {
        int button_3b1 = digitalRead(BUTTON2_PIN);
        if(!button_3b1) RexPrintf((char *) "Button2 pressed, ON");
      }
      if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON3))
      {
        int button_3b1 = digitalRead(BUTTON3_PIN);
        if(!button_3b1) RexPrintf((char *) "Button3 pressed, ON");
      }
      if (bitRead64(ext_station_config, CONFIG_HAS_BUTTON4))
      {
        int button_3b1 = digitalRead(BUTTON4_PIN);
        if(!button_3b1) RexPrintf((char *) "Button4 pressed, ON");
      }
    */
    if (bitRead64(station_config, CONFIG_HAS_3BUTTON))
    {
      int button_3b1 = check_3B1();
      int button_3b2 = check_3B2();
      int button_3b3 = check_3B3();
      if (o_3b1 != button_3b1)
      {
        if (!button_3b1)
        {
          if (logmodus)
            RexPrintf((char *) "Button1 pressed, ON");
          state_3b1 = 1;
          tone(beeper_port, 2000, 2000);
        }
        o_3b1 = button_3b1;
      }
      if (o_3b2 != button_3b2)
      {
        if (!button_3b2)
        {
          if (logmodus)
            RexPrintf((char *) "Button2 pressed. ON");
          state_3b2 = 1;
        }
        o_3b2 = button_3b2;
        noTone(beeper_port);
      }
      if (o_3b3 != button_3b3)
      {
        if (!button_3b3)
        {
          if (logmodus)
            RexPrintf((char *) "Button3 pressed. ON");
          state_3b3 = 1;
        }
        o_3b3 = button_3b3;
      }
    }
    if (sensor_has_changed != 0)
    {
      // if(logmodus) RexPrintfln((char *) "Sensor changed");
      // mqtt_loop();
#if eTFT_DEVICE == ili9341 || BUILD_SYS == SYS_ESP32_TFT2432R || BUILD_SYS == SYS_ESP32_TFT3248R || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32S3_GMT020
      if (BUILD_SYS == SYS_SOLAR || BUILD_SYS == SYS_SOLAR2 || BUILD_SYS == SYS_SOLARPUMPE)
        DesktopTouchBtn(); // redraw_buttons();
      else if (STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_ESP32_TFT3248R || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C)
        DesktopTouchBtn();
#endif
      if (sensor_has_changed > 1)
        mqtt_send(sensor_has_changed);
    }
    // Check for 1Wire timeout
    // if(!mqttcallback_isrunning) mqtt_client_loop();
    if (mqtt_sleep < millis() && use_network)
    {
      if (xx++ < 100)
      {
        // if(!mqttcallback_isrunning)
        mqtt_client_loop(); // temporaer deaktiviert
      }
      else
      {
        mqtt_loop(station_config);
        //         ds1820_discover();   // Search for new 1wire devices
        xx = 0;
        ntp_run();
      }
      // if(bitRead64(ext_station_config,CONFIG_HAS_GAMEPAD)) joyloop();
      // rex_htmlmess("TESTME");
      //    delay(100)
      mqtt_sleep = millis() + mqtt_speed;
      gas_loop = 0;
      sensor_value = 0;
      wifi_retries = 0;
    }

    // call A_WEBSERVER
#if USE_HTTPS == 1
    if (use_network)
      https_loop();
#else
    // if(station_wifi_mode || eth_connected)
    if (use_network)
      http_server->handleClient();
#endif
#if FTP_SERVER == 1
    if (use_network)
      ftp_loop();
#endif
#if BUILD_SYS == SYS_WEBRADIO
    audio_loop();
#endif
#if (HAS_FINGERPRINTREADER)
    if(bitRead64(ext_station_config,CONFIG_HAS_FINGERPRINTREADER))
    {
      fingerloop();
      if(fingerprint_timer + 5000 < millis())
      {
        digitalWrite(FINGER_ACTIVATE,1);
#if (HAS_NEOPIXEL)          
        NEOPIXEL_OFF;
#endif        
      }
    }
#endif    
#if USE_ALEXA == 1    
    if (bitRead64(station_config, CONFIG_HAS_ALEXA)) wemos_loop();
#endif
#if BUILD_SYS == SYS_ETH01
    // eth0loop();
#endif
    if (use_network)
      udp_loop();
    sensor_has_changed = 0;
  }
  yield();
}

#endif