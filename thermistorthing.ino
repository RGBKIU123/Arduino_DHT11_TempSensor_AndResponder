#include <DHT11.h>
DHT11 dht11(2);

int ThermistorPin = 0;
int Vo;
float R1 = 10000;
float logR2, R2, T;
float c1 = 1.009249522e-03, c2 = 2.378405444e-04, c3 = 2.019202697e-07;

void setup() {
Serial.begin(9600);
}

void loop() {

  Vo = analogRead(ThermistorPin);

  R2 = R1 * (1023.0 / (float)Vo - 1.0);
  logR2 = log(R2);

  T = 1.0 / (c1 + c2*logR2 + c3*pow(logR2,3));
  T = T - 273.15;

  Serial.print("Thermistor Temperature: ");
  Serial.print(T+3);
  Serial.println(" °C");

  DH21();

  Serial.println("----------------");

  delay(2000);
}

void DH21()
{
  int temperature = 0;
    int humidity = 0;
    int result = dht11.readTemperatureHumidity(temperature, humidity);
    if (result == 0) {
        Serial.print("Temperature: ");
        Serial.print(temperature);
        Serial.println(" °C");
    } 
    else {
    Serial.println(DHT11::getErrorString(result));
    }
}