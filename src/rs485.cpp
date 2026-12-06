//
//REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
//based on several libraries and snippets from the internet
//

#include "rex.h"
#if HAS_RS485 == 1
#include <HardwareSerial.h>
#include <SimpleTimer.h>
#include <ModbusMaster.h>

HardwareSerial MySerial(1);
ModbusMaster node;
SimpleTimer rs485timer;

#define ARRAY_SIZE(A) (sizeof(A) / sizeof((A)[0]))

int rs485timerTask2, rs485timerTask3;
float ctemp, bvoltage, battChargeCurrent, btemp, bremaining, lpower, lcurrent, pvvoltage, pvcurrent, pvpower;
float batt_type, batt_cap, batt_highdisc, batt_chargelimit, batt_overvoltrecon, batt_equalvolt, batt_boostvolt, batt_floatvolt, batt_boostrecon;
float batt_lowvoltrecon, batt_undervoltrecon, batt_undervoltwarn, batt_lowvoltdisc;
uint8_t result;

char buf[20];
//String rs485_val;

// this is to check if we can write since rs485 is half duplex
bool rs485DataReceived = true;

// tracer requires no handshaking
void preTransmission() {
  
}
void postTransmission() {
  
}

// a list of the regisities to query in order
 void (*RegistryList[])();
RegistryList Registries = {
  AddressRegistry_3100,
  AddressRegistry_311A,
  AddressRegistry_9000,
};
// keep log of where we are
uint8_t currentRegistryNumber = 0;

void rs485_setup() {
  MySerial.begin(115200, SERIAL_8N1, CONFIG_MYSERIAL_PORT1, CONFIG_MYSERIAL_PORT2);
      // Modbus slave ID 1
  node.begin(1, MySerial);
  node.preTransmission(preTransmission);
  node.postTransmission(postTransmission);
  rs485timerTask2 = rs485timer.setInterval(10000, doRegistryNumber);
  rs485timerTask3 = rs485timer.setInterval(10000, nextRegistryNumber);

}

// function to switch to next registry
void nextRegistryNumber() {
  currentRegistryNumber = (currentRegistryNumber + 1) % ARRAY_SIZE( Registries);
}

void doRegistryNumber() {
  Registries[currentRegistryNumber]();
}

void AddressRegistry_3100() {
  rs485DataReceived = true;

  result = node.readInputRegisters(0x3100, 10);
  if (result == node.ku8MBSuccess)
  {
    ctemp = (long)node.getResponseBuffer(0x11) / 100.0f; 
    bvoltage = (long)node.getResponseBuffer(0x04) / 100.0f;
    lpower = ((long)node.getResponseBuffer(0x0F) << 16 | node.getResponseBuffer(0x0E)) / 100.0f;
    lcurrent = (long)node.getResponseBuffer(0x0D) / 100.0f;
    pvcurrent = (long)node.getResponseBuffer(0x01) / 100.0f;
    pvpower = ((long)node.getResponseBuffer(0x03) << 16 | node.getResponseBuffer(0x02)) / 100.0f;
    battChargeCurrent = (long)node.getResponseBuffer(0x05) / 100.0f;
  } else {
 //   rs485DataReceived = false;
  }
}

void AddressRegistry_311A() {
  result = node.readInputRegisters(0x311A, 2);
  if (result == node.ku8MBSuccess)
  {
    bremaining = node.getResponseBuffer(0x00) / 1.0f;
    btemp = node.getResponseBuffer(0x01) / 100.0f;
   } else {
//    rs485DataReceived = false;
  }
}

void AddressRegistry_9000() {
  result = node.readHoldingRegisters(0x9000, 14);
  //client.publish("EPSolar/1/loop1", "9000");
  if (result == node.ku8MBSuccess)
  {
    //client.publish("EPSolar/1/loop1", "9000 result");
    batt_cap = node.getResponseBuffer(0x01) / 1.0f;
    batt_highdisc = node.getResponseBuffer(0x03) / 100.0f;
    batt_chargelimit = node.getResponseBuffer(0x04) / 100.0f;
    batt_overvoltrecon = node.getResponseBuffer(0x05) / 100.0f;
    batt_equalvolt = node.getResponseBuffer(0x06) / 100.0f;
    batt_boostvolt = node.getResponseBuffer(0x07) / 100.0f;
    batt_floatvolt = node.getResponseBuffer(0x08) / 100.0f;
    batt_boostrecon = node.getResponseBuffer(0x09) / 100.0f;
    batt_lowvoltrecon = node.getResponseBuffer(0x0A) / 100.0f;
    batt_undervoltrecon = node.getResponseBuffer(0x0B) / 100.0f;
    batt_undervoltwarn = node.getResponseBuffer(0x0C) / 100.0f;
    batt_lowvoltdisc = node.getResponseBuffer(0x0D) / 100.0f;
  }
 }

void rs485_loop() {
  rs485timer.run();
}
#endif
