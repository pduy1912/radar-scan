#include <Servo.h>
Servo Ser;

#define btr A0
#define led 2
#define btn 12
#define trg 3
#define ech 6

void setup() {
  pinMode(btr, INPUT);
  pinMode(led, OUTPUT);
  pinMode(trg, OUTPUT);
  pinMode(ech, INPUT);
  pinMode(btn, INPUT); 
  Ser.attach(9);
  Serial.begin(9600);
}

void check() {
  float distance;
  unsigned long duration;

  digitalWrite(trg, LOW);
  delayMicroseconds(4);
  digitalWrite(trg, HIGH);
  delayMicroseconds(4);
  digitalWrite(trg, LOW);

  duration = pulseIn(ech, HIGH);
  distance = (duration * 0.0343) / 2;

  Serial.print("kc: ");
  Serial.println(distance);

  if (distance <= 150 && distance> 0) {
    digitalWrite(led, HIGH);
  } else {
    digitalWrite(led, LOW);
  }
}

void aut() {
  Ser.write(0);
  delay(1500);
  Ser.write(300);
  delay(1500);
}



void loop() {
  float goc = map(analogRead(btr), 0, 1023, 0, 300);
  int btnstate = digitalRead(btn);
  Serial.print(btnstate);
  delay(500);
  if (btnstate ==0) { 
    
    aut();
    delay(500);
    check();
  } else {
    Ser.write(goc);
    check();
  }
}
