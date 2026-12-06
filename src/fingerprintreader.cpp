#include "rex.h"
// [L1 GND] [L2 D3] [L3 D2] [L4 5V] [L5-L6 Null]
#if (USE_FINGERPRINTREADER)
#include <Adafruit_Fingerprint.h>
/* moved to common config
#define FINGER_BAUDRATE  57600
#define FINGER_RX_PIN  12
#define FINGER_TX_PIN  13
#define FINGER_DETECT  11
#define FINGER_ACTIVATE  10
*/
#define FINGER_POWERHOLD_PIN  1

uint32_t fingerprint_timer=0;
int finger_recognized=0;
int finger_mode=0;

int fingerprint_state=FINGERPRINT_NOMATCH;


#if (ESP8266)
#include <SoftwareSerial.h>
SoftwareSerial mySerial(2,3);
#else
#include <HardwareSerial.h>
#define mySerial  Serial0
//HardwareSerial  mySerial(2);
#endif
// Adafruit_Fingerprint finger=Adafruit_Fingerprint(&mySerial,[数据库密码]);
Adafruit_Fingerprint finger=Adafruit_Fingerprint(&mySerial);

void restart_fingerprintreader();
#if (HAS_NEOPIXEL)
#include "soc/soc_caps.h"
#include "esp32-hal-rgb-led.h"
// Nowait RGB Write
void MyrgbLedWrite(uint8_t pin, uint8_t red_val, uint8_t green_val, uint8_t blue_val , rgb_led_color_order_t order) 
{
#if SOC_RMT_SUPPORTED
  rmt_data_t led_data[24];

  // Verify if the pin used is RGB_BUILTIN and fix GPIO number
#ifdef RGB_BUILTIN
  pin = pin == RGB_BUILTIN ? pin - SOC_GPIO_PIN_COUNT : pin;
#endif
  if (!rmtInit(pin, RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_1, 10000000)) {
    log_e("RGB LED driver initialization failed for GPIO%d!", pin);
    return;
  }

  // default WS2812B color order is G, R, B
  int color[3] = {green_val, red_val, blue_val};

  switch (order) {
    case LED_COLOR_ORDER_RGB:
      color[0] = red_val;
      color[1] = green_val;
      color[2] = blue_val;
      break;
    case LED_COLOR_ORDER_BGR:
      color[0] = blue_val;
      color[1] = green_val;
      color[2] = red_val;
      break;
    case LED_COLOR_ORDER_BRG:
      color[0] = blue_val;
      color[1] = red_val;
      color[2] = green_val;
      break;
    case LED_COLOR_ORDER_RBG:
      color[0] = red_val;
      color[1] = blue_val;
      color[2] = green_val;
      break;
    case LED_COLOR_ORDER_GBR:
      color[0] = green_val;
      color[1] = blue_val;
      color[2] = red_val;
      break;
    default:  // GRB
      break;
  }

  int i = 0;
  for (int col = 0; col < 3; col++) {
    for (int bit = 0; bit < 8; bit++) {
      if ((color[col] & (1 << (7 - bit)))) {
        // HIGH bit
        led_data[i].level0 = 1;     // T1H
        led_data[i].duration0 = 8;  // 0.8us
        led_data[i].level1 = 0;     // T1L
        led_data[i].duration1 = 4;  // 0.4us
      } else {
        // LOW bit
        led_data[i].level0 = 1;     // T0H
        led_data[i].duration0 = 4;  // 0.4us
        led_data[i].level1 = 0;     // T0L
        led_data[i].duration1 = 8;  // 0.8us
      }
      i++;
    }
  }
//  rmtWrite(pin, led_data, RMT_SYMBOLS_OF(led_data), RMT_WAIT_FOR_EVER);
    rmtWriteAsync(pin, led_data, RMT_SYMBOLS_OF(led_data));
#else
  log_e("RMT is not supported on " CONFIG_IDF_TARGET);
#endif /* SOC_RMT_SUPPORTED */
}
#endif

 _fingerDB FingerDB[DBCNT]; 

