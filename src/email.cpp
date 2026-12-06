//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//

/**
 * This example showes how to send text Email.
 *
 * Created by K. Suwatchai (Mobizt)
 *
 * Email: suwatchai@outlook.com
 *
 * Github: https://github.com/mobizt/ESP-Mail-Client
 *
 * Copyright (c) 2022 mobizt
 *
 */
#include "rex.h"
#define SMTP_HOST "rexknecht.fritz.box"
#define AUTHOR_EMAIL "heimnetz@rexknecht.fritz.box"
#define AUTHOR_PASSWORD "dinr41"

String sender_email = AUTHOR_EMAIL, sender_pass = AUTHOR_PASSWORD, smtp_host = SMTP_HOST, receiver_email = AUTHOR_EMAIL;
int email_is_active = 0;
/* The log in credentials */

#if NO_EMAIL == 1 // disable EMAIL section if 1
#warning EMAIL is OFF
// Dummy functions
bool saveEmail() { return false; }
bool loadEmail() { return false; }
void sendmail(String Betreff, String Mailtext) {}

#else
//  EMAIL section
// #include <Arduino.h>
#if defined(ESP32)
#include <WiFi.h>
#elif defined(ESP8266)
#include <ESP8266WiFi.h>
#elif defined ARDUINO_ARCH_AVR || defined ARDUINO_ARCH_SAM
#include H_WEBSERVER
IPAddress ip(192, 168, 2, 177);
#endif

#include <ESP_Mail_Client.h>

/** The smtp host name e.g. smtp.gmail.com for GMail or smtp.office365.com for Outlook or smtp.mail.yahoo.com */
// #define SMTP_HOST "rexknecht.fritz.box"
// char smtp_host[] = "rexknecht.fritz.box";

/** The smtp port e.g.
 * 25  or esp_mail_smtp_port_25
 * 465 or esp_mail_smtp_port_465
 * 587 or esp_mail_smtp_port_587
 */
#define SMTP_PORT esp_mail_smtp_port_25 // port 465 is not available for Outlook.com

/* The SMTP Session object used for Email sending */
SMTPSession smtp;

/* Callback function to get the Email sending status */
void smtpCallback(SMTP_Status status);

const char rootCACert[] PROGMEM = "-----BEGIN CERTIFICATE-----\n"
                                  "-----END CERTIFICATE-----\n";

#define EMAIL_CONFIG_FILE "/mail.cfg"

#if USE_NO_LittleFS == 0
#ifdef ARDUINO_ARCH_ESP8266
// #include <LittleFS.h>
#else
// #include "ESP_LittleFS.h"
// #include "LittleFS.h"
#endif
#include <WiFiClient.h>

bool loadEmail()
{
  char fb_buffer[32], recvi, rbuff[24];
  ;
  signed int x = 1, y = 1;
  signed int recv_int;
  long t1, t2;
  uint64_t tmp_conf = 0;
  byte resi;
  char hexi[3];
  uint64_t multi = 1;

  // open file for reading.
  File configFile = LittleFS.open(EMAIL_CONFIG_FILE, "r");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open EMAIL Config.");
    return false;
  }
  // Read content from config file.
  RexPrintf((char *) "\rRead EMAIL Config");

  while (x)
  {
    //    x=readline(fb_buffer,configFile,127);
    x = configFile.readBytesUntil(10, fb_buffer, 32);
    if (x > 1)
    {
      fb_buffer[x - 1] = 0;
      // if(logmodus) RexPrintf(fb_buffer);
      switch (y)
      {
      case 1:
        smtp_host = fb_buffer;
        break;
      case 2:
        sender_email = fb_buffer;
        break;
      case 3:
        sender_pass = fb_buffer;
        break;
      case 4:
        receiver_email = fb_buffer;
        break;
      case 5:
        email_is_active = atoi(fb_buffer);
        break;

      default:
        break;
      }
      y++;
    }
  }
  configFile.close();
  return true;
} // loadHW

bool saveEmail()
{
  // Open config file for writing.
  File configFile = LittleFS.open(EMAIL_CONFIG_FILE, "w");
  if (!configFile)
  {
    if (logmodus)
      RexPrintfln((char *) "Failed to open Email Config file for writing");
    return false;
  }

  // Save SSID and PSK. Always append new entries
  configFile.println(smtp_host);       //  1
  configFile.println(sender_email);    //  2
  configFile.println(sender_pass);     //  3
  configFile.println(receiver_email);  //  4
  configFile.println(email_is_active); //  5

  configFile.close();
  if (logmodus)
    RexPrintfln((char *) "Config EMAIL saved");
  return true;
} // save

#else
bool saveEmail() {}
bool loadEmail() {}
#endif

