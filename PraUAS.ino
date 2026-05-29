#include <Servo.h>

int led_1 = 2 ;
int led_2 = 3 ;

const int trigPin = 9   ;
const int echoPin = 10  ;

int potPin = A4;
int val, potVal;

Servo myservo;

float duration, distance;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(led_1, OUTPUT);
  pinMode(led_2, OUTPUT);

  myservo.attach(6);
  
}

void loop() {
  // put your main code here, to run repeatedly:
  potVal = analogRead(potPin);   

  val = map(potVal, 0, 1023, 0, 180);     

  myservo.write(val);

  Serial.print("Servo Value: ");
  Serial.println(val);                

  if (potVal > 10) {
    digitalWrite(led_2, HIGH);
  } else {
    digitalWrite(led_2, LOW);
  }

  delay(15);

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distance = (duration*.0343)/2;

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance < 10) {   // kurang dari 10 cm
    digitalWrite(led_1, HIGH);
  } else {
    digitalWrite(led_1, LOW);
  }

  delay(100);

}
