#include <DHT11.h>
DHT11 dht11(2);

const int led_cold = 6;
const int led_hot = 5;
const int led_cool =7;

int want = 32;

void setup() 
{
    Serial.begin(9600);
    pinMode(7,OUTPUT);
    pinMode(6,OUTPUT);
    pinMode(5,OUTPUT);
  
  pinMode(9, OUTPUT);
}

void loop() 
{
   dht11sens();
}

void dht11sens()
{

    int temperature = dht11.readTemperature();
    if (temperature != DHT11::ERROR_CHECKSUM && temperature != DHT11::ERROR_TIMEOUT) {
        Serial.print("Temperature: ");
        Serial.print(temperature);
        Serial.println(" °C");
        digitalWrite(led_cool,HIGH);
    } else 
    {
        error();
    }
}

void hot()
{

}

void cold()
{

}

void error()
{
  if(temperature != 253 || temp !=255) {Serial.println(DHT11::getErrorString(temperature));}
  else {digitalWrite(12,HIGH);}
}


void loop()
{
  float temperatureC = (voltage - 0.5) * 100;z

  int motorSpeed;

  if (temperatureC >= 27)
    motorSpeed = 150;     // slow
  else if (temperatureC >= 24)
    motorSpeed = 255;    // medium
  else
    motorSpeed = 80;    // fast

  analogWrite(9, motorSpeed);

  Serial.println(temperatureC);
  delay(500);
}