void send_emailconfig()
{

  char dumsel[16];
  String tempi;
  tempi = "Settings von Station : ";
  tempi += machine;
  tempi += "\n";
  tempi += ";";
  tempi += ssid; //  1
  tempi += ";";
  tempi += password; // 2
  if (bitRead64(station_config, CONFIG_HAS_THERMY))
    sprintf(dumsel, "%d", cur_temp_set);
  else
    sprintf(dumsel, "%d", cur_diff);
  tempi += ";";
  tempi += dumsel; // 3
  sprintf(dumsel, "%ld", cur_ref);
  tempi += ";";
  tempi += dumsel; // 4
  tempi += ";";
  tempi += machine; // 5
  tempi += ";";
  tempi += raum; // 6
  sprintf(dumsel, "%d", ventil_stand);
  tempi += ";";
  tempi += dumsel; // 7
  sprintf(dumsel, "%ld", ventil_unit);
  tempi += ";";
  tempi += dumsel; // 8
  sprintf(dumsel, "%d", motor_toggle);
  tempi += ";";
  tempi += dumsel; // 9
  tempi += ";";
  tempi += mqtt_server; // 10
  if (strlen(mqtt_extern_sensor))
  {
    tempi += ";";
    tempi += mqtt_extern_sensor;
  } // 11   read extern sensor
  else
  {
    tempi += ";";
    tempi += "-";
  }
  sprintf(dumsel, "%d", redbluetemp); // 12
  tempi += ";";
  tempi += dumsel;
  sprintf(dumsel, "%d", adc_sleep); // 13
  tempi += ";";
  tempi += dumsel;
  sprintf(dumsel, "%d", http_refresh); // 14
  tempi += ";";
  tempi += dumsel;
  tempi += ";";
  tempi += time_server;               //  15
  sprintf(dumsel, "%d", time_offset); // 16
  tempi += ";";
  tempi += dumsel;
  tempi += ";";
  tempi += alexa_dev1; // 17
  tempi += ";";
  tempi += alexa_dev2; // 18
  tempi += ";";
  tempi += solar_automode; // 19
  tempi += ";";
  tempi += touch_inverted; // 20
  tempi += ";";
  tempi += temp_on; // 21
  tempi += ";";
  tempi += temp_off; // 22
  tempi += ";";
  tempi += stellmotor_temp_aus; // 23
  tempi += ";";
  tempi += stellmotor_night_temp_aus; // 24
  tempi += ";";
  tempi += switch_inverted; // 25
  tempi += ";";
  tempi += dhour; // 26
  tempi += ";";
  tempi += nhour; // 27
  tempi += ";";
  tempi += alexa_dev3; // 28
  tempi += ";";
  tempi += alexa_dev4; // 29
  sprintf(dumsel, "%d", tft_rotation);
  tempi += ";";
  tempi += dumsel; // 30
  tempi += ";";
  tempi += heizungs_check; // 31
  tempi += ";";
  tempi += voltage24_on; // 32
  tempi += ";";
  tempi += voltage24_off; // 33
  tempi += ";";
  tempi += mqtt_speed; // 34
  sendmail("Testmail von" + machine, tempi);
}

