#include <SoftwareSerial.h>
SoftwareSerial link(2,3);
const int red=10, green=5, ir=8;
bool previousDetection=false, permission=false;
unsigned long lastMessage=0;
void setup() {
  pinMode(red,OUTPUT); pinMode(green,OUTPUT); pinMode(ir,INPUT);
  Serial.begin(9600); link.begin(9600);
  digitalWrite(red,HIGH); digitalWrite(green,LOW);
}
void loop() {
  bool detected=digitalRead(ir)==LOW;
  if(detected && !previousDetection) {
    link.write('R'); Serial.println("Crossing requested");
  }
  previousDetection=detected;
  while(link.available()) {
    char message=link.read();
    if(message=='G'||message=='S') { permission=message=='G'; lastMessage=millis(); }
  }
  if(millis()-lastMessage>500) permission=false;
  digitalWrite(green,permission); digitalWrite(red,!permission);
}
