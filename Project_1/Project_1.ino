#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <Servo.h>
#include <Wire.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo door;
int pos=0;  

const int TrigPin = 2;
const int EchoPin = 3;
const int ledPin = 13;
//const int servoPin = 12;

//const int D = 20; //ultrasonic sensor reads only within 4cm

const String Password = "1234";

String input = "";
String Passkey = "";

int attemptsLeft = 3;

SoftwareSerial BT(10, 11); // Rx-10, Tx-11

void setup() {
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
  pinMode(TrigPin, OUTPUT);
  pinMode(EchoPin, INPUT);
  pinMode(ledPin, OUTPUT);

  door.attach(12);
  door.write(pos); // initial position

  BT.begin(9600);
}

void loop() {
  digitalWrite(TrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(TrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(TrigPin, LOW);
  
  float duration = pulseIn(EchoPin, HIGH);
  int distance = duration * 0.034 / 2;
  delay(1000);
  //return distance;
  Serial.println(distance);

  if (distance <= 20) {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Enter Password");
    delay(1000);
    lcd.clear();

    input = "";
    while (true)
   {
      if (BT.available()) 
      {
        Passkey = BT.readStringUntil('\n');
        lcd.print(Passkey);
         if (Passkey) 
          {
           lcd.print(Passkey);
           input += Passkey;
          }

         lcd.clear();
         lcd.print("its you: ");
         lcd.setCursor(0, 1);
         lcd.print(input);
         delay(2000);

        if (input == Password) {
          lcd.clear();
          lcd.print("Password is correct");
          BT.println("Door Open");
          digitalWrite(ledPin, HIGH);
          door.write(90);
          delay(3000);
          door.write(0);
          lcd.clear();
          break; // Exit loop
        } else {
          attemptsLeft--;
          lcd.clear();
          if (attemptsLeft > 0) {
            lcd.print(attemptsLeft);
            lcd.print(" Attempts Left");
            digitalWrite(ledPin, LOW);
            door.write(0);
            input = "";
          } else {
            lcd.print("RESET or RESTART");
            digitalWrite(ledPin, LOW);
            door.write(0);
           while (true); 
          }
          delay(2000);
          lcd.clear();
        }
      }
    }
  }
}
