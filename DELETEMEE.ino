#include <DHT11.h>
DHT11 dht11(4);
int ThermistorPin = 0;

int pm = 31;

int Vo;
float R1 = 10000;
float logR2, R2, T;
float c1 = 1.009249522e-03, c2 = 2.378405444e-04, c3 = 2.019202697e-07;

void setup() {
//(10,OUTPUT);
pinMode(2,OUTPUT);
Serial.begin(9600);
}

void  loop() {
  int temp = 0;
  int humi = 0;
  int result = dht11.readTemperatureHumidity(temp,humi);
  Vo = analogRead(ThermistorPin);

  R2 = R1 * (1023.0 / (float)Vo - 1.0);
  logR2 = log(R2);
  T = 1.0 / (c1 + c2*logR2 + c3*pow(logR2,3));
  T = T - 273.15;
  float pmvValue = pmv(T+3, temp, humi);

  if (result == 0) {
      //Thermistor
       /*Serial.print("Skin Temperature: "); Serial.print(T+3); Serial.print(" °C\n"); 
       //DHT11
       Serial.print("Temperature: ");   Serial.print(temp); Serial.print(" °C ");
       Serial.print("Humidity: "); Serial.print(humi); Serial.println(" %");*/
       
       //PMV & Reaction
       if(pmvValue > 0 && pmvValue <1)
       {Serial.println("  At comfort level\n");}
       if(pmvValue>=1)
       {Serial.println("Not comfortable  -Making colder\n");}
       else
       {Serial.println("Not comfortable  -Switching off\n"); digitalWrite(10,HIGH);}
       delay(3000);
    } 
    else 
    {
      Serial.println(DHT11::getErrorString(result));
    }
}

float pmv(float T_skin, float T_air, float H)
{
   int K_1 = 0.5; int V = 0.1;
   int K_2 = 0.3;

   int C_1 = (T_skin-T_air)* (1+(K_1*H));
   int C_2 = C_1/(1+(K_2*V));
   return C_2;
}
/*
void Gradual(int pin,int targetSpeed)
{
  static int currentSpeed = 0;   // remembers last speed

  if (currentSpeed < targetSpeed)
  {
    for(int i = currentSpeed; i <= targetSpeed; i++)
    {
      analogWrite(pin, i);
      delay(10);   // smoothness control
    }
  }
  else
  {
    for(int i = currentSpeed; i >= targetSpeed; i--)
    {
      analogWrite(pin, i);
      delay(10);
    }
  }

  currentSpeed = targetSpeed;
}*/