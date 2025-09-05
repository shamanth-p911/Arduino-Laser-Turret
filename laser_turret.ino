#include<Servo.h>
int led=2; //this is the green led pin 
int spin=4; // switch pin to turn on and off (red color button)
int state=0; // used for the toggle switch
int old=0; // state
int wnew; //state
int servopin=5;
int servo2pin=6;
int servo1angle;
int servo2angle;
int vxport=A0;
int vyport=A1;
int vxval;
int vyval;
Servo myservoone; 
Servo myservo2;
int intval;
int laserval;
void setup() {
  // put your setup 
pinMode(led,OUTPUT);
pinMode(spin,INPUT);
digitalWrite(spin,HIGH);
myservoone.attach(servopin);
myservo2.attach(servo2pin);
pinMode(vxport,INPUT);
pinMode(vyport,INPUT);
pinMode(A2,INPUT);
pinMode(11,OUTPUT);
Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly: 
  wnew=digitalRead(spin);
if(old==0 && wnew==1){
  if(state==0){
    digitalWrite(led,HIGH);
    
    state=1;
  }
  else{
    digitalWrite(led,LOW);
    state=0;
  }
}
if(state==1){
  vxval=analogRead(vxport);
vyval=analogRead(vyport);
servo1angle=(150./1023.)*vxval;
 myservoone.write(servo1angle);
servo2angle=(150./1023.)*vyval;
  myservo2.write(servo2angle);
intval=analogRead(A2);
laserval=(255./1023.)*intval;
analogWrite(11, laserval);
}
else if(state==0){
 myservoone.write(20);
  myservo2.write(10);
  digitalWrite(11,0);
}
old=wnew;
delay(100);
}