bool fingerdetect() // detect if Finger is on Reader and activte Reader when finger detected ( BC327 Transistor)
{
static bool onoff=false;

  if(!digitalRead(FINGER_DETECT))
  {
    if(fingerprint_timer + 5000 < millis())
    {
      if(fingerprint_timer + 15000 > millis()) return false; 
      restart_fingerprintreader();
      NEOPIXEL_YELLOW;
      onoff=true;
    }
    return true;
    //if(onoff == false) { NEOPIXEL_OFF; onoff=true;}
  }
  else if(onoff == true) { NEOPIXEL_OFF; onoff=false;}
  return(false);
  
}

void writeFingerDB()
{
  File fdb;
  fdb= LittleFS.open("./fingerdb.bin","wb");
  for(int x=0; x < DBCNT; x++) fdb.write((uint8_t *) &FingerDB[x],sizeof(_fingerDB));
  fdb.close();
}

void readFingerDB()
{
  File fdb;
  fdb= LittleFS.open("./fingerdb.bin","r");
  for(int x=0; x < DBCNT; x++) fdb.read((uint8_t *) &FingerDB[x],sizeof(_fingerDB));
  fdb.close();
}

void loadTempFromFile(){
  File myFile;
  myFile = SD.open("fprint.fdb");
  uint8_t t_buf[768] = {};
  int t_data = myFile.readBytesUntil('\n', t_buf, sizeof(t_buf));
  for (int i = 0; i < 768; i++){
     Serial.print(t_buf[i]);
  }
  myFile.close();
}

bool getFinger(int save){
  int p=-1;
  if(fingerdetect())
//  while(p!=FINGERPRINT_OK)
  {
  //  fingerprint_timer=millis();
    // 获取指纹
    //Serial.print("Finger detected");
    //NEOPIXEL_RED;
    p=finger.getImage();
    switch(p){
      case FINGERPRINT_OK:
        Serial.println("Get Finger OK");
        //NEOPIXEL_GREEN;
        break;
      case FINGERPRINT_NOFINGER:
        //Serial.print(".");
        break;
      case FINGERPRINT_PACKETRECIEVEERR:
        Serial.println("Finger ERR");
        return false;
      case FINGERPRINT_IMAGEFAIL:
        Serial.println("FIMGER IMAGE FAIL");
        return false;
      default:
        Serial.println("Ungültig");
        return false;
    }
  }
  else return false;
  // 转换并暂存指纹
  if(save<1 or save>2) p=finger.image2Tz();
  else p=finger.image2Tz(save);
  switch(p){
    case FINGERPRINT_OK:
      Serial.println();
      break;
    case FINGERPRINT_IMAGEMESS:
      Serial.println("Image Fail");
      return false;
    case FINGERPRINT_PACKETRECIEVEERR:
      Serial.println("ERR");
      return false;
    case FINGERPRINT_FEATUREFAIL:
    case FINGERPRINT_INVALIDIMAGE:
    default:
      Serial.println("Ungültig2");
      return false;
  }
  return true;
}


bool getFinger2(int save){
  int p=-1;
  while(p!=FINGERPRINT_OK)
  {
  //  fingerprint_timer=millis();
    // 获取指纹
    //Serial.print("Finger detected");
    //NEOPIXEL_RED;
    p=finger.getImage();
    switch(p){
      case FINGERPRINT_OK:
        Serial.println("Get Finger OK");
        //NEOPIXEL_GREEN;
        break;
      case FINGERPRINT_NOFINGER:
        //Serial.print(".");
        break;
      case FINGERPRINT_PACKETRECIEVEERR:
        Serial.println("Finger ERR");
        return false;
      case FINGERPRINT_IMAGEFAIL:
        Serial.println("FIMGER IMAGE FAIL");
        return false;
      default:
        Serial.println("Ungültig");
        return false;
    }
  }
  // 转换并暂存指纹
  if(save<1 or save>2) p=finger.image2Tz();
  else p=finger.image2Tz(save);
  switch(p){
    case FINGERPRINT_OK:
      Serial.println("-OK-");
      break;
    case FINGERPRINT_IMAGEMESS:
      Serial.println("Image Fail");
      return false;
    case FINGERPRINT_PACKETRECIEVEERR:
      Serial.println("ERR");
      return false;
    case FINGERPRINT_FEATUREFAIL:
    case FINGERPRINT_INVALIDIMAGE:
    default:
      Serial.println("Ungültig2");
      return false;
  }
  return true;
}

