#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"
#define DHTPIN 4
#define DHTTYPE DHT11

LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x3F, 16 column and 2 rows
DHT dht(DHTPIN, DHTTYPE);
#define sensorPin A0

#define servo 12

long initial_time = millis();

void setup() {
  dht.begin();
  lcd.init();         // initialize the lcd
  lcd.backlight();    // Turn on the LCD screen backlight

  Serial.begin(9600);

}

void loop() {
  while (1==1)
  {
    long final_time = millis();
    long time_to_start = final_time - initial_time;

    delay(200); 
    float humi  = dht.readHumidity();    // read humidity
    float tempC = dht.readTemperature(); // read temperature

    lcd.clear();
    // check if any reads failed
    
    if (isnan(humi) || isnan(tempC)) {
      lcd.setCursor(0, 0);
      lcd.print("Failed");
    } else {
      lcd.setCursor(0, 0);  // start to print at the first row
      lcd.print("Temp: ");
      lcd.print(tempC);     // print the temperature
      lcd.print((char)223); // print ° character
      lcd.print("C");

      lcd.setCursor(0, 1);  // start to print at the second row
      lcd.print("Humi: ");
      lcd.print(humi-20);      // print the humidity
      lcd.print("%");
    }

    if (time_to_start >= 22000)
    {
      lcd.clear();
      for (int angle = 0; angle <= 70; angle += 5)  {
        servoPulse(servo, angle);
        }
      Serial.print("Analog output: ");
      Serial.println(readSensor());

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Soil Water");
      lcd.setCursor(0, 1);  
      lcd.print(readSensor());
      lcd.print("%");
      delay(4000);
      lcd.clear();
      for (int angle = 70; angle >= 0; angle -= 5)  {
        servoPulse(servo, angle);
        }

      initial_time = millis();
    }
      
  }
    
}

int readSensor() {
  int sensorValue = analogRead(sensorPin);  // Read the analog value from sensor
  int outputValue = map(sensorValue, 0, 1023, 255, 0); // map the 10-bit data to 8-bit data
  return outputValue/2;             // Return analog moisture value
}

void servoPulse (int pin, int angle)
{
 int pwm = (angle*11) + 500;      // Convert angle to microseconds
 digitalWrite(pin, HIGH);
 delayMicroseconds(pwm);
 digitalWrite(pin, LOW);
 delay(50); // Refresh cycle of servo
}  