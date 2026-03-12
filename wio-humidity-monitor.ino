/*
Humidity Monitor Using Blynk
*/

#define BLYNK_TEMPLATE_ID "Template ID"
#define BLYNK_TEMPLATE_NAME "Template Name"
#define BLYNK_AUTH_TOKEN "Auth Token"

#include <WiFi.h>
#include <BlynkSimpleWioTerminal.h>
#include <Wire.h>
#include <DHT20.h>
#include "Ultrasonic.h"

// WiFi connect
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "WiFi Name";
char pass[] = "WiFi Password";

// Blynk Variables
#define VPIN_HUMIDITY       V0   // Humidity Sensor
#define VPIN_TEMPERATURE    V1   // Temperature Sensor
#define VPIN_LED            V2   // Led intensity
#define VPIN_ULTRASONIC     V3   // Ultrasonic Value
#define VPIN_SLIDER         V4   // Slider Value
#define VPIN_BUZZER         V5   // Buzzer Switch

BlynkTimer timer;

// Wio Terminal Variables
#define BUZZER_PIN WIO_BUZZER
#define TRIG_PIN 0
#define ECHO_PIN 1

// Other definitions
DHT20 dht;
Ultrasonic ultrasonic(0);

// Other Variables
int tempo = 300;
int sliderValue = 0;
int buzzerState = 0;

// Functions
void playTone(int tone, int duration);

// Buzzer Control
BLYNK_WRITE(VPIN_BUZZER) {
  buzzerState = param.asInt(); // 0 or 1
}

// Slider Control
BLYNK_WRITE(VPIN_SLIDER) {
  sliderValue = param.asInt();
}

void setup() {
  randomSeed(analogRead(0));
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Blynk.config(auth);
  Blynk.connect();
  Wire.begin();
  dht.begin();

  // Run every 0.1 second
  timer.setInterval(100L, update_sensors);
}

void loop() {
  Blynk.run();
  timer.run();
}


void update_sensors()
{
  // TEMPERATURE AND HUMIDITY
  dht.read();
  float humidity = dht.getHumidity();
  float temperature = dht.getTemperature();

  Serial.print(humidity);
  Serial.print(", ");
  Serial.println(temperature);

  // Send to Blynk
  Blynk.virtualWrite(VPIN_TEMPERATURE, temperature);
  Blynk.virtualWrite(VPIN_HUMIDITY, humidity);

  // ULTRASONIC
  float distanceCm = ultrasonic.MeasureInCentimeters(); // two measurements should keep an interval

  Serial.println(distanceCm);
  Blynk.virtualWrite(VPIN_ULTRASONIC, distanceCm);

  // LED
  if (distanceCm < 10) {
    Blynk.virtualWrite(VPIN_LED, sliderValue);
  } else {
    Blynk.virtualWrite(VPIN_LED, 0);
  }

  // BUZZER
  if (buzzerState == 1){
    int randomValue = random(500, 1001);
    playTone(randomValue, 100);
  }
}

void playTone(int tone, int duration) {
  for (long i = 0; i < duration * 1000L; i += tone * 2) {
      digitalWrite(BUZZER_PIN, HIGH);
      delayMicroseconds(tone);
      digitalWrite(BUZZER_PIN, LOW);
      delayMicroseconds(tone);
  }
}