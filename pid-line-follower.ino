#include <L298N.h>


#define lpwm 10
#define rpwm 11
#define led 13

int serial = 0;

// Left sensor
int s1 = 0;
int s2 = 0;
// Middle sensors
int s3 = 0;
// Right sensors
int s4 = 0;
int s5 = 0;

int spd = 100;
int spd_l = 120;
int spd_r = 120;

const int lmf = A1;
const int lmb = A0;
const int rmb = A3;
const int rmf = A2;

L298N motor1(lpwm, lmf, lmb);
L298N motor2(rpwm, rmf, rmb);

long initial_time = millis();

int lastError = 0;
int error;
float P =0;
float I =0;
float D =0;

float Kp = 13; // dummy
float Ki = 0; //dummy
float Kd = 50; //(Kp-1)*10

const uint8_t basespeeda = 90;
const uint8_t basespeedb = 90;

long delta_t = 3;
long final_delta_t = 0;
long initial_delta_t = 0;

void setup()
 {
  Serial.begin(115200);

  // for (int i=2; i<= 9; i++)
  //   pinMode(i, INPUT);

  pinMode(6, INPUT);
  pinMode(8, INPUT);
  pinMode(9, INPUT);
  pinMode(4, INPUT);
  pinMode(5, INPUT);

  pinMode(A1, OUTPUT);
  pinMode(A0, OUTPUT);
  pinMode(A3, OUTPUT);
  pinMode(A2, OUTPUT);

  pinMode(lpwm, OUTPUT);
  pinMode(rpwm, OUTPUT);
}

void loop() 
{

  initial_delta_t = millis();

  s1 = digitalRead(6);
  s2 = digitalRead(8);
  s3 = digitalRead(9);
  s4 = digitalRead(4);
  s5 = digitalRead(5);


  if ((s1 == 1)&&(s2 == 1)&&(s3 == 1)&&(s4 == 1)&&(s5 == 1))
  {
    // analogWrite(lpwm, spd);
    // analogWrite(rpwm, spd);
    // digitalWrite(rmf, HIGH);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, HIGH);
    // digitalWrite(lmb, LOW);
    error = 0;
  } 

  if ((s1 == 1)&&(s2 == 1)&&(s3 == 0)&&(s4 == 1)&&(s5 == 1))
  {
    // analogWrite(lpwm, spd);
    // analogWrite(rpwm, spd);
    // digitalWrite(rmf, HIGH);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, HIGH);
    // digitalWrite(lmb, LOW);
    error = 0;
  }

  if ((s1 == 1)&&(s2 == 0)&&(s3 == 1)&&(s4 == 1)&&(s5 == 1)){
    // analogWrite(lpwm, spd);
    // analogWrite(rpwm, spd_r);
    // digitalWrite(rmf, HIGH);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, LOW);
    // digitalWrite(lmb, LOW);
    error = 5;
  }

  if ((s1 == 0)&&(s2 == 1)&&(s3 == 1)&&(s4 == 1)&&(s5 == 1)){
    // analogWrite(lpwm, spd);
    // analogWrite(rpwm, spd_r);
    // digitalWrite(rmf, HIGH);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, LOW);
    // digitalWrite(lmb, HIGH);
    error = 10;
  }

  if ((s1 == 1)&&(s2 == 1)&&(s3 == 1)&&(s4 == 0)&&(s5 == 1)){
    // analogWrite(lpwm, spd_l);
    // analogWrite(rpwm, spd);
    // digitalWrite(rmf, LOW);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, HIGH);
    // digitalWrite(lmb, LOW);
    error = -5;
  }

  if ((s1 == 1)&&(s2 == 1)&&(s3 == 1)&&(s4 == 1)&&(s5 == 0)){
    // analogWrite(lpwm, spd_l);
    // analogWrite(rpwm, spd);
    // digitalWrite(rmf, LOW);
    // digitalWrite(rmb, HIGH);
    // digitalWrite(lmf, HIGH);
    // digitalWrite(lmb, LOW);
    error = -10;
  }

  if ((s1 == 1)&&(s2 == 1)&&(s3 == 0)&&(s4 == 0)&&(s5 == 1)){
    // analogWrite(lpwm, spd_l);
    // analogWrite(rpwm, spd);
    // digitalWrite(rmf, LOW);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, HIGH);
    // digitalWrite(lmb, LOW);
    error = -5;
  }

  if ((s1 == 1)&&(s2 == 0)&&(s3 == 0)&&(s4 == 1)&&(s5 == 1)){
    // analogWrite(lpwm, spd);
    // analogWrite(rpwm, spd_r);
    // digitalWrite(rmf, HIGH);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, LOW);
    // digitalWrite(lmb, LOW);
    error = 5;
  }

  if ((s1 == 0)&&(s2 == 0)&&(s3 == 0)&&(s4 == 1)&&(s5 == 1)){
    // analogWrite(lpwm, spd);
    // analogWrite(rpwm, spd_r);
    // digitalWrite(rmf, HIGH);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, LOW);
    // digitalWrite(lmb, LOW);
    error = 10;
  }

  if ((s1 == 1)&&(s2 == 1)&&(s3 == 0)&&(s4 == 0)&&(s5 == 0)){
    // analogWrite(lpwm, spd_l);
    // analogWrite(rpwm, spd);
    // digitalWrite(rmf, LOW);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, HIGH);
    // digitalWrite(lmb, LOW);
    error = -10;
  }

  if ((s1 == 0)&&(s2 == 0)&&(s3 == 0)&&(s4 == 0)&&(s5 == 0)){
    // digitalWrite(rmf, LOW);
    // digitalWrite(rmb, LOW);
    // digitalWrite(lmf, LOW);
    // digitalWrite(lmb, LOW);
    Stop();
  }

  // if (serial == 1)
  // {
    // Serial.print("Error: ");
    // Serial.println(error);
  // }

  PID(error);

  long final_time = millis();
  int time_to_stop = final_time - initial_time;


  if (time_to_stop >= 20000) {
    Stop();
    delay(10000);
    initial_time = millis();
  }
}

