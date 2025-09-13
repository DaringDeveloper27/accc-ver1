// ADAPTIVE CRUISE CONTROL CAR
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Motor and Ultrasonic Sensor
// Motor A
const int IN1 = 10;
const int IN2 = 11;
const int EN1 = 5;

// Motor B
const int IN3 = 12;
const int IN4 = 13;
const int EN2 = 6;

const int trig = A2, echo = A1;

// Defining the distance targets in cm
int stopDistance = 10;
int slowDistance = 30;
// Defining the normal motor speed
int maxSpeed = 255;

void setup() {
  // Motor 1 setup
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(EN1, OUTPUT);

  // Motor 2 setup
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(EN2, OUTPUT);

  // Ultrasonic Sensor Setup
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  // LCD setup
  lcd.init();
  lcd.backlight();
}

void loop() {
  float distance = getDistance();

  lcd.setCursor(0, 0);
  lcd.print("Distance: ");
  lcd.print(distance);
  lcd.print(" cm");
  
  // Adaptive Cruise Control Car Logic
  if(distance < stopDistance){
    // if distance is too close, stop the car
    stopCar();
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Car Stopped");
  } else if(distance < slowDistance){
    // if distance is a little close, slow down the car
    int speed = map(distance, stopDistance, slowDistance, 0, 150);
    moveForward(speed);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Car Slowed");
  } else {
    // else, move at forward speed
    moveForward(maxSpeed);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Car Max");
  }
  delay(50);
}


void moveForward(int speed){
  // Motor A
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(EN1, speed);

  // Motor B
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(EN2, speed);
}

void stopCar(){
  // Stop the car
  analogWrite(EN1, 0);
  analogWrite(EN2, 0);
}

float getDistance(){
  // Using Ultrasonic sensor to calculate the distance
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);
  long duration = pulseIn(echo, HIGH);
  float dist = (duration * 0.0344) / 2;
  return dist; 
}