bool saveFinger(int id){
  switch(finger.createModel()){
    case FINGERPRINT_OK:
      Serial.println("Saved");
      break;
    case FINGERPRINT_PACKETRECIEVEERR:
      Serial.println("save err");
      return false;
    case FINGERPRINT_ENROLLMISMATCH:
      Serial.println("mismatch");
      return false;
    default:
      Serial.println("ERR");
      return false;
  }
  Serial.println("Model created");
  switch(finger.storeModel(id)){
    case FINGERPRINT_OK:
      Serial.print("Finger saved als ID: ");
      Serial.println(id);
      return true;
    case FINGERPRINT_PACKETRECIEVEERR:
      Serial.println("ERR");
      break;
    case FINGERPRINT_BADLOCATION:
      Serial.println("Falsche ID");
      break;
    case FINGERPRINT_FLASHERR:
      Serial.println("ERR");
      break;
    default:
      Serial.println("ERR");
      break;
  }
  return false;
}

bool deleteFinger(int id){
  if(id<1 or id>127) return false;
  switch(finger.deleteModel(id)){
    case FINGERPRINT_OK:
      Serial.print("Finger gelöscht ,ID: ");
      Serial.println(id);
      return true;
    case FINGERPRINT_PACKETRECIEVEERR:
      Serial.println("err");
      break;
    case FINGERPRINT_BADLOCATION:
      Serial.println("falsche ID");
      break;
    case FINGERPRINT_FLASHERR:
      Serial.println("err");
      break;
    default:
    Serial.print("err");
      break;
  }
  return false;
}

bool searchFinger(){
  finger_recognized=0;
  switch(finger.fingerFastSearch()){
    case FINGERPRINT_OK:
      Serial.print("Finger OK , ID : ");
      Serial.print(finger.fingerID);
      Serial.print(", Übereinstimmung: ");
      Serial.println(finger.confidence);
      finger_recognized=1;
      //NEOPIXEL_GREEN;
      return true;
    case FINGERPRINT_PACKETRECIEVEERR:
      Serial.println("Fingerprint ERR");
      break;
    case FINGERPRINT_NOTFOUND:
      Serial.println("Finger not found");
      //NEOPIXEL_BLUE;
      break;
    default:
      Serial.println("Finger Nicht lesbar");
      //NEOPIXEL_BLUE;
      break;
  }
  return false;
}

bool getnewfinger(int new_id)
{
static bool is_authenticated=0;
uint32_t ttime;

  NEOPIXEL_RED;
  RexPrintf("\r\n\r\r New Finger %d !\r\n",new_id);
  fingerblink(5,200);
  restart_fingerprintreader();
  ttime=millis();
  while(!fingerdetect()  && ttime +30000 > millis()) delay(1);
  if(!is_authenticated)
  {
    ttime=millis();
    RexPrintf("\r\n\r\r Authentifizierung!!!\r\n");
    while(ttime +10000 > millis())
    {
      while(getFinger(0) != FINGERPRINT_OK && ttime +10000 > millis());
      if(searchFinger()) break;
    }
    if(ttime +10000 < millis()) { NEOPIXEL_OFF; RexPrintf("\r\n\r\r Authentifizierung fehlgeschlagen!!!\r\r\r\n"); return false; } // Authenticate with valid fingerprint
    is_authenticated=1;

  }
  NEOPIXEL_LIGHT_BLUE;
  RexPrintf("\r\n\r\r Authentifizierung OK!!!\r\r\r\n");
  //  delay(1000);
  //NEOPIXEL_BLINK(2,1000);
  ttime=millis();
  NEOPIXEL_YELLOW;
    ttime=millis();
     RexPrintf("\r\n\r\r Finger auflegen!!!\r\n");
  while(!fingerdetect()  && ttime +30000 > millis()) delay(1);
  ttime=millis();
  while(!getFinger(1)  != FINGERPRINT_OK && ttime +10000 > millis());
  if(ttime +10000 < millis()) { NEOPIXEL_OFF; return false; }
  //finger.LEDcontrol(0);
  RexPrintf("\r\n\r\r Step 1 erfolgeich\r\n");
  RexPrintf("\r\n\r\r Finger entfernen!!!\r\n");
  //delay(2000);
  //finger.LEDcontrol(1);
  ttime=millis();
  while(finger.getImage()== FINGERPRINT_NOFINGER && ttime +10000 > millis()) { Serial.print("!"); NEOPIXEL_BLINK(1,50);}
  ttime=millis();
  NEOPIXEL_GREEN;
  ttime=millis();
  RexPrintf("\r\n\r\r gleichen Finger wieder auflegen!!!\r\n");
  while(!fingerdetect()  && ttime +30000 > millis()) delay(1);
  while(!getFinger(2)  != FINGERPRINT_OK && ttime +10000 > millis());
  if(ttime +10000 < millis()) { NEOPIXEL_OFF; return false; }
  RexPrintf("\r\n\r\r Erfolgreich gespeichert\r\n");
  saveFinger(new_id);
  NEOPIXEL_BLINK(5,500);
  FingerDB[new_id-1].setstate(FingerDB_IS_SET);
  return true;
}



