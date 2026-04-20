#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 3
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27,16,2);

int ledFault = 8;
int ledNormal = 9;

void setup() {
  pinMode(ledFault, OUTPUT);
  pinMode(ledNormal, OUTPUT);

  dht.begin();

  lcd.init();
  lcd.backlight();
}

void loop() {
  float temp = dht.readTemperature();

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Temp:");
  lcd.print(temp);

  if(temp > 35) {
    digitalWrite(ledFault, HIGH);
    digitalWrite(ledNormal, LOW);

    lcd.setCursor(0,1);
    lcd.print("Status:FAULT");

    delay(500);
    digitalWrite(ledFault, LOW);
    delay(500);
  } else {
    digitalWrite(ledFault, LOW);
    digitalWrite(ledNormal, HIGH);

    lcd.setCursor(0,1);
    lcd.print("Status:NORMAL");

    delay(1000);
  }
}