void PID(int error)
{

  //Serial.print("PID is called");

  P = error;
  I = I + error;
  D = error - lastError;
  
  int motorspeed = P*Kp + I*Ki + D*Kd; //calculate the correction
                                       //needed to be applied to the speed

  // int motorspeed = P*Kp; //calculate the correction
                                       //needed to be applied to the speed

  lastError = error;
  
  int rspeed = basespeeda + motorspeed;
  int lspeed = basespeedb - motorspeed;
  
  if (serial == 1)
  {
    Serial.print("Left Speed: ");
    Serial.println(lspeed);
    Serial.print("Right Speed: ");
    Serial.println(rspeed);
  }
  // if (motorspeeda > maxspeeda) 
  // {
  //   motorspeeda = maxspeeda;
  // }
  
  // if (motorspeedb > maxspeedb) 
  // {
  //   motorspeedb = maxspeedb;
  // }

  // if (motorspeeda < 0) 
  // {
  //   motorspeeda = 0;
  // }
  
  // if (motorspeedb < 0) 
  // {
  //   motorspeedb = 0;
  // } 
  //   // Forward
  //   analogWrite(lpwm, motorspeeda);
  //   analogWrite(rpwm, motorspeedb);
  //   digitalWrite(rmf, HIGH);
  //   digitalWrite(rmb, LOW);
  //   digitalWrite(lmf, HIGH);
  //   digitalWrite(lmb, LOW);

    if (rspeed > 130) 
      rspeed = 130;
    
    if (lspeed > 130) 
      lspeed = 130;
    
  if (rspeed < -130) 
      rspeed = -130;
    
  if (lspeed < -130) 
      lspeed = -130;
  if (serial == 1)
  { 
    Serial.print("Correction");
    Serial.println(motorspeed);
    Serial.print("P");
    Serial.println(motorspeed);
    Serial.print("I:");
    Serial.println(I);
    Serial.print("D");
    Serial.println(D);
    Serial.print("Last Error: ");
    Serial.println(lastError);
    
  }
  motor_drive(rspeed,lspeed);
}

void motor_drive(int right, int left){
  
  analogWrite(lpwm, left);
  analogWrite(rpwm, right);

  if (serial == 1)
  {
    Serial.print("Right: ");
    Serial.println(right);
    Serial.print("Left: ");
    Serial.println(left);
  }
  if(right>0)
  {
    digitalWrite(rmf, HIGH);
    digitalWrite(rmb, LOW);
    // analogWrite(rmf, right);   
    // analogWrite(rmb, 0);
   // Serial.print("Forward");    
  }
  else 
  {
    digitalWrite(rmf, LOW);
    digitalWrite(rmb, HIGH);
    // analogWrite(rmf, 0);
    // analogWrite(rmb, abs(right));
  }
  
  if(left>0)
  {
    digitalWrite(lmf, HIGH);
    digitalWrite(lmb, LOW);
    // analogWrite(lmf, left);
    // analogWrite(lmb, 0);
    // Serial.print("Forward");
  }
  else 
  {
    digitalWrite(lmf, LOW);
    digitalWrite(lmb, HIGH);
    // analogWrite(lmf, 0);


    // analogWrite(lmb, abs(left));
  }
  // if(right>0)
  // {
  //   motor2.setSpeed(left);
  //   motor2.forward();
  // }
  // else 
  // {
  //   motor2.setSpeed(left);
  //   motor2.backward();
  // }
  
 
  // if(left>0)
  // {
  //   motor1.setSpeed(right);
  //   motor1.forward();
  // }
  // else 
  // {
  //   motor1.setSpeed(right);
  //   motor1.backward();
  // }
}

// void forward() {
//     analogWrite(lpwm, spd);
//     analogWrite(rpwm, spd);
//     digitalWrite(rmf, HIGH);
//     digitalWrite(rmb, LOW);
//     digitalWrite(lmf, HIGH);
//     digitalWrite(lmb, LOW);
//     delay(10);
//   }

// void right() {
//     analogWrite(lpwm, spd);
//     analogWrite(rpwm, spd);
//     digitalWrite(rmf, LOW);
//     digitalWrite(rmb, HIGH);
//     digitalWrite(lmf, HIGH);
//     digitalWrite(lmb, LOW);
//     delay(10);
// }

// void left() {
//     analogWrite(lpwm, spd);
//     analogWrite(rpwm, spd);
//     digitalWrite(rmf, HIGH);
//     digitalWrite(rmb, LOW);
//     digitalWrite(lmf, LOW);
//     digitalWrite(lmb, HIGH);
//     delay(10);
// }

void Stop()
{
    analogWrite(lpwm, spd);
    analogWrite(rpwm, spd);
    digitalWrite(rmf, LOW);
    digitalWrite(rmb, LOW);
    digitalWrite(lmf, LOW);
    digitalWrite(lmb, LOW);
    digitalWrite(led, HIGH);
    delay(10);
}
