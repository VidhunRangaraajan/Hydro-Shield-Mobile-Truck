// hydro_shield_mobile_truck.ino
// Description:  
// Author: Vidhun Rangaraajan J
// Website: https://www.vidhun.com
// Github: https://github.com/VidhunRangaraajan
// Repository: https://github.com/VidhunRangaraajan/Hydro-Shield-Mobile-Truck
// Requirements: Given in requirements.md file in the repository.
// To Do: -

#define BLYNK_TEMPLATE_ID "TMPL3I2wUV9RY"
#define BLYNK_TEMPLATE_NAME "Cover"
#define BLYNK_AUTH_TOKEN "u2F7P4dMLdyfFdi7BYCPYzx8wGdld8IC"

#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
const int Rain = D1;
const int Eye = D2;
const int trigPin = D3; 
const int echoPin = D4; 
const int R1 = D5;
const int R2 = D6;
const int Alarm = D8;

#define WIFI_LED      16
long duration;
int distance;
long previousMillis = 0;
long interval = 2000; //Read sensor each 2 seconds
bool isconnected = false;
char auth[] = "u2F7P4dMLdyfFdi7BYCPYzx8wGdld8IC"; //Auth code sent via Email
char ssid[] = "phoenixiot1234";
char pass[] = "phoenixiot1234";
BlynkTimer timer;

void setup() {

pinMode(trigPin, OUTPUT); // Sets the trigPin as an Output
pinMode(echoPin, INPUT); 
pinMode (R1,OUTPUT);// Sets the echoPin as an Input
pinMode (R2,OUTPUT);
pinMode (Alarm,OUTPUT);
pinMode (Rain,INPUT_PULLUP);
pinMode (Eye,INPUT_PULLUP);
pinMode(WIFI_LED, OUTPUT);
digitalWrite(WIFI_LED, HIGH);
Serial.begin(9600);
digitalWrite(Alarm,LOW);

  Blynk.begin(auth, ssid, pass);
   timer.setInterval(2000L, checkBlynkStatus);
    Blynk.config(auth);
  delay(1000);
}

void checkBlynkStatus() { // called every 2 seconds by SimpleTimer
  getSensorData();
  isconnected = Blynk.connected();
  if (isconnected == true) {
    digitalWrite(WIFI_LED, LOW);
    sendSensorData();
    //Serial.println("Blynk Connected");
  }
  else{
    digitalWrite(WIFI_LED, HIGH);
    Serial.println("Blynk Not Connected");
  }
}
void getSensorData()
{

  }
void sendSensorData()
{  

}
void loop() {

digitalWrite(trigPin, LOW);
delayMicroseconds(2);

// Sets the trigPin on HIGH state for 10 micro seconds
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);

// Reads the echoPin, returns the sound wave travel time in microseconds
duration = pulseIn(echoPin, HIGH);

// Calculating the distance
distance= duration*0.034/2;
// Prints the distance on the Serial Monitor
Serial.print("Distance: ");
Serial.println(distance);

if (distance<50)
{
 Blynk.logEvent("Alert", " Low Distance");
  digitalWrite(R1,LOW);
digitalWrite(R2,LOW);
  digitalWrite(Alarm,HIGH);
  delay(5000);

  }
 else if (digitalRead(Eye)==0)
  {
     Blynk.logEvent("Alert", " Driver Sleep");
      digitalWrite(R1,LOW);
digitalWrite(R2,LOW);
  digitalWrite(Alarm,HIGH);
  delay(5000);
  }
   else if (digitalRead(Rain)==0)
  {
     Blynk.logEvent("Alert", "Rain Detected");
     
  digitalWrite(Alarm,HIGH);
  }
  
else
  {
    digitalWrite(Alarm,LOW);
digitalWrite(R2,LOW);
 digitalWrite(R1,HIGH); 
digitalWrite(R2,LOW);
delay(3000);
digitalWrite(R1,LOW);
digitalWrite(R2,LOW);
delay(500);
 digitalWrite(R2,HIGH); 
digitalWrite(R1,LOW);
delay(3000);
digitalWrite(R1,LOW);
digitalWrite(R2,LOW);
delay(500);

    }
   
}