void init_fingerprintreader()
{
  Serial.println();
  Serial.println("Init Fingerprint");
 // pinMode(FINGER_POWERHOLD_PIN,OUTPUT);  
 // digitalWrite(FINGER_POWERHOLD_PIN,0);  
  pinMode(FINGER_DETECT,INPUT);  
  pinMode(FINGER_ACTIVATE,OUTPUT);
  //digitalWrite(FINGER_ACTIVATE,1);
  sw_relais1_onoff(0);
  fingerprint_timer=millis();
  NEOPIXEL_WHITE;
  digitalWrite(FINGER_ACTIVATE,0); // Schalte an zur Initialisierung
#if !(ESP8266)  // Use Hardwareserial
  mySerial.begin(FINGER_BAUDRATE, SERIAL_8N1, FINGER_RX_PIN, FINGER_TX_PIN);
#endif
  finger.begin(FINGER_BAUDRATE);
  if(finger.verifyPassword()){
    Serial.println("Password OK\n");
    NEOPIXEL_BLUE;
    delay(1000);
    NEOPIXEL_OFF;
  }else{
    Serial.println("Wrong password");
    NEOPIXEL_RED;
    delay(2000);
    NEOPIXEL_YELLOW;
  }
}

void restart_fingerprintreader()
{
  fingerprint_timer=millis();
  digitalWrite(FINGER_ACTIVATE,0); // Schalte an zur Initialisierung
#if !(ESP8266)  // Use Hardwareserial
  mySerial.begin(FINGER_BAUDRATE, SERIAL_8N1, FINGER_RX_PIN, FINGER_TX_PIN);
#endif
  finger.begin(FINGER_BAUDRATE);

  if(finger.verifyPassword()){
    Serial.println("Password OK\n");
    NEOPIXEL_BLUE;
  }else{
    Serial.println("Wrong password");
    NEOPIXEL_YELLOW;
  }
  finger_recognized=0;
}

int readnumber(void){ // 读取控制指令
  while(!Serial.available());
  return Serial.parseInt();
}

#define Finger_off digitalWrite(FINGER_ACTIVATE,1)
#define Finger_on  digitalWrite(FINGER_ACTIVATE,0)

void fingerblink(int num,int rate)
{
  for(int x=0; x < num; x++)
  {
    delay(rate); Finger_on; delay(rate); Finger_off; 
  }
}

bool fingerloop()
{
      if(!fingerdetect()) {  return false; }
      NEOPIXEL_BLUE;
      if(getFinger(0))
      {        
        searchFinger();
        if(finger_recognized) { NEOPIXEL_GREEN; sw_relais1_onoff(1);  delay(2000); fingerprint_timer=millis(); fingerprint_state=FINGERPRINT_OK; sw_relais1_onoff(0);  return true;}
        else
        {
          NEOPIXEL_RED;
          fingerprint_state=FINGERPRINT_NOFINGER;
          delay(1000);
          //sw_relais1_onoff(0);
        }
      }
      return false;
}



void newfinger(int id) //  
{
uint32_t ttime;
      restart_fingerprintreader();
      Serial.print(" ID (1-127): ");;
      Serial.println(id);
      Serial.println();
      if(id>0 and id<128){
        Serial.println("Finger auflegen\n");
      ttime=millis();
  
  //      while(!fingerdetect()  && ttime +30000 > millis()) delay(1);        
        if(!getFinger2(1)){ Serial.println("Fehler1"); return; }
        Serial.println("entfernen");
        ttime=millis();
        while(fingerdetect()  && ttime +30000 > millis()) delay(1);          
        while(finger.getImage()== FINGERPRINT_NOFINGER) Serial.print("!");
        Serial.println("auflegen\n");
        if(!getFinger2(2)){ Serial.println("Fehler2"); return; }
        saveFinger(id);
      }else{
        Serial.println("ungültige Nr. !!!");
      }
 
}



void fingerreaderloop() //  
{
 Serial.flush();
while(1)
{
Serial.println("Funktionsliste:"); 
Serial.println("1. Fingerabdruck hinzufügen"); 
Serial.println("2. Erkennungsmodus"); 
Serial.println("3. Fingerabdruckdatenbank löschen"); 
Serial.println("4. Fingerabdruck löschen"); 
Serial.println("5. Datenbankpasswort ändern"); 
Serial.println("6. Exit"); 
Serial.print("Bitte wählen Sie eine Funktion (geben Sie die Nummern ein)");
  int id=readnumber();
  Serial.println(id);
  Serial.println();
  switch(id){
    case 1:
      Serial.print(" ID (1-127): ");
      id=readnumber();
      Serial.println(id);
      Serial.println();
      if(id>0 and id<128){
        Serial.println("Finger auflegen\n");
        if(!getFinger(1)) break;
        Serial.println("entfernen");
        while(finger.getImage()== FINGERPRINT_NOFINGER) Serial.print("!");
        Serial.println("auflegen\n");
        if(!getFinger(2)) break;
        saveFinger(id);
      }else{
        Serial.println("ungültige Nr. !!!");
      }
      break;
    case 2:
      finger.getTemplateCount();
      Serial.print("数据库内有效指纹数目: ");
      Serial.println(finger.templateCount);
      Serial.println();
      Serial.println("请输入指纹");
      getFinger(0);
      searchFinger();
      break;
    case 3:
      Serial.print("清空指纹数据库,请输入'1'确认操作: ");
      id=readnumber();
      Serial.println(id);
      Serial.println();
      if(id==1){
        finger.emptyDatabase();
        Serial.println("指纹数据库已清空");
      }
      break;
    case 4:
      Serial.print("删除指纹,请选择指纹ID(1-127): ");
      id=readnumber();
      Serial.println(id);
      Serial.println();
      if(id>0 and id<128) deleteFinger(id);
      else Serial.println("请输入正确的数字!!!");
      break;
    case 5:
      Serial.print("修改数据库密码,请输入新密码: ");
      id=readnumber();
      Serial.println(id);
      Serial.println();
      if(finger.setPassword(id)==FINGERPRINT_OK) Serial.println("密码已修改");
      else Serial.println("密码修改失败");
      break;
    case 6: return; break;

    default:
      Serial.println("请输入正确的数字!!!");
      break;
  }
  Serial.println("\n");
}
}

 uint8_t bytesReceived[4096];
 uint8_t fingerbuffer_cnt=0;

