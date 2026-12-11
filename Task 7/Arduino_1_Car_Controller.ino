#include <SoftwareSerial.h>
SoftwareSerial link(2, 3);
const int red=9, yellow=7, green=5, trig=11, echo=12;
enum State { CAR_GREEN, CAR_YELLOW, WAIT_CLEAR, PED_GREEN, ALL_RED };
State state=CAR_GREEN;
unsigned long stateTime=0, lastMeasure=0, lastSend=0;
const int speedGreen=4, speedYellow=6, speedRed=8;
const float greenLimit=20.0, redLimit=60.0, safeDistance=50.0;
const int samples=8;
float speedValues[samples]={0};
int speedIndex=0, speedCount=0;
float distance=-1, previousDistance=-1, speed=0;
unsigned long previousTime=0;
bool speedValid=false;
bool request=false;
float measureDistance() {
  digitalWrite(trig, LOW); delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  unsigned long duration=pulseIn(echo,HIGH,30000);
  if(duration==0) return -1;
  return duration*0.0343/2;
}
void updateSpeed(float d, unsigned long now) {
  if(d<0) {
    previousDistance=-1; speedCount=0; speedIndex=0;
    speedValid=false; speed=0;
  } else {
    if(previousDistance>=0 && now!=previousTime) {
      float seconds=(now-previousTime)/1000.0;
      speedValues[speedIndex]=(previousDistance-d)/seconds;
      speedIndex=(speedIndex+1)%samples;
      if(speedCount<samples) speedCount++;
      float sum=0;
      for(int i=0;i<speedCount;i++) sum+=speedValues[i];
      speed=sum/speedCount;
      if(speed<0) speed=0;
      speedValid=true;
    }
    previousDistance=d; previousTime=now;
  }
  digitalWrite(speedGreen,speedValid && speed<greenLimit);
  digitalWrite(speedYellow,speedValid && speed>=greenLimit && speed<=redLimit);
  digitalWrite(speedRed,speedValid && speed>redLimit);
}
void carLights(bool r,bool y,bool g) {
  digitalWrite(red,r); digitalWrite(yellow,y); digitalWrite(green,g);
}
void changeState(State next) { state=next; stateTime=millis(); }
void setup() {
  pinMode(red,OUTPUT); pinMode(yellow,OUTPUT); pinMode(green,OUTPUT);
  pinMode(speedGreen,OUTPUT); pinMode(speedYellow,OUTPUT); pinMode(speedRed,OUTPUT);
  pinMode(trig,OUTPUT); pinMode(echo,INPUT);
  Serial.begin(9600); link.begin(9600); carLights(0,0,1);
}
void loop() {
  unsigned long now=millis();
  while(link.available()) if(link.read()=='R') request=true;
  if(now-lastMeasure>=100) {
    lastMeasure=now; distance=measureDistance();
    updateSpeed(distance,now);
    Serial.print("Distance: ");
    if(distance<0) Serial.print("No echo");
    else { Serial.print(distance); Serial.print(" cm"); }
    Serial.print(" | Speed: ");
    if(speedValid) {
      Serial.print(speed); Serial.print(" cm/s");
      Serial.println(speed<greenLimit ? " | GREEN" : speed<=redLimit ? " | YELLOW" : " | RED");
    } else Serial.println("Unavailable");
  }
  bool safe=distance>safeDistance && speedValid && speed<=redLimit;
  now=millis();
  switch(state) {
    case CAR_GREEN:
      carLights(0,0,1);
      if(request) { request=false; changeState(CAR_YELLOW); } break;
    case CAR_YELLOW:
      carLights(0,1,0);
      if(now-stateTime>=2000) changeState(WAIT_CLEAR); break;
    case WAIT_CLEAR:
      carLights(1,0,0);
      if(safe && now-stateTime>=1000) changeState(PED_GREEN); break;
    case PED_GREEN:
      carLights(1,0,0);
      if(!safe || now-stateTime>=5000) changeState(ALL_RED); break;
    case ALL_RED:
      carLights(1,0,0);
      if(now-stateTime>=1500) changeState(CAR_GREEN); break;
  }
  if(now-lastSend>=100) {
    lastSend=now; link.write(state==PED_GREEN && safe ? 'G':'S');
  }
}
