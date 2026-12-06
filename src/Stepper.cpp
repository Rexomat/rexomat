//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
// #include <Arduino.h>

#include "rex.h"
// void turn_once(signed int turns) {

const int NBSTEPS = 4095;
const int STEPTIME = 1000;
int steppo = 0;
boolean Clockwise = true;

int arrayDefault[4] = {LOW, LOW, LOW, LOW};

int stepsMatrix[8][4] = {
    {LOW, LOW, LOW, HIGH},
    {LOW, LOW, HIGH, HIGH},
    {LOW, LOW, HIGH, LOW},
    {LOW, HIGH, HIGH, LOW},
    {LOW, HIGH, LOW, LOW},
    {HIGH, HIGH, LOW, LOW},
    {HIGH, LOW, LOW, LOW},
    {HIGH, LOW, LOW, HIGH},
};

unsigned long step_lastTime = 0L;
unsigned long time_1 = 0L;

void StepOFF()
{
  digitalWrite(CONFIG_STEPPER_IN1, LOW);
  digitalWrite(CONFIG_STEPPER_IN2, LOW);
  digitalWrite(CONFIG_STEPPER_IN3, LOW);
  digitalWrite(CONFIG_STEPPER_IN4, LOW);
}

void writeStep(int outArray[4])
{
  digitalWrite(CONFIG_STEPPER_IN1, outArray[0]);
  digitalWrite(CONFIG_STEPPER_IN2, outArray[1]);
  digitalWrite(CONFIG_STEPPER_IN3, outArray[2]);
  digitalWrite(CONFIG_STEPPER_IN4, outArray[3]);
}

void turn_once(signed int turns)
{
  int runs = 0;
  signed int fullturn = 360;
  if (logmodus)
    RexPrintf((char *) "\r RUNonce %d\n", turns);
  if (turns >= 0)
    Clockwise = true;
  else
  {
    Clockwise = false;
    turns *= -1;
    fullturn = -360;
  }
  step_lastTime = micros();
  while (runs++ < turns)
  {
    turn_degrees(fullturn);
  }
  StepOFF();
}

void setDirection()
{
  (Clockwise == true) ? (steppo++) : (steppo--);

  if (steppo > 7)
  {
    steppo = 0;
  }
  else if (steppo < 0)
  {
    steppo = 7;
  }
}

void steppke()
{
  if ((steppo >= 0) && (steppo < 8))
  {
    writeStep(stepsMatrix[steppo]);
  }
  else
  {
    writeStep(arrayDefault);
  }
  setDirection();
}

void turn_degrees(signed int winkel)
{
  unsigned long currentMicros;
  int stepsLeft;

  if (winkel > 360)
    winkel = 360;
  if (winkel >= 0)
    Clockwise = true;
  else
  {
    Clockwise = false;
    winkel *= -1;
  }
  time_1 = 0;
  if (logmodus)
    RexPrintf((char *) "\r RUNdeg %d\n", winkel);
  stepsLeft = NBSTEPS / (361 - winkel);
  step_lastTime = micros();
  while (stepsLeft > 0)
  {
    currentMicros = micros();
    if (currentMicros - step_lastTime >= STEPTIME)
    {
      steppke();
      time_1 += micros() - step_lastTime;
      step_lastTime = micros();
      yield();

      stepsLeft--;
    }
    delay(0.2);
    //     setDirection();
  }
}
