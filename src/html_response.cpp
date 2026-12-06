//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>

#include "rex.h"
// #include "html_preset.h"
//  Event Tabelle
#include "rexevents.h"
#include <LittleFS.h>
// int is_beeping=0;

// Bearbeite Eingabe auf HTML Site
void rex_http_response(int eventid, String sCmd)
{
  // switch GPIO
  char tmp[6];
  int taskid;
  char istring[sCmd.length() + 1];
  _rtask *rtemp;

  if (logmodus)
    RexPrintf((char *) "\r EVENTID %d - Parameter %s  Länge %d\n", eventid, sCmd.c_str(), sCmd.length());
  tmp[0] = sCmd[0];
  tmp[1] = sCmd[1];
  tmp[2] = sCmd[2];
  tmp[3] = 0;
  // eventid = atoi(tmp);
  int z = 0;
  if (eventid >= TASK_SET_START_TIME && eventid < TASK_SET_START_TIME + 20) // Task fields
  {
    tmp[0] = sCmd[3];
    tmp[1] = sCmd[4];
    tmp[2] = sCmd[5];
    tmp[3] = 0;
    /*while(z < 5)
    {
      if( sCmd[z+3] >=48 && sCmd[z+3] <=57)
      {
        tmp[z] = sCmd[z+3]; tmp[z+1] = 0;
        z++;
      }
      else z=5;
    }*/
    taskid = atoi(tmp);
    rtemp = find_taskid(taskid);
    if (rtemp == NULL)
    {
      rtemp = &task_list;
      taskid = 0;
    }
    strcpy(istring, &sCmd[6]);
    //   if(logmodus) RexPrintf((char *) "\r TASKID set to %s \n", tmp);
  }
  else
    strcpy(istring, &sCmd[0]);
  // if(logmodus) RexPrintf((char *) "WEB Empfang NEU : %s\n", &sCmd[0]);
  if (eventid >= HW_PORT_0 && eventid <= HW_PORT_99)
  {

    int loc_x = eventid - HW_PORT_0;
    RexPrintf((char *) "\r LOC_X set to %d \n", loc_x);
    if (selected_port != 255)
    {
      if (bitRead(hw_mcu[loc_x].pin_status, PS_ON))
      {
        bitClear(hw_mcu[loc_x].pin_status, PS_ON);
        digitalWrite(loc_x, LOW);
      }
      else
      {
        bitSet(hw_mcu[loc_x].pin_status, PS_ON);
        digitalWrite(loc_x, HIGH);
      }
    }
    selected_port = loc_x;
  }
// ADC Fields
#if ACTIVE_ADCS > 1
  if (eventid >= M_VBATT_MIN && eventid <= M_AUSE_MAX)
  {
    int loc_x = eventid - M_VBATT_MIN;
    RexPrintf((char *) "\r LOC_X set to %d \n", loc_x);
    adc_delimiter[loc_x] = sCmd.toFloat();
  }
  else if (eventid >= ADC0_CALIBRATE && eventid <= ADC7_CALIBRATE)
  {
    int loc_x = eventid - ADC0_CALIBRATE;
    RexPrintf((char *) "\r LOC_X set to %d \n", loc_x);
    analog_calibrate[loc_x] = sCmd.toFloat();
  }
  else if (eventid >= ADC0_MULTI && eventid <= ADC7_MULTI)
  {
    int loc_x = eventid - ADC0_MULTI;
    RexPrintf((char *) "\r LOC_X set to %d \n", loc_x);
    analog_multi[loc_x] = sCmd.toFloat();
  }
#endif
  if (eventid >= HW_CONFIG_HAS_1WIRE && eventid <= HW_CONFIG_HAS_MAX) // HWCONFIG
  {
    int bitti = eventid - HW_CONFIG_HAS_1WIRE;
    //      RexPrintf((char *) "\r Station Config Bit %d Set\n", bitti);
    if (bitRead(station_config, bitti))
      bitClear64(station_config, bitti);
    else
      bitSet64(station_config, bitti);
  }
  else if (eventid > HW_CONFIG_HAS_MAX && eventid < HW_CONFIG_HAS_1WIRE + 100) // HWCONFIG2
  {
    int bitti = eventid - (HW_CONFIG_HAS_MAX + 1);
    //      RexPrintf((char *) "\r Station Config Bit %d Set\n", bitti);
    if (bitRead(ext_station_config, bitti))
      bitClear64(ext_station_config, bitti);
    else
      bitSet64(ext_station_config, bitti);
  }
#if USE_HWCONFIG == 1
  else if (eventid >= HW_PORT_SET_INPUT_PORT && eventid <= (HW_PORT_SET_INPUT_PORT + 100))
  {
    if (selected_port != 255)
      switch (eventid)
      {

      case HW_PORT_SET_OUTPUT_PORT:
        if (bitRead(hw_mcu[selected_port].pin_status, PS_IN))
          bitClear(hw_mcu[selected_port].pin_status, PS_IN);
        else
          bitSet(hw_mcu[selected_port].pin_status, PS_IN);
        break;

      case HW_PORT_SET_INPUT_PORT:
        if (bitRead(hw_mcu[selected_port].pin_status, PS_IN))
          bitClear(hw_mcu[selected_port].pin_status, PS_IN);
        else
          bitSet(hw_mcu[selected_port].pin_status, PS_IN);
        break;

      case HW_PORT_SET_PWM_PORT:
        if (bitRead(hw_mcu[selected_port].pin_status, PS_IN))
          bitClear(hw_mcu[selected_port].pin_status, PS_IN);
        if (bitRead(hw_mcu[selected_port].pin_status, PS_PWM))
          bitClear(hw_mcu[selected_port].pin_status, PS_PWM);
        else
          bitSet(hw_mcu[selected_port].pin_status, PS_PWM);
        break;

      case HW_PORT_SET_PWM_PORT_VALUE:
        digitalWrite(selected_port, atoi(&sCmd[0]));
        break;

      case HW_PORT_SET_PORT_DESCR:
        hw_set_descr(selected_port, sCmd);
        break;
      default:
        break;
      }
  }

  else if (eventid >= 1000 && eventid < DUMMY_HW_SET_END)
  {
    int wert = sCmd.toInt();
    //       RexPrintf((char *) "Port Config %d Port %d",eventid,wert);
    hw_mcu[wert].assigend_pin = eventid;
    switch (eventid)
    {
    case HW_CONFIG_SET_RELAIS1_1_DEFAULT_PORT:
      relais1_port = wert;
      break;
    case HW_CONFIG_SET_RELAIS1_2_DEFAULT_PORT:
      relais2_port = wert;
      break;
    case HW_CONFIG_SET_RELAIS2_1_DEFAULT_PORT:
      relais3_port = wert;
      break;
    case HW_CONFIG_SET_RELAIS2_2_DEFAULT_PORT:
      relais4_port = wert;
      break;
    case HW_CONFIG_SET_SWITCH_DEFAULT_PORT:
      switch_port = wert;
      break;
    case HW_CONFIG_SET_IRF520_PORT:
      irf520_port = wert;
      break;
    case HW_CONFIG_SET_BEEPER_DEFAULT_PORT:
      beeper_port = wert;
      break;

    case HW_CONFIG_SET_OLED_I2C_SDA:
      oled_sda = wert;
      break;
    case HW_CONFIG_SET_OLED_I2C_SCL:
      oled_scl = wert;
      break;
    case HW_CONFIG_SET_2BUTTON_B1:
      buttonx2_1_port = wert;
      break;
    case HW_CONFIG_SET_2BUTTON_B2:
      buttonx2_2_port = wert;
      break;
    case HW_CONFIG_SET_TFT_DEFAULT_MOSI:
      tft_mosi = wert;
      break;
    case HW_CONFIG_SET_TFT_DEFAULT_MISO:
      tft_miso = wert;
      break;
    case HW_CONFIG_SET_TOUCH_CS:
      touch_cs = wert;
      break;
    case HW_CONFIG_SET_TOUCH_IRQ:
      touch_irq = wert;
      break;
    case HW_CONFIG_SET_TFT_DEFAULT_SCLK:
      tft_sclk = wert;
      break;
    case HW_CONFIG_SET_TFT_DEFAULT_CS:
      tft_cs = wert;
      break;
    case HW_CONFIG_SET_TFT_DEFAULT_DC:
      tft_dc = wert;
      break;
    case HW_CONFIG_SET_TFT_DEFAULT_RST:
      tft_rst = wert;
      break;
    case HW_CONFIG_SET_OLED_ADDRESS:
      oled_addr = wert;
      break;
    case HW_CONFIG_SET_PIR_DEFAULT_PORT:
      pir_port = wert;
      break;
    case HW_CONFIG_SET_1WIRE_DEFAULT_PORT:
      onewire_port = wert;
      break;
    case HW_CONFIG_SET_SD_DEFAULT_MOSI:
      sd_mosi = wert;
      break;
    case HW_CONFIG_SET_SD_DEFAULT_MISO:
      sd_miso = wert;
      break;
    case HW_CONFIG_SET_SD_DEFAULT_SCLK:
      sd_sclk = wert;
      break;
    case HW_CONFIG_SET_SD_DEFAULT_CS:
      sd_cs = wert;
      break;
//#if (HAS_NEOPIXEL)      
    case HW_CONFIG_SET_RGBLED1_VALUE:
      rgb_r=wert;
      if(bitRead64(ext_station_config,CONFIG_USE_NEOPIXEL)) NEOPIXEL_XXX(rgb_r,rgb_g,rgb_b);
      else analogWrite(rgbled_port1, wert);
      break;
    case HW_CONFIG_SET_RGBLED2_VALUE:
      rgb_b=wert;    
      if(bitRead64(ext_station_config,CONFIG_USE_NEOPIXEL)) NEOPIXEL_XXX(rgb_r,rgb_g,rgb_b);    
      else analogWrite(rgbled_port2, wert);
      break;
    case HW_CONFIG_SET_RGBLED3_VALUE:
      rgb_g=wert;    
      if(bitRead64(ext_station_config,CONFIG_USE_NEOPIXEL)) NEOPIXEL_XXX(rgb_r,rgb_g,rgb_b);        
      else analogWrite(rgbled_port3, wert);
      break;
//#endif      
    case HW_CONFIG_SET_NRF_CE:
      nrf_ce = wert;
      break;
    case HW_CONFIG_SET_NRF_CS:
      nrf_cs = wert;
      break;
    default:
      break;
    }
  }
#endif
#if (defined MAX_PORTEXPANDER)
  else if (eventid >= HW_KC868_A16_D1P0_ON && eventid <= HW_KC868_A16_D2P7_OFF) // Input Pins
  {
    int yy1 = (eventid - HW_KC868_A16_D1P0_ON) / 8;
    int xx1 = eventid - (HW_KC868_A16_D1P0_ON + (yy1 * 8));
    RexPrintf((char *) "\rPortexpander %d YY1 %d xx1 %d", eventid, yy1, xx1);
    if (bitRead(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON))
    {
      RexPrintf((char *) "\rPortexpander IS SET OFF %d ", eventid);
      bitClear(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON);
      portexp_set(yy1, xx1, LOW);
    }
    else
    {
      bitSet(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON);

      portexp_set(yy1, xx1, HIGH);
      RexPrintf((char *) "\rPortexpander IS SET ON %d ", eventid);
    }
  }
  else if (eventid >= HW_KC868_A16_D3P0_ON && eventid <= HW_KC868_A16_D3P7_ON) // Output Pins
  {
#if BUILD_SYS == SYS_KC868_A16
    int yy1 = 2;
#else
    int yy1 = 1;
#endif
    int xx1 = eventid - HW_KC868_A16_D3P0_ON;
    // RexPrintf((char *) "\rPortexpander %d YY1 %d xx1 %d",eventid,yy1,xx1);
    portexp_set(yy1, xx1, HIGH);
    bitSet(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON);
    // RexPrintf((char *) "\rPort is set ON",eventid);
  }
  else if (eventid >= HW_KC868_A16_D3P0_OFF && eventid <= HW_KC868_A16_D3P7_OFF) // Output Pins
  {
#if BUILD_SYS == SYS_KC868_A16
    int yy1 = 2;
#else
    int yy1 = 1;
#endif
    int xx1 = eventid - HW_KC868_A16_D3P0_OFF;
    // RexPrintf((char *) "\rPort is set off",eventid);
    portexp_set(yy1, xx1, LOW);
    bitClear(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON);
  }
  else if (eventid >= HW_KC868_A16_D4P0_ON && eventid <= HW_KC868_A16_D4P7_ON) // Output Pins
  {
    int yy1 = 3;
    int xx1 = eventid - HW_KC868_A16_D4P0_ON;
    // RexPrintf((char *) "\rPortexpander %d YY1 %d xx1 %d",eventid,yy1,xx1);
    portexp_set(yy1, xx1, HIGH);
    bitSet(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON);
    // RexPrintf((char *) "\rPort is set ON",eventid);
  }
  else if (eventid >= HW_KC868_A16_D4P0_OFF && eventid <= HW_KC868_A16_D4P7_OFF) // Output Pins
  {
    int yy1 = 3;
    int xx1 = eventid - HW_KC868_A16_D4P0_OFF;
    // RexPrintf((char *) "\rPort is set off",eventid);
    portexp_set(yy1, xx1, LOW);
    bitClear(expanderports[yy1].ports[xx1].pin_status, PS_STATE_IS_ON);
  }
#endif
#if HAS_ADMINPAGES == 1
  else if (eventid >= HW_ADMIN_PAGES && eventid < HW_ADMIN_PAGES + 100) // HTML ADMIN PAGES
  {
    admin_event(eventid - HW_ADMIN_PAGES);
  }
  else if (eventid >= HW_ADMIN_PG_ACTION && eventid < HW_ADMIN_PG_ACTION + 100) // HTML ADMIN PAGES EDIT BUTTON
  {
    admin_setaction(eventid - HW_ADMIN_PG_ACTION, &istring[0]);
  }
  else if (eventid >= HW_ADMIN_PG_NAME && eventid < HW_ADMIN_PG_NAME + 100) // HTML ADMIN PAGES EDIT BUTTON
  {
    admin_setname(eventid - HW_ADMIN_PG_NAME, &istring[0]);
  }
  else if (eventid == HW_ADMIN_PG_EDIT) // HTML ADMIN PAGES EDIT enable BUTTON
  {
    if (admin_editmode)
      admin_editmode = 0;
    else
      admin_editmode = 1;
  }
#endif
  else if (eventid >= HW_REMSTAT_CONTROL && eventid < HW_REMSTAT_CONTROL + 100) // HTML ADMIN PAGES EDIT enable BUTTON
  {
    remstat_subpage = eventid - HW_REMSTAT_CONTROL;
  }
  else if (eventid >= HW_REMSTAT_DEVICE && eventid < HW_REMSTAT_DEVICE_END) // REMSTAT CONTROL DEVICE
  {
    remstat_control(eventid);
  }
#if HAS_IR == 1 || FILEBROWSER == 1
  else if (eventid >= FILE_LIST_MENU_FILTER && eventid < FILE_LIST_MENU_END) // REMSTAT CONTROL DEVICE
  {
    if (eventid == FILE_LIST_MENU_FILTER)
    {
      RexPrintf((char *) "\n Set Filefilter auf %s", file_filter);
      strcpy(file_filter, &istring[0]);
    }
    else if (eventid == FILE_LIST_IRLOAD)
    {
      // load IR Settings file
      filelist_select(eventid, 0);
    }
    else if (eventid == FILE_LIST_BGLOAD)
    {
      // load Background file
      filelist_select(eventid, 1);
    }
    else if (eventid == FILE_LIST_REFRESH)
    {
      // load IR Settings fi
#if defined ARDUINO_ARCH_ESP32 && BUILD_SYS != SYS_WEBRADIO && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eC3OLED && eTFT_DEVICE != eJC4880
      load_filelist();
#endif
      // listDir(ACTIVE_DISK, "/",file_filter,0);

      //    listDir(SD, "/", 0);
    }
    else
    {
      file_event = eventid;
    }
  }
  else if (eventid >= IR_BUTTONS && eventid < IR_BUTTONS_END) // REMSTAT CONTROL DEVICE
  {
#if HAS_IR == 1
    ir_buttons_event(eventid);
#endif
  }
#endif
#if BUILD_SYS == SYS_SOLAR || STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_SOLAR2 || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4848C || BUILD_SYS == SYS_WEBRADIO
  else if (eventid >= HW_TOUCH_BUTTONS && eventid < HW_TOUCH_BUTTONS_END) // TOUCHBUTTON CONTROL DEVICE
  {
    // touchbtn_control(eventid,&istring[0]);
  }
#endif
  else
    switch (eventid)
    {
#if HAS_GAME == 1
//      case GAME_BUTTON: { games_setup(); while(!game_loop()); } break;
#endif
    //   case IR_PROGRAMMIUNG: myIR.ircode=atoi(&istring[0]); break;
#if HAS_IR == 1
    case IR_PROGRAMMIUNG:
      if (ir_event != 0)
        ir_programm(ir_event);
      else
        ir_programm();
      break;
    case IR_BUTTONS_RENAME:
      ir_button_rename(eventid, &istring[0]);
      break;
    case IR_BUTTONS_SAVE:
      save_IR();
      break;
#endif
    case SET_SSID:
      strcpy(ssid, &istring[0]);
      break;
    case SET_PASS:
      strcpy(password, &istring[0]);
      break;
    case SYS_SET_MACHINE:
      machine = &istring[0];
      break;
    case SYS_SET_RAUM:
      strcpy(raum, &istring[0]);
      break;
    case SYS_TIMESERVER:
      strcpy(time_server, &istring[0]);
      break;
    case VENTIL1MINUS:
      ventil_set(ventil_stand - 1);
      break;
    case VENTIL1PLUS:
      ventil_set(ventil_stand + 1);
      break;
    case VENTIL1AUS:
      force_close_ventil();
      break;
    case VENTIL1VOLL:
      ventil_set(8);
      break;
    case VENTIL1KALI:
      ventil_stand = 255;
      break;
    case SYS_LANIP:
      myIP.fromString(istring);
      if (myIP[0] == 0)
        bitSet(ext_station_config, CONFIG_LAN_DHCP);
      break;
    case SYS_LANNETMASK:
      mySN.fromString(&istring[0]);
      break;
    case SYS_LANGW:
      myGW.fromString(&istring[0]);
      break;
    case SYS_LANDNS:
      myDNS.fromString(&istring[0]);
      break;
    case SYS_SAVEALL_AND_REBOOT:
      saveConfig();
      saveHW(); // now break , NEUSTART follows
    case NEUSTART:
    {
      restart();
    }
    break;
    case SYS_SAVECONFIG:
      saveConfig();
      break;
    case SYS_SAVEHW:
      saveHW();
      break;
    case SYS_REMOVEHW:
      removeHW();
      break;
    case SYS_REMOVECONFIG:
      removeConfig();
      break;
    case FORCECLOSE:
      force_close_ventil();
      break;
    case SYS_SET2HTTP:
      bitClear64(ext_station_config, CONFIG_USE_HTTPS);
      saveHW();
      break;
    case SYS_SET2HTTPS:
      bitSet64(ext_station_config, CONFIG_USE_HTTPS);
      saveHW();
      break;
    case SYS_BEEPER:
      beeper_set(20000, 200);
      RexPrintf((char *) "Beeper SET\n");
      break;
#if (HAS_FINGERPRINTREADER)
    case SYS_FINGER_ID:
      z=sCmd.toInt();
      if(z > 0 && z < DBCNT) fingerprint_id=z;
      break;

    case SYS_FINGER_NAME:
      if(fingerprint_id < DBCNT && fingerprint_id >0) strcpy(FingerDB[fingerprint_id-1].name,sCmd.c_str());
      break;
      
    case SYS_FINGER_CREATENEW:
      getnewfinger(fingerprint_id);
      break;
#endif
      
    case SYS_NRF_ADDR:
      nrf_addr = sCmd.toInt();
      break;
#if (USE_LTE)   
      case SYS_TUER_PASS:
      if (sCmd.equals(TUEROEFFNER_PASS))
        sw_relais2_onoff(1);
      kellertuerstatus = 0;
      break;
    case SYS_PREP_TUER_PASS:
      kellertuerstatus = 1;
      break;
    case SYS_LTE_NUMBER:
      strcpy(lte_nummer, sCmd.c_str());
      break;
   
    case SYS_LTE_TEXT:
      lte_sms_text = sCmd;
      sms_send(lte_nummer, lte_sms_text);
      break;
    case SYS_LTE_SEND:
      sms_send(lte_nummer, lte_sms_text);
      break;
#endif
#if (USE_SQL)
    case SYS_SETSQLDATABASE:
      strcpy(default_database, sCmd.c_str());
      break;
    case SYS_SQLSERVERIP:
      sqlserverIP.fromString(sCmd);
      break;
    case SYS_SQLPASSWORD:
      strcpy(sqlpassword, sCmd.c_str());
      break;
    case SYS_SQLUSER:
      strcpy(sqluser, sCmd.c_str());
      break;
    case SYS_SQLPORT:
      sqlport = sCmd.toInt();
      break;
#endif
#if ACTIVE_ADCS > 1
    case ADC_SAVE_CONFIG:
    {
      save_ads_config();
    }
    break;
    case ADC_LOAD_CONFIG:
    {
      load_ads_config();
    }
    break;
    case ADC_RAW_DATAMODE:
    {
      if (adc_data_mode == 1)
        adc_data_mode = 0;
      else
        adc_data_mode = 1;
    }
    break;
#endif
#if BUILD_SYS == SYS_WEBRADIO || BUILD_SYS == SYS_P4_DEV  || BUILD_SYS == SYS_ESP32p4MipiLCD
    // WEBRADIO
    case EVT_WEBRADIO_INPUTSOURCE:
      audio_switch_source();
      break;
    case EVT_WEBRADIO_SENDERWAHL: // same as next
    case EVT_WEBRADIO_NEXT:
      audio_onoffA();
      break;
    case EVT_WEBRADIO_STOP:
      audio_onoff();
      break;
    case EVT_WEBRADIO_VOLPLUS:
      audio_PA_vol_plus();
      break;
    case EVT_WEBRADIO_VOLMINUS:
      audio_PA_vol_minus();
      break;
    case EVT_WEBRADIO_URL:
      webradio_seturl((char *)sCmd.c_str());
      break;
#endif
#if (BUILD_SYS == SYS_SOLAR || STATIONTYP == ESP32_2432S028 || BUILD_SYS == SYS_SOLAR2 || BUILD_SYS == SYS_ESP32_TFT8048C || BUILD_SYS == SYS_ESP32_TFT4880C || BUILD_SYS == SYS_ESP32_TFT4848C || BUILD_SYS == SYS_WEBRADIO) && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eC3OLED

    case HW_TOUCH_BUTTONS_ADD:
      DesktopAddTouchBtn();
      break;
    case HW_TOUCH_BUTTONS_SAVE:
      DesktopSaveTouchBtn();
      break;
    case HW_TOUCH_BUTTONS_LOAD:
      DesktopLoadTouchBtn();
      break;
    case HW_TOUCH_BUTTONS_DEL:
      DesktopDelTouchBtn();
      break;
    case HW_TOUCH_BUTTONS_STORE:
      DesktopStoreBtn();
      break;
    case HW_TOUCH_BUTTONS_LIST:
      RexPrintf((char *) "\n TOUCHBUTTON %s", istring);
      break;

#endif
#if defined ARDUINO_ARCH_ESP32 && BUILD_SYS != SYS_WEBRADIO && eTFT_DEVICE != eSSD1306 && eTFT_DEVICE != eI2C_REMOTE_TFT && eTFT_DEVICE != NODISPLAY && eTFT_DEVICE != eC3OLED && eTFT_DEVICE != eJC4880
    case HW_SET_VIDEOCAM:
      play_httpvideo();
      break;
#endif
    case HW_SET_ACTIVE_DISK_HTTP:
      filemode = REXO_FS_HTTP;
      RexPrintf((char *) "\nHTTP als DISK\n");
      break;
#if HAS_SD == 1
    //  case HW_SET_ACTIVE_DISK_SD: filemode=REXO_FS_SD; ACTIVE_DISK=SD; RexPrintf((char *) "\nSD als DISK\n"); break;
#endif
    case HW_SET_ACTIVE_DISK_LittleFS:
      filemode = REXO_FS_LittleFS;
      ACTIVE_DISK = LittleFS;
      RexPrintf((char *) "\nLittleFS als DISK\n");
      break;

    case HW_REMSTAT_DEL_STATION:
      Remstat_DelStation();
      break;
    case HW_REMSTAT_STATION_CONFIG:
      html_config();
      break;

    case M_STELL_MAX:
    {
      stellmotor_temp_aus = sCmd.toFloat();
    }
      saveConfig();
      break;
    case M_STELL_MIN:
      stellmotor_temp_an = sCmd.toFloat();
      break;
    case M_STELL_NIGHT_MAX:
      stellmotor_night_temp_aus = sCmd.toFloat();
      saveConfig();
      break;
    case M_STELL_NIGHT_MIN:
      stellmotor_night_temp_an = sCmd.toFloat();
      saveConfig();
      break;
    case M_STELL_NIGHT_TIME:
      stellmotor_night_time(&sCmd[0]);
      saveConfig();
      break;
    case M_STELL_DAY_TIME:
      stellmotor_day_time(&sCmd[0]);
      saveConfig();
      break;
    case SWITCH_INVERT_ON:
      switch_inverted = 1;
      break;
    case SWITCH_INVERT_OFF:
      switch_inverted = 0;
      break;
    case HW_SET_SWITCH1_PORT:
      switch1_port = sCmd.toInt();
      break;
    case HW_SET_SWITCH2_PORT:
      switch2_port = sCmd.toInt();
      break;
    case MOTORTOGGLE:
    {
      if (motor_toggle == 1)
        motor_toggle = 0;
      else
        motor_toggle = 1;
      check_motor_toogle();
    }
    break;

    case SET_THERMY_TEMP:
    {
      int newtemp = atoi(&istring[0]);
      set_temp(newtemp);
      cur_temp_set = newtemp;
    }
    break;

    case SET_FROST_EIN:
    {
      temp_on = atof(&istring[0]);
    }
    break;

    case SET_FROST_AUS:
    {
      temp_off = atof(&istring[0]);
    }
    break;
    case EINGABEFELD:
      break;
    case CURDIFF:
    { // adjust motor
      long new_diff = atol(&istring[0]);
      if (new_diff > 0)
        cur_diff = new_diff;
      else
        cur_diff = 10;
    }
    break;

  /*   case EINGABEFELD: {     /// New TDIFF VAlue
         if(logmodus) RexPrintf(istring);
       }
       break;
    */
#if USE_MHZ433 == 1
    case SWITCHOFF:
    case SWITCHON:
    {
      int swno = atoi(&istring[9]);
      rex_switchON(swno);
      sensor_has_changed = CONFIG_HAS_433;
    }
    break;
#endif

    case PIRDELAY:
    {
      /// New PIR  VAlue
      int swno = atoi(istring);
      pir_delay = swno * 1000;
      RexPrintf((char *) "PI DELAY Set %s : %d - %d", istring, swno, pir_delay);
    }
    break;

    case RELAIS1_ON:
    {
      sw_relais1_onoff(1);
      sensor_has_changed = 1;
      relais1_man_set = CONFIG_HAS_RELAIS1_1;
      //       if(logmodus) RexPrintf((char *) "RELAIS ON\n");
    }
    break;
    case RELAIS2_ON:
    {
      sw_relais2_onoff(1);
      sensor_has_changed = CONFIG_HAS_RELAIS1_2;
      relais2_man_set = 1;
      // if(logmodus) RexPrintf((char *) "RELAI2 ON\n");
    }
    break;
    case RELAIS1_OFF:
    {
      sw_relais1_onoff(0);
      sensor_has_changed = CONFIG_HAS_RELAIS1_1;
      relais1_man_set = 2;
    }
    break;
    case RELAIS2_OFF:
    {
      sw_relais2_onoff(0);
      sensor_has_changed = CONFIG_HAS_RELAIS1_2;
      relais2_man_set = 2;
    }
    break;
    case RELAIS3_ON:
    {
      sw_relais3_onoff(1);
      sensor_has_changed = CONFIG_HAS_RELAIS2_1;
      relais3_man_set = 1;
      //        if(logmodus) RexPrintf((char *) "RELAIS3 ON\n");
    }
    break;
    case RELAIS4_ON:
    {
      sw_relais4_onoff(1);
      sensor_has_changed = CONFIG_HAS_RELAIS2_2;
      relais4_man_set = 1;
      if (logmodus)
        RexPrintf((char *) "RELAIS 4 ON\n");
    }
    break;
    case RELAIS3_OFF:
    {
      sw_relais3_onoff(0);
      sensor_has_changed = CONFIG_HAS_RELAIS2_1;
      relais3_man_set = 2;
    }
    break;
    case RELAIS4_OFF:
    {
      sw_relais4_onoff(0);
      sensor_has_changed = CONFIG_HAS_RELAIS2_2;
      relais4_man_set = 2;
    }
    break;
    case PIRx3_OFF:
    {
      if (relais1_man_set)
      {
        relais1_man_set = 0;
      }
      else
        relais1_man_set = 2;
    }
    break;
    case HTML:
      load_html = 1;
      break;
    case STOPALARM:
    {
      if (alarm_isoff)
        alarm_isoff = 0;
      else
      {
        alarm_isoff = 1;
        noTone(beeper_port);
      }
    }
    break;

      //    case SYS_SHOWINFO: sys_info(); break;

    case MQTTSERVER:
      sprintf(mqtt_server, &istring[11]);
      break;
#if USE_MHZ433 == 1
    case SYS_SEND:
      mySwitch.switchOn(istring[5], istring[6] - 48, istring[7] - 48), istring[8] - 48;
      break;
#endif
    case SYS_EXTERN_TEMP:
    {
      //        sprintf(mqtt_extern_sensor, &istring[11]);
      if (strlen(istring))
        sprintf(mqtt_extern_sensor, istring);
      else
        sprintf(mqtt_extern_sensor, "-");
      RexPrintf((char *) "ISTRING : %s", istring);
      // #ifdef VERBOSE
      if (logmodus)
        RexPrintf((char *) "Set EXTERN_TEMP to : %s", mqtt_extern_sensor);
      // #endif
    }
    break;
    case SYS_INTERN_TEMP:
    {
      //        sprintf(mqtt_extern_sensor, &istring[11]);
      if (strlen(istring))
        strcpy(mqtt_intern_sensor, istring);
      else
        sprintf(mqtt_intern_sensor, "-");
      RexPrintf((char *) "ISTRING : %s", istring);
      // #ifdef VERBOSE
      if (logmodus)
        RexPrintf((char *) "Set INTERN_TEMP to : %s", mqtt_intern_sensor);
      // #endif
    }
    break;

    case SYS_TEMP:
    {
      redbluetemp = atoi(&istring[5]);
#ifdef VERBOSE
//        if(logmodus) RexPrintf((char *) "Red Blue Temp set to %d", redbluetemp);
#endif
      sensor_has_changed = CONFIG_HAS_1WIRE;
    }
    break;
    case SYS_ADC_SLEEP:
    {
      adc_sleep = atoi(istring);
#ifdef VERBOSE
//        if(logmodus) RexPrintf((char *) "ADC I2C Client Intervall set to %d sec", adc_sleep);
#endif
      // sensor_has_changed = 1;
    }
    break;

    case SYS_MQTT_SLEEP:
    {
      mqtt_speed = atoi(istring);
      // sensor_has_changed = 1;
    }
    break;
    case SYS_BRIGHTNESS:
    {
      tft_brightness = atoi(istring);
      //     tft_helligkeit(tft_brightness);
      //     sensor_has_changed = 1;
    }
    break;
    case SYS_HTTP_REFRESH:
    {
      http_refresh = atoi(istring);
#ifdef VERBOSE
    //      if(logmodus) RexPrintf((char *) "HTTP Client Browser Refresh Intervall set to %d sec", http_refresh);
#endif
      //  sensor_has_changed = 1;
    }
    break;

    case SYS_MQTTSERVER:
    {
      strncpy(mqtt_server, istring, 16);
    }
    break;

    case SYS_TIME_OFFSET:
    {
      time_offset = atoi(istring);
      settimeoffset(time_offset);
    }
    break;

    case HW_SET_TOUCH_INVERT:
    {
      touch_inverted = atoi(istring);
    }
    break;

    case HW_SET_TFT_ROTATION:
    {
      int data = atoi(istring);
      if (data > 7 || data < 0)
        data = HW_SET_TFT_ROTATE0;
      tft_rotation = data;
    }
    break;
#if USE_ALEXA == 1
    case SYS_ALEXA_DEV1:
    {
      alexa_dev1 = istring;
#ifdef VERBOSE
//       if(logmodus) RexPrintf((char *) "ALEXA_DEV1 set to %s", alexa_dev1.c_str());
#endif
    }
    break;
#endif
    case SYS_CAM1_IP:
      cam1_ip.fromString(istring);
      break;

    case SYS_CAM2_IP:
      cam2_ip.fromString(istring);
      break;

    case SYS_SMTP_HOST:
      smtp_host = istring;
      break;

    case SYS_SENDER_EMAIL:
      sender_email = istring;
      break;
    case SYS_SENDER_PASS:
      sender_pass = istring;
      break;
    case SYS_RECEIVER_EMAIL:
      receiver_email = istring;
      break;
    case SYS_SAVE_EMAIL_CONFIG:
      saveEmail();
      break;
    case SYS_I2CTIMER:
      i2ctimer_clock = atoi(istring);
      break;
    case SYS_MAIL_TOGGLE:
      if (email_is_active)
        email_is_active = 0;
      else
        email_is_active = 1;
      break;
#if NO_EMAIL == 0
    case SYS_TESTMAIL:
      send_emailconfig();
      break;
#endif
    case SYS_REMOVE_EMAIL_CONFIG:
      break;

#if USE_ALEXA == 1
    case SYS_ALEXA_DEV2:
    {
      alexa_dev2 = istring;
    }
    break;
    case SYS_ALEXA_DEV3:
    {
      alexa_dev3 = istring;
    }
    break;
    case SYS_ALEXA_DEV4:
    {
      alexa_dev4 = istring;
    }
    break;
#endif

    case SYS_VOLTAGE24_ON:
      voltage24_on = atof(istring);
      break;
    case SYS_VOLTAGE24_OFF:
      voltage24_off = atof(istring);
      break;
    case ADC0_CALIBRATE:
      analog_calibrate[0] = atof(istring);
      break;
    case ADC0_MULTI:
      analog_multi[0] = atof(istring);
      break;
    case ADC1_CALIBRATE:
      analog_calibrate[0] = atof(istring);
      break;
    case ADC1_MULTI:
      analog_multi[0] = atof(istring);
      break;
    case ADC2_CALIBRATE:
      analog_calibrate[0] = atof(istring);
      break;
    case ADC2_MULTI:
      analog_multi[0] = atof(istring);
      break;
    case ADC3_CALIBRATE:
      analog_calibrate[0] = atof(istring);
      break;
    case ADC3_MULTI:
      analog_multi[0] = atof(istring);
      break;
    case ADC4_CALIBRATE:
      analog_calibrate[0] = atof(istring);
      break;
    case ADC4_MULTI:
      analog_multi[0] = atof(istring);
      break;
    case ADC5_CALIBRATE:
      analog_calibrate[0] = atof(istring);
      break;
    case ADC5_MULTI:
      analog_multi[0] = atof(istring);
      break;
    case ADC6_CALIBRATE:
      analog_calibrate[0] = atof(istring);
      break;
    case ADC6_MULTI:
      analog_multi[0] = atof(istring);
      break;
    case ADC7_CALIBRATE:
      analog_calibrate[0] = atof(istring);
      break;
    case ADC7_MULTI:
      analog_multi[0] = atof(istring);
      break;

    case VENTIL1_:
    {
      int setvalue = atoi(&istring[8]);
      ventil_set((int)setvalue);
    }
    break;
#if (USE_SERVO)    
    case SERVOPLUS:
      open_window(servopos - 1);
      break;
    case SERVOMINUS:
      open_window(servopos + 1);
      break;
    case SERVOZU:
      open_window(servo_max);
      break;
    case SERVOAUF:
      open_window(servo_min);
      break;
    case SERVOMID1:
      open_window(CONFIG_SERVO_MID1);
      break;
    case SERVOMID2:
      open_window(CONFIG_SERVO_MID2);
      break;
#endif
    case STEPPERPLUS:
      turn_once(1);
      break;
    case STEPPERMINUS:
      turn_once(-1);
      break;
    case STEPPERZU:
      turn_once(-100);
      break;
    case STEPPERAUF:
      turn_once(100);
      break;
    case STEPPER_15DEG:
      turn_degrees(15);
      break;
    case STEPPER_MINUS15DEG:
      turn_degrees(-15);
      break;
    case IRF520_OFF:
      irfpos = IRF_OFF_V;
      analogWrite(irf520_port, irfpos);
      break;
    case IRF520_ON:
      irfpos = IRF_ON_V;
      analogWrite(irf520_port, irfpos);
      break;
    case IRF520_MIN:
      irfpos = 100;
      analogWrite(irf520_port, irfpos);
      break;
    case IRF520_MID:
      irfpos = 50;
      analogWrite(irf520_port, irfpos);
      break;
    case IRF520_SET:
      irfpos = atoi(istring);
      analogWrite(irf520_port, irfpos);
      break;
    case TASK_SET_START_TIME:
      RexPrintf(istring);
      task_set_starttime(rtemp, istring);
      break;
    case TASK_SET_END_TIME:
      RexPrintf(istring);
      task_set_endtime(rtemp, istring);
      break;
    case TASK_SET_TARGET:
      RexPrintf(istring);
      task_set_target(rtemp, istring);
      break;
    case TASK_SET_ACTION:
      RexPrintf(istring);
      task_set_action(rtemp, istring);
      break;
    case TASK_SET_TRIGGER:
      RexPrintf(istring);
      task_set_trigger(rtemp, istring);
      break;
    case TASK_SET_VALUE:
      RexPrintf(istring);
      task_set_value(rtemp, istring);
      break;
    case TASK_ADD_TASK:
      new_task(rtemp, atoi(istring));
      break;
    case TASK_DELETE_TASK:
      delete_task(taskid);
      break;
    case TASK_SAVE_TASKS:
      saveTasks();
      break;
    case TASK_REMOVE_TASKS:
      removeTaskFile();
      break;
    case TASK_SET_RUNFLAGS_PAUSED:
      bitSet(rtemp->run_flag, TASK_IS_PAUSED);
      break;
    case TASK_SET_RUNFLAGS_AKTIV:
      bitClear(rtemp->run_flag, TASK_IS_PAUSED);
      break;
    case TASK_SET_MQTT_TASK:
      bitSet(rtemp->run_flag, TASK_IS_MQTT);
      break;
    case TASK_SET_STD_TASK:
      bitClear(rtemp->run_flag, TASK_IS_MQTT);
      break;
    case SPYKEE_MOVE_LEFT:
      motor_control('l');
      break;
    case SPYKEE_MOVE_FASTER:
      motor_control('+');
      break;
    case SPYKEE_MOVE_SLOWER:
      motor_control('-');
      break;
    case SPYKEE_MOVE_RIGHT:
      motor_control('r');
      break;
    case SPYKEE_MOVE_FORWARD:
      motor_control('f');
      break;
    case SPYKEE_MOVE_BACKWARD:
      motor_control('b');
      break;
    case SPYKEE_STOP:
      motor_control('s');
      break;
      /*
        case HW_SET_RELAIS1_PORT: relais1_port=atoi(istring); break;
        case HW_SET_RELAIS2_PORT: relais2_port=atoi(istring); break;
        case HW_SET_SWITCH1_PORT: switch1_port=atoi(istring); break;
        case HW_SET_SWITCH2_PORT: switch2_port=atoi(istring); break;

        */
    case RELAIS1_1_ON:
    case RELAIS1_2_ON:
    case RELAIS1_3_ON:
    case RELAIS1_4_ON:
    case RELAIS1_5_ON:
    case RELAIS1_6_ON:
    case RELAIS1_7_ON:
    case RELAIS1_8_ON:
    case RELAIS1_9_ON:
    case RELAIS1_10_ON:
    case RELAIS1_11_ON:
    case RELAIS1_12_ON:
    case RELAIS1_13_ON:
    case RELAIS1_14_ON:
    case RELAIS1_15_ON:
    case RELAIS1_16_ON:
    {
      int num = eventid - RELAIS1_1_ON;
      switch_relaisx8(num, ACTIVE_STATE);
      sensor_has_changed = CONFIG_HAS_RELAISx8;
    }
    break;

    case RELAIS1_1_OFF:
    case RELAIS1_2_OFF:
    case RELAIS1_3_OFF:
    case RELAIS1_4_OFF:
    case RELAIS1_5_OFF:
    case RELAIS1_6_OFF:
    case RELAIS1_7_OFF:
    case RELAIS1_8_OFF:
    case RELAIS1_9_OFF:
    case RELAIS1_10_OFF:
    case RELAIS1_11_OFF:
    case RELAIS1_12_OFF:
    case RELAIS1_13_OFF:
    case RELAIS1_14_OFF:
    case RELAIS1_15_OFF:
    case RELAIS1_16_OFF:
    {
      int num = eventid - RELAIS1_1_OFF;
      switch_relaisx8(num, INACTIVE_STATE);
      sensor_has_changed = CONFIG_HAS_RELAISx8;
    }
    break;

    case SOLAR_AUTOMODE_ON:
      solar_automode = TRUE;
      saveConfig();
      break;
    case SOLAR_AUTOMODE_OFF:
      solar_automode = FALSE;
      saveConfig();
      break;
    case HEIZUNG_AUTO_ON:
      heizungs_check = 1;
      break;
    case HEIZUNG_AUTO_OFF:
      heizungs_check = 0;
      break;
    // .....
    case 50000:
      break;
    default:
      if (logmodus)
        RexPrintf(sCmd);
      break;
    }
}

// Bearbeite Eingabe auf HTML Site
void rex_http_response(char *sCmd)
{
  // switch GPIO
  char tmp[4];
  int eventid, taskid;

  tmp[0] = sCmd[0];
  tmp[1] = sCmd[1];
  tmp[2] = sCmd[2];
  tmp[3] = 0;
  eventid = atoi(tmp);
  rex_http_response(eventid, sCmd);
}
