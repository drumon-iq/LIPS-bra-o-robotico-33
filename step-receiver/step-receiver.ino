/*
  Rui Santos & Sara Santos - Random Nerd Tutorials
  Complete project details at https://RandomNerdTutorials.com/esp-now-esp32-arduino-ide/  
  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files.
  The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
*/

#include <esp_now.h>
#include <WiFi.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

#define STEPS 200

// pin connections
const int dirPin = 27; // direction pin
const int stepPin = 26; // step pin

int direction = HIGH;

// Structure example to receive data
// Must match the sender structure
typedef struct struct_message {
    char a[32];
    int b;
    float c;
    bool d;
} struct_message;

typedef struct message_sensor {
  sensors_event_t a;
  sensors_event_t g;
  sensors_event_t temp;
} message_sensor;

// Create a struct_message called myData
struct_message myData;
message_sensor sensor_data;

void messageRecv(const uint8_t* mac, const uint8_t *incomingData, int len)
{
  memcpy(&sensor_data, incomingData, sizeof(sensor_data));

  Serial.print("Acceleration X: ");
  Serial.print(sensor_data.a.acceleration.x);
  Serial.print(", Y: ");
  Serial.print(sensor_data.a.acceleration.y);
  Serial.print(", Z: ");
  Serial.print(sensor_data.a.acceleration.z);
  Serial.println(" m/s^2");

  direction = (sensor_data.a.acceleration.y > 0) ? HIGH : LOW;

  Serial.print("Rotation X: ");
  Serial.print(sensor_data.g.gyro.x);
  Serial.print(", Y: ");
  Serial.print(sensor_data.g.gyro.y);
  Serial.print(", Z: ");
  Serial.print(sensor_data.g.gyro.z);
  Serial.println(" rad/s");

  Serial.print("Temperature: ");
  Serial.print(sensor_data.temp.temperature);
  Serial.println(" degC");

  Serial.println("");
}

// callback function that will be executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Bytes received: ");
  Serial.println(len);
  Serial.print("Char: ");
  Serial.println(myData.a);
  Serial.print("Int: ");
  Serial.println(myData.b);
  Serial.print("Float: ");
  Serial.println(myData.c);
  Serial.print("Bool: ");
  Serial.println(myData.d);
  Serial.println();
}
 
void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(esp_now_recv_cb_t(messageRecv));

  pinMode(dirPin, OUTPUT);
  pinMode(stepPin, OUTPUT);
  // set direction of rotation to clockwise
  digitalWrite(dirPin, direction);
}
 
void loop() {
    // take one step
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(2000);
    // pause before taking next step
    digitalWrite(stepPin, LOW);
    delayMicroseconds(2000);

  digitalWrite(dirPin, direction);
}