void sendmail(String Betreff, String Mailtext)
{
  if (!email_is_active)
  {
    RexPrintf((char *) "EMAIL is deactivated");
    return;
  }

  smtp.debug(1);

  /* Set the callback function to get the sending results */
  smtp.callback(smtpCallback);

  /* Declare the session config data */
  ESP_Mail_Session session;

  /* Set the session config */
  session.server.host_name = smtp_host;
  session.server.port = SMTP_PORT;
  session.login.email = sender_email;
  session.login.password = sender_pass;
  session.login.user_domain = "rexknecht.fritz.box";

  /* Set the NTP config time */
  session.time.ntp_server = time_server;
  session.time.gmt_offset = 1;
  session.time.day_light_offset = 0;

  /* Declare the message class */
  SMTP_Message message;

  /* Set the message headers */
  message.sender.name = machine;       // This witll be used with 'MAIL FROM' command and 'From' header field.
  message.sender.email = AUTHOR_EMAIL; // This witll be used with 'From' header field.
                                       //  message.subject = "Bootup message von " + machine + "@" + ip_address;
  message.subject = Betreff;
  message.addRecipient(machine, receiver_email); // This will be used with RCPT TO command and 'To' header field.

  //  String textMsg = machine + " in " +raum +" started";
  message.text.content = Mailtext;

  /** If the message to send is a large string, to reduce the memory used from internal copying  while sending,
   * you can assign string to message.text.blob by cast your string to uint8_t array like this
   *
   * String myBigString = "..... ......";
   * message.text.blob.data = (uint8_t *)myBigString.c_str();
   * message.text.blob.size = myBigString.length();
   *
   * or assign string to message.text.nonCopyContent, like this
   *
   * message.text.nonCopyContent = myBigString.c_str();
   *
   * Only base64 encoding is supported for content transfer encoding in this case.
   */

  /** The Plain text message character set e.g.
   * us-ascii
   * utf-8
   * utf-7
   * The default value is utf-8
   */
  message.text.charSet = "us-ascii";

  /** The content transfer encoding e.g.
   * enc_7bit or "7bit" (not encoded)
   * enc_qp or "quoted-printable" (encoded)
   * enc_base64 or "base64" (encoded)
   * enc_binary or "binary" (not encoded)
   * enc_8bit or "8bit" (not encoded)
   * The default value is "7bit"
   */
  message.text.transfer_encoding = Content_Transfer_Encoding::enc_7bit;

  // If this is a reply message
  // message.in_reply_to = "<parent message id>";
  // message.references = "<parent references> <parent message id>";

  /** The message priority
   * esp_mail_smtp_priority_high or 1
   * esp_mail_smtp_priority_normal or 3
   * esp_mail_smtp_priority_low or 5
   * The default value is esp_mail_smtp_priority_low
   */
  message.priority = esp_mail_smtp_priority::esp_mail_smtp_priority_low;

  // message.response.reply_to = "someone@somemail.com";
  // message.response.return_path = "someone@somemail.com";

  /** The Delivery Status Notifications e.g.
   * esp_mail_smtp_notify_never
   * esp_mail_smtp_notify_success
   * esp_mail_smtp_notify_failure
   * esp_mail_smtp_notify_delay
   * The default value is esp_mail_smtp_notify_never
   */
  // message.response.notify = esp_mail_smtp_notify_success | esp_mail_smtp_notify_failure | esp_mail_smtp_notify_delay;

  /* Set the custom message header */
  message.addHeader("Message-ID: <abcde.fghij@gmail.com>");

  // For Root CA certificate verification (ESP8266 and ESP32 only)
  // session.certificate.cert_data = rootCACert;
  // or
  // session.certificate.cert_file = "/path/to/der/file";
  // session.certificate.cert_file_storage_type = esp_mail_file_storage_type_flash; // esp_mail_file_storage_type_sd
  // session.certificate.verify = true;

  // The WiFiNINA firmware the Root CA certification can be added via the option in Firmware update tool in Arduino IDE

  /* Connect to server with the session config */

  // Library will be trying to sync the time with NTP server if time is never sync or set.
  // This is 10 seconds blocking process.
  // If time synching was timed out, the error "NTP server time synching timed out" will show via debug and callback function.
  // You can manually sync time by yourself with NTP library or calling configTime in ESP32 and ESP8266.
  // Time can be set manually with provided timestamp to function smtp.setSystemTime.

  //
  if (!smtp.connect(&session))
    return;

  /* Start sending Email and close the session */
  if (!MailClient.sendMail(&smtp, &message))
    RexPrintfln((char *) "Error sending Email, " + smtp.errorReason());

  // to clear sending result log
  // smtp.sendingResult.clear();

  // ESP_MAIL_PRINTF("Free Heap: %d\n", MailClient.getFreeHeap());
}

/* Callback function to get the Email sending status */
void smtpCallback(SMTP_Status status)
{
  /* Print the current status */
  RexPrintfln(status.info());

  /* Print the sending result */
  if (status.success())
  {
    // ESP_MAIL_PRINTF used in the examples is for format printing via debug Serial port
    // that works for all supported Arduino platform SDKs e.g. AVR, SAMD, ESP32 and ESP8266.
    // In ESP32 and ESP32, you can use RexPrintf directly.

    /* RexPrintfln((char *) "----------------");
     ESP_MAIL_PRINTF("Message sent success: %d\n", status.completedCount());
     ESP_MAIL_PRINTF("Message sent failed: %d\n", status.failedCount());
     RexPrintfln((char *) "----------------\n");
 */
    for (size_t i = 0; i < smtp.sendingResult.size(); i++)
    {
      /* Get the result item */
      SMTP_Result result = smtp.sendingResult.getItem(i);

      // In case, ESP32, ESP8266 and SAMD device, the timestamp get from result.timestamp should be valid if
      // your device time was synched with NTP server.
      // Other devices may show invalid timestamp as the device time was not set i.e. it will show Jan 1, 1970.
      // You can call smtp.setSystemTime(xxx) to set device time manually. Where xxx is timestamp (seconds since Jan 1, 1970)
      time_t ts = (time_t)result.timestamp;

      ESP_MAIL_PRINTF("Message No: %d\n", i + 1);
      ESP_MAIL_PRINTF("Status: %s\n", result.completed ? "success" : "failed");
      ESP_MAIL_PRINTF("Date/Time: %s\n", asctime(localtime(&ts)));
      ESP_MAIL_PRINTF("Recipient: %s\n", result.recipients.c_str());
      ESP_MAIL_PRINTF("Subject: %s\n", result.subject.c_str());
    }
    RexPrintfln((char *) "----------------\n");

    // You need to clear sending result as the memory usage will grow up.
    smtp.sendingResult.clear();
  }
}

#endif