// Downloads the template data packet from the sensor
uint8_t getAndPrintTemplate(uint16_t id) {
  // Step 1: Load the template from the sensor's flash memory to its internal buffer
  uint8_t p = finger.loadModel(id);
  switch (p) {
    case FINGERPRINT_OK:
      Serial.print("Template "); Serial.print(id); Serial.println(" loaded successfully.");
      break;
    default:
      Serial.print("Error loading model slot: "); Serial.println(p);
      return p;
  }

  // Step 2: Tell the sensor to send the template data packet to the ESP32
  p = finger.getModel();
  switch (p) {
    case FINGERPRINT_OK:
      Serial.println("Transferring template data from sensor...");
      break;
    default:
      Serial.print("Error requesting model transfer: "); Serial.println(p);
      return p;
  }

  // Step 3: Parse the incoming binary data stream
  uint32_t starttime = millis();
  // Buffer large enough for data + packet overhead
  fingerbuffer_cnt = 0;

  // Read data from the serial stream with a 1-second timeout
  while ((millis() - starttime) < 1000) {
    if (mySerial.available()) {
      bytesReceived[fingerbuffer_cnt++] = mySerial.read();
    }
  }

  Serial.print(fingerbuffer_cnt); Serial.println(" total bytes read from sensor.");

  // Step 4: Print raw bytes in Hexadecimal format
  Serial.println("--- RAW TEMPLATE DATA START ---");
  for (int i = 0; i < fingerbuffer_cnt; i++) {
    if (bytesReceived[i] < 0x10) Serial.print("0"); // Pad single digits
    Serial.print(bytesReceived[i], HEX);
    Serial.print(" ");
    if ((i + 1) % 16 == 0) Serial.println(); // Format 16 bytes per line
  }
  Serial.println("\n--- RAW TEMPLATE DATA END ---");
  
  return true;
}


void write_template_data_to_sensor(uint8_t id) 
{  
  uint8_t p = finger.loadModel(id);
  Serial.println("--- RAW TEMPLATE DATA SEND to SENSOR ---");
  for (int i = 0; i < fingerbuffer_cnt; i++) {
    mySerial.write(bytesReceived[i]);
  }
    Serial.printf("%d Bytes transferred --- RAW TEMPLATE DATA SEND to SENSOR ---",fingerbuffer_cnt);
}


#if (TEST123)
#include <Adafruit_Fingerprint.h>
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&Serial2);

uint8_t f_buf[512]; //here is where the template data is sotred

void setup() {
// put your setup code here, to run once:
Serial.begin(9600);
finger.begin(57600);
while (!Serial); // For Yun/Leo/Micro/Zero/...
delay(100);
Serial.println("\n\nAdafruit finger detect test");

if (finger.verifyPassword()) {
Serial.println("Found fingerprint sensor!");
} else {
Serial.println("Did not find fingerprint sensor :(");
while (1) { delay(1); }
}
store_template_to_buf();
}

void store_template_to_buf(){

Serial.println("Waiting for valid finger....");
while (finger.getImage() != FINGERPRINT_OK) { // press down a finger take 1st image
}
Serial.println("Image taken");

if (finger.image2Tz(1) == FINGERPRINT_OK) { //creating the charecter file for 1st image
Serial.println("Image converted");
} else {
Serial.println("Conversion error");
return;
}

Serial.println("Remove finger");
delay(2000);
uint8_t p = 0;
while (p != FINGERPRINT_NOFINGER) {
p = finger.getImage();
}

Serial.println("Place same finger again, waiting....");
while (finger.getImage() != FINGERPRINT_OK) { // press the same finger again to take 2nd image
}
Serial.println("Image taken");

if (finger.image2Tz(2) == FINGERPRINT_OK) { //creating the charecter file for 2nd image
Serial.println("Image converted");
} else {
Serial.println("Conversion error");
return;
}

Serial.println("Creating model...");

if (finger.createModel() == FINGERPRINT_OK) { //creating the template from the 2 charecter files and saving it to char buffer 1
Serial.println("Prints matched!");
Serial.println("Template created");
} else {
Serial.println("Template not build");
return;
}

Serial.println("Attempting to get template...");
if (finger.getModel() == FINGERPRINT_OK) { //requesting sensor to transfer the template data to upper computer (this microcontroller)
Serial.println("Transferring Template....");
} else {
Serial.println("Failed to transfer template");
return;
}

if (finger.get_template_buffer(512, f_buf) == FINGERPRINT_OK) { //read the template data from sensor and save it to buffer f_buf
Serial.println("Template data (comma sperated HEX):");
for (int k = 0; k < (512/finger.packet_len); k++) { //printing out the template data in seperate rows, where row-length = packet_length
for (int l = 0; l < finger.packet_len; l++) {
Serial.print(f_buf[(k * finger.packet_len) + l], HEX);
Serial.print(",");
}
Serial.println(".");
}
}

}

void loop() {}
//////////////////////////////////// get_template ////////////////////////////////////

