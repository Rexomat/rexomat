//
// REXOMAT , software for ESP8266 & ESP32 - 2023 A.Brodersen
// based on several libraries and snippets from the internet
//
#include "rex.h"

int m_speed1 = 0, m_speed2 = 0;
int m_dir = 0;
#define MOTOR_MIN_START 400
#define MOTOR_MIN_RUN 300
#define MOTOR_MAX_RUN 1024
#define MOTOR_OFF 0

int set_motor_speed(int vspeed, int aspeed)
{

  int mspeed = vspeed + aspeed;

  if (mspeed > MOTOR_MAX_RUN)
  {
    mspeed = MOTOR_MAX_RUN;
  }
  else if (mspeed < MOTOR_OFF)
  {
    mspeed = MOTOR_OFF;
  }
  else if (mspeed < MOTOR_MIN_RUN && aspeed < 0)
  {
    mspeed = MOTOR_OFF;
  }
  else if (mspeed < MOTOR_MIN_RUN && mspeed < MOTOR_MIN_START && aspeed > 0)
  {
    mspeed = MOTOR_MIN_START;
  }
  return mspeed;
}

void motor_control(char direc)
{
  if (logmodus)
    RexPrintf((char *) "\rRECV Motor Control :%c", direc);
  switch (direc)
  {
  case 'f':
    digitalWrite(CONFIG_MOTOR_A_DIR, LOW);
    digitalWrite(CONFIG_MOTOR_B_DIR, HIGH);
    analogWrite(CONFIG_MOTOR_A, m_speed1);
    analogWrite(CONFIG_MOTOR_B, m_speed2);
    if (logmodus)
      RexPrintf((char *) "\nSet Dir to FORWARD");
    direc = '+';
    break;
  case 'b':
    digitalWrite(CONFIG_MOTOR_A_DIR, HIGH);
    digitalWrite(CONFIG_MOTOR_B_DIR, LOW);
    analogWrite(CONFIG_MOTOR_A, m_speed1);
    analogWrite(CONFIG_MOTOR_B, m_speed2);
    if (logmodus)
      RexPrintf((char *) "\nSet Dir to BACKWARD");
    direc = '-';
    break;
  case 'l': // digitalWrite(CONFIG_MOTOR_A_DIR, HIGH); digitalWrite(CONFIG_MOTOR_B_DIR, LOW);
    //      m_speed1 = set_motor_speed(m_speed1, 100);
    m_speed2 = set_motor_speed(m_speed2, -50);
    analogWrite(CONFIG_MOTOR_A, m_speed1);
    analogWrite(CONFIG_MOTOR_B, m_speed2);
    if (logmodus)
      RexPrintf((char *) "\nSet Dir to LEFT");
    break;
  case 'r': // digitalWrite(CONFIG_MOTOR_A_DIR, LOW); digitalWrite(CONFIG_MOTOR_B_DIR, HIGH);
    m_speed1 = set_motor_speed(m_speed1, -50);
    //     m_speed2 = set_motor_speed(m_speed2, 100);
    analogWrite(CONFIG_MOTOR_A, m_speed1);
    analogWrite(CONFIG_MOTOR_B, m_speed2);
    if (logmodus)
      RexPrintf((char *) "\nSet Dir to RIGHT");
    break;
  case 's':
    analogWrite(CONFIG_MOTOR_A, 0);
    analogWrite(CONFIG_MOTOR_B, 0);
    RexPrintf((char *) "\nMotor Stop");
    break;
  //    case '+' :m_speed+=50; if(m_speed > 1024) m_speed=1024; if(logmodus) RexPrintf((char *) "\rSet Speed to %d",m_speed); analogWrite(CONFIG_MOTOR_A,set_motor1_speed(m_speed+50)); analogWrite(CONFIG_MOTOR_B,set_motor2_speed(m_speed+50); break;
  //    case '-' :m_speed-=50; if(m_speed < 0) m_speed=0; if(logmodus) RexPrintf((char *) "\rSet Speed to %d",m_speed); analogWrite(CONFIG_MOTOR_A,set_motor1_speed(m_speed-50)); analogWrite(CONFIG_MOTOR_B,set_motor2_speed(m_speed-50));  break;
  default:
    if (logmodus)
      RexPrintf((char *) "Unknown Motorcommand");
    break;
  }
  if (direc == '+')
  {
    m_speed1 = set_motor_speed(m_speed1, 50);
    m_speed2 = set_motor_speed(m_speed2, 50);
    if (logmodus)
      RexPrintf((char *) "\rSet Speed to %d  %d", m_speed1, m_speed2);
    analogWrite(CONFIG_MOTOR_A, m_speed1);
    analogWrite(CONFIG_MOTOR_B, m_speed2);
  }
  else if (direc == '-')
  {
    m_speed1 = set_motor_speed(m_speed1, -50);
    m_speed2 = set_motor_speed(m_speed2, -50);
    if (logmodus)
      RexPrintf((char *) "\rSet Speed to %d  %d", m_speed1, m_speed2);
    analogWrite(CONFIG_MOTOR_A, m_speed1);
    analogWrite(CONFIG_MOTOR_B, m_speed2);
  }
}
#if (USE_SERVO)
// OPen for Gewächshaus , uses Servo
void open_window(int pos)
{
  if (pos > servo_max)
    pos = servo_max;
  if (pos < servo_min)
    pos = servo_min;
  servopos = pos;
  servo_smoothpos(servopos);
  RexPrintf((char *) "Servo set POS :");
  RexPrintf(servopos);
  sensor_has_changed = CONFIG_HAS_SERVO;
}
#endif