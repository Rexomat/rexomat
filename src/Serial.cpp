#include "rex.h"

extern int run_internal;
void serial_loop()
{
    char recv1;
#if HAS_BLUETOOTH_SERIAL == 1
    if (Serial.available() || SerialBT.available())
    {

      if (Serial.available())
      {
        recv = Serial.read();
        if (recv != 10)
          SerialBT.print(recv);
      }
      else
      {
        recv = SerialBT.read();
        RexPrintf(recv);
      }
#else
#if HAS_WEBSERIAL == 1
    if (Serial.available() || buffcnt) // Webserial
#else
#if BUILD_SYS == SYS_P4_DEV  || USB_HOST // CPUCHAT
    if ((Serial.available() && !bitRead64(ext_station_config, CONFIG_HAS_LTEMODUL)) || usb_received)
    {
      if (Serial.available())
        recv1 = Serial.read();
      else if (usb_received)
      {
        recv1 = usb_received;
        RexPrintf((char)recv1);
        usb_received = 0;
#if OLED_CONSOLE
#if eTFT_DEVICE == eSSD1306 || eTFT_DEVICE == eSSD1306_V2
        OLED_console((char)recv1);
#endif
#endif
      }
#else
    if ((Serial.available() && !bitRead64(ext_station_config, CONFIG_HAS_LTEMODUL)))
    {
      recv1 = Serial.read();
#endif
#endif

#if HAS_WEBSERIAL == 1
      else if (buffcnt--)
      {
        recv1 = (int)bueffel.charAt(ws_x++); // Webserial
      }
#endif
#endif
      //      deepsleep_timer=0;
      //   if bitRead64(station_config, CONFIG_HAS_SERIELL_ECHO)  if(logmodus) RexPrintf(recv);
      if (bitRead64(station_config, CONFIG_HAS_MOTORSHIELD))
      {
        if (recv1 != 10 && recv1 != 13)
          motor_control(recv1);
      }
      else
      {
        if (rbytes == 0)
        {
          switch (recv1)
          {
          case 64:
            I2C_scan();
            break;
          case 'L':
            setup();
            break;
#if defined HAS_TETRIS
          case 'T':
            tetris_setup();
            tetris = 1;
            break;
#endif
#if BUILD_SYS == SYS_P4_DEV  || BUILD_SYS == SYS_ESP32p4MipiLCD
          case '+':
            audio_PA_vol_plus();
            break;
          case '-':
            audio_PA_vol_minus();
            break;
          case 'w':
            audio_web_radio();
            break;
          case '>':
            audio_next_audio_web_radio();
            break;
          case '<':
            audio_last_audio_web_radio();
            break;
#else
        case '+':
          pulse_up();
          break;
        case '-':
          pulse_down();
          break;
#endif
          case HTTPPOST_SYMBOL:
            httptest = 1;
            break;
          case COMMAND_SYMBOL:
            run_internal = COMMAND_SYMBOL;
            break;
            //          case TEST_AUDIO_SYMBOL: test_Audio(); break;
          case I2C_COMMAND_SYMBOL:
            run_internal = I2C_COMMAND_SYMBOL;
            break;
          case CPUCHAT_SYMBOL:
            run_internal = CPUCHAT_SYMBOL;
            RexPrintf((char *) "\nCPUCHAT\n");
            break;
          case MQTT_SYMBOL:
            run_internal = MQTT_SYMBOL;
            RexPrintf((char *) "\nMQTTCHAT\n");
            break; 

          case NEW_FINGERPRINT_SYMBOL:
            run_internal = NEW_FINGERPRINT_SYMBOL;
            RexPrintf((char *) "\n\rNew Fingerprint\n");
            break;
#if HAS_BLUETOOTH_SERIAL == 1
          case '>':
            blue_stop();
            break;
          case '<':
            blue_serial_setup();
            break;
#endif
          case 'M':
            sendmail("Testmail via console", machine);
            break;
          default:
            break;
          }
        }
        if (recv1 == 10 || recv1 == 13 || rbytes >= MAX_TOPIC_LEN)
        {
          rstring[rbytes] = 0;
          if (rbytes != 0)
          {
            //      if(httptest == 1 )  {post_data("http://192.168.2.112/",&rstring[1]); httptest=0;}
            //      if (!bitRead64(station_config, CONFIG_HAS_I2C_CLIENT)) open_window(atoi(rstring));
            if (run_internal == COMMAND_SYMBOL)
            {
              RexPrintf((char *) "Internal Command received : %s\n", &rstring[1]);
              rex_http_response(&rstring[1]);
              run_internal = 0;
            }
#if (HAS_FINGERPRINTREADER)            
            else if (run_internal == NEW_FINGERPRINT_SYMBOL)
            {
              //getnewfinger(atoi(&rstring[1]));
              newfinger(atoi(&rstring[1]));
              //fingerreaderloop();
              run_internal = 0;
            }  
#endif                      
#if BUILD_SYS == SYS_P4_DEV 
            else if (run_internal == CPUCHAT_SYMBOL)
            {
              RexPrintf((char *) "CPUCHAT Command for remote station received : %s\n", &rstring[1]);
              CCsend(&rstring[1]);
              run_internal = 0;

              // rex_http_response(&rstring[1]);
            }
            else if (run_internal == MQTT_SYMBOL)
            {
              if (strlen(subbi))
              {
                mqtt_send4remote(subbi, &rstring[1]);
                subbi[0] = 0;
                run_internal = 0;
              }
              else
              {
                strncpy(subbi, &rstring[1], 64);
              }
              RexPrintf((char *) "Remote MQTT Command to transfer received : %s\n", &rstring[1]);
            }
#endif
            else if (((bitRead64(station_config, CONFIG_HAS_I2C_CLIENT) || bitRead64(station_config, CONFIG_HAS_I2C_RELAISx8)) && run_internal == I2C_COMMAND_SYMBOL) || (SYS_TEST_I2C_ADC == 1 && run_internal == I2C_COMMAND_SYMBOL))
            {
              char num[4];
              int i2c_addr;
              char istr[64];
              num[0] = rstring[1];
              num[1] = rstring[2];
              num[2] = rstring[3];
              num[3] = 0;
              i2c_addr = atoi(num);
              if (!i2c_addr)
              {
                RexPrintf((char *) "\rUsage I2C Send : 3stellige_Portnummer_in_Dezimal Text. z.B.: 068 MyMessage");
              }
              else
              {
                RexPrintf((char *) "\r Message %s sent to device %s - %x", &rstring[4], num, i2c_addr);
                I2C_write_specific_client(&rstring[4], (byte)i2c_addr);
                RexPrintf((char *) "\r Message %s sent to device %s - %x", &rstring[4], num, i2c_addr);
              }
              Wire.requestFrom(i2c_addr, sizeof(int16_t) * 8); // request bytes from ARDUINO at Adress 8
              delay(10);
              byte recvdata;
              int recvi = 0;
              byte *bytes = (byte *)&recvi;
              int y = 0, zaehl = 0;
              if (Wire.available())
              {
                RexPrintf((char *) "\nADC found\n");

                do
                {

                  recvdata = Wire.read();
                  if (logmodus)
                    RexPrintf((char *) "Readbytes Return %x :", recvdata);
                  bytes[y++] = recvdata;
                  if (y == 2)
                  {
                    if (logmodus)
                      RexPrintf((char *) "Readbytes INT : %d\n", recvi);
                    analog_values[zaehl++] = recvi;
                    y = 0;
                    recvi = 0;
                  }
                } while (Wire.available() && zaehl < 8);
                while (Wire.available())
                  ;
              }
            }
            // else RexPrintf(rstring);
//           else set_temp(atoi(rstring)); // only on Thermie used
#if HAS_WEBSERIAL == 1
            webserial_print(rstring);
#endif
            rbytes = 0;
          }
#if HAS_WEBSERIAL == 1
          ws_x = 0; // Webserial
#endif
        }
        else
        {
          rstring[rbytes++] = recv1;
        }
        }
    }
    else
    {
#if (USE_LTE)      
      if (bitRead64(ext_station_config, CONFIG_HAS_LTEMODUL))
        lte_loop();
#endif        
    }
}
