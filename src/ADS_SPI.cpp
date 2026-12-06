//
//REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
//based on several libraries and snippets from the internet
//

#include "rex.h"
#if USE_ADC_SPI == 1
#include "ADS1118.h"
#include <SPI.h>

//Definition of the Arduino pin to be used as the chip select pin (SPI CS pin). Example: pin 5
#define ADC_CS 32   // ESP32

//Creating an ADS1118 object (object's name is ads1118)
ADS1118 ads2(ADC_CS);


void ads_setup(){
    ads_init();
    ads2.begin(); //Initialize the ADS1118. Default setting: PULLUP RESISTOR, ADC MODE, RATE 8SPS, SINGLE SHOT, ±0.256V, DIFFERENTIAL AIN0-AIN1

    /* Changing the sampling rate. RATE_8SPS, RATE_16SPS, RATE_32SPS, RATE_64SPS, RATE_128SPS, RATE_250SPS, RATE_475SPS, RATE_860SPS*/
    ads2.setSamplingRate(ads2.RATE_8SPS);

    /* Changing the input selected. Differential inputs: DIFF_0_1, DIFF_0_3, DIFF_1_3, DIFF_2_3. Single ended input: AIN_0, AIN_1, AIN_2, AIN_3*/
    //ads2.setInputSelected(ads2.AIN_0);

    /* Changing the full scale range. 
     *  FSR_6144 (±6.144V)*, FSR_4096(±4.096V)*, FSR_2048(±2.048V), FSR_1024(±1.024V), FSR_0512(±0.512V), FSR_0256(±0.256V).
     *  (*) No more than VDD + 0.3 V must be applied to this device. 
     */
    ads2.setFullScaleRange(ads2.FSR_6144);
    analogReadResolution(12); // Builtin ESP ADC to 12 Bit
}


void ads_loop(){

  static int lupo=0;

  int x=lupo;
  switch(x)
  {
    case 0: analog_values[x] = ads2.getADCValue(ads2.AIN_0); break;
    case 1: analog_values[x] = ads2.getADCValue(ads2.AIN_1); break;
    case 2: analog_values[x] = ads2.getADCValue(ads2.AIN_2); break;
    case 3: analog_values[x] = ads2.getADCValue(ads2.AIN_3); break;
    case 4: analog_values[x] = analogRead(25); break;
    case 5: analog_values[x] = analogRead(26); break;
    case 6: analog_values[x] = analogRead(27); break;
    case 7: analog_values[x] = analogRead(33); break;
  }
   
  analog_printables[x] = ((analog_values[x] - analog_calibrate[x]) * analog_multi[x]);
  if(analog_printables[x] > 50 ) analog_printables[x]=0.00;
  
  lupo++;
  if(lupo >= ACTIVE_ADCS) lupo=0;
  
}

int ads_initloop()
{
  for(int i=0; i < ACTIVE_ADCS; i++) ads_loop();
  return 0;
}
#endif