//////////////////////////////////// write_to_sensor ////////////////////////////////////
#include <Adafruit_Fingerprint.h>
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&Serial2);

void setup() {
Serial.begin(115200);
finger.begin(57600); //set your sensor's baudrate
if (finger.verifyPassword()) {
Serial.println("Found fingerprint sensor!");
} else {
Serial.println("Did not find fingerprint sensor :(");
while (1);
}
write_template_data_to_sensor();
}

uint8_t readnumber(void) {
uint8_t num = 0;

while (num == 0) {
while (! Serial.available());
num = Serial.parseInt();
}
return num;
}

void write_template_data_to_sensor() {
uint8_t fingerTemplate[512] = {0x3, 0x3, 0x59, 0x1A, 0x8, 0x1, 0x28, 0x1, 0x81, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x9, 0x0, 0x0, 0x0, 0x81, 0x0, 0x0, 0x0, 0x0, 0xC, 0xC3, 0xCF, 0x33, 0xCF, 0xFF, 0xFF, 0xFF, 0xEE, 0xFF, 0xBB, 0xEE, 0xEB, 0xAA, 0xAA, 0xAA, 0xA9, 0x99, 0x95, 0x99, 0x55, 0x65, 0x55, 0x45, 0x55, 0x11, 0x54, 0x51, 0x4, 0x1, 0x1, 0x1, 0x1, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x32, 0x15, 0x52, 0x7E, 0x5C, 0xA1, 0x6, 0x9E, 0x37, 0x3A, 0x4E, 0x3E, 0x59, 0xBA, 0x87, 0x9E, 0x27, 0xBF, 0x8F, 0x3E, 0x3B, 0x87, 0x0, 0xFF, 0x4E, 0x8B, 0xD7, 0xDF, 0x55, 0x17, 0xC3, 0xFF, 0x26, 0xA0, 0xD0, 0x3F, 0x24, 0x2F, 0xE4, 0xFF, 0x35, 0x32, 0x27, 0x3F, 0x68, 0xB2, 0x1E, 0x7F, 0x4A, 0x1A, 0x15, 0x1C, 0x2D, 0x24, 0xCF, 0x3C, 0x44, 0x1B, 0x0, 0x7D, 0x3C, 0x22, 0xD3, 0x7D, 0x36, 0x23, 0xAC, 0x3A, 0x3F, 0xC0, 0xCD, 0xFB, 0x44, 0xC0, 0xC7, 0xFB, 0x49, 0x2D, 0xD5, 0x39, 0x3F, 0x3A, 0x8D, 0x19, 0x44, 0x3A, 0x89, 0x99, 0x47, 0xB3, 0xCB, 0x77, 0x45, 0xB5, 0x8A, 0xD7, 0x47, 0x30, 0xD0, 0x75, 0x45, 0xB2, 0x4B, 0xB5, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x3, 0x3, 0x5B, 0x1A, 0x0, 0x1, 0x20, 0x1, 0x7F, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0xA, 0x0, 0x0, 0x0, 0x81, 0x0, 0x0, 0x0, 0x0, 0x33, 0x33, 0x3C, 0xF3, 0xCF, 0xFF, 0xFF, 0xFE, 0xFB, 0xFE, 0xEF, 0xBA, 0xEB, 0xAA, 0xAA, 0xAA, 0xA9, 0x99, 0x56, 0x65, 0x55, 0x95, 0x55, 0x15, 0x54, 0x45, 0x51, 0x11, 0x4, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
memset(fingerTemplate, 0xff, 512);

Serial.println("Ready to write template to sensor...");
Serial.println("Enter the id to enroll against, i.e id (1 to 127)");
int id = readnumber();
if (id == 0) {// ID #0 not allowed, try again!
return;
}
Serial.print("Writing template against ID #"); Serial.println(id);

if (finger.write_template_to_sensor(fingerTemplate)) { //telling the sensor to download the template data to it's char buffer from upper computer (this microcontroller's "fingerTemplate" buffer)
Serial.println("now writing to sensor...");
} else {
Serial.println("writing to sensor failed");
return;
}

Serial.print("ID "); Serial.println(id);
if (finger.storeModel(id) == FINGERPRINT_OK) { //saving the template against the ID you entered or manually set
Serial.print("Successfully stored against ID#"); Serial.println(id);
} else {
Serial.println("Storing error");
return ;
}
}

void loop() {}
//////////////////////////////////// write_to_sensor ////////////////////////////////////

//////////////////////////////////// fingerprint ////////////////////////////////////
#include <Adafruit_Fingerprint.h>
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&Serial2);

void setup()
{
Serial.begin(115200);
while (!Serial); // For Yun/Leo/Micro/Zero/...
delay(100);
Serial.println("\n\nAdafruit finger detect test");

// set the data rate for the sensor serial port
finger.begin(57600);
delay(5);
if (finger.verifyPassword()) {
Serial.println("Found fingerprint sensor!");
} else {
Serial.println("Did not find fingerprint sensor :(");
while (1) { delay(1); }
}

Serial.println(F("Reading sensor parameters"));
finger.getParameters();
Serial.print(F("Status: 0x")); Serial.println(finger.status_reg, HEX);
Serial.print(F("Sys ID: 0x")); Serial.println(finger.system_id, HEX);
Serial.print(F("Capacity: ")); Serial.println(finger.capacity);
Serial.print(F("Security level: ")); Serial.println(finger.security_level);
Serial.print(F("Device address: ")); Serial.println(finger.device_addr, HEX);
Serial.print(F("Packet len: ")); Serial.println(finger.packet_len);
Serial.print(F("Baud rate: ")); Serial.println(finger.baud_rate);

finger.getTemplateCount();

if (finger.templateCount == 0) {
Serial.print("Sensor doesn't contain any fingerprint data. Please run the 'enroll' example.");
}
else {
Serial.println("Waiting for valid finger...");
Serial.print("Sensor contains "); Serial.print(finger.templateCount); Serial.println(" templates");
}
}

void loop() // run over and over again
{
getFingerprintID();
delay(50); //don't ned to run this at full speed.
}

uint8_t getFingerprintID() {
uint8_t p = finger.getImage();
switch (p) {
case FINGERPRINT_OK:
Serial.println("Image taken");
break;
case FINGERPRINT_NOFINGER:
Serial.println("No finger detected");
return p;
case FINGERPRINT_PACKETRECIEVEERR:
Serial.println("Communication error");
return p;
case FINGERPRINT_IMAGEFAIL:
Serial.println("Imaging error");
return p;
default:
Serial.println("Unknown error");
return p;
}

// OK success!

p = finger.image2Tz();
switch (p) {
case FINGERPRINT_OK:
Serial.println("Image converted");
break;
case FINGERPRINT_IMAGEMESS:
Serial.println("Image too messy");
return p;
case FINGERPRINT_PACKETRECIEVEERR:
Serial.println("Communication error");
return p;
case FINGERPRINT_FEATUREFAIL:
Serial.println("Could not find fingerprint features");
return p;
case FINGERPRINT_INVALIDIMAGE:
Serial.println("Could not find fingerprint features");
return p;
default:
Serial.println("Unknown error");
return p;
}

// OK converted!
p = finger.fingerSearch();
if (p == FINGERPRINT_OK) {
Serial.println("Found a print match!");
} else if (p == FINGERPRINT_PACKETRECIEVEERR) {
Serial.println("Communication error");
return p;
} else if (p == FINGERPRINT_NOTFOUND) {
Serial.println("Did not find a match");
return p;
} else {
Serial.println("Unknown error");
return p;
}

// found a match!
Serial.print("Found ID #"); Serial.print(finger.fingerID);
Serial.print(" with confidence of "); Serial.println(finger.confidence);

return finger.fingerID;
}

// returns -1 if failed, otherwise returns ID #
int getFingerprintIDez() {
uint8_t p = finger.getImage();
if (p != FINGERPRINT_OK) return -1;

p = finger.image2Tz();
if (p != FINGERPRINT_OK) return -1;

p = finger.fingerFastSearch();
if (p != FINGERPRINT_OK) return -1;

// found a match!
Serial.print("Found ID #"); Serial.print(finger.fingerID);
Serial.print(" with confidence of "); Serial.println(finger.confidence);
return finger.fingerID;
}
//////////////////////////////////// fingerprint ////////////////////////////////////
#endif
#endif