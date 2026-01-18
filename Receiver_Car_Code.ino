// RLR INVENTIONS
// ESPNOW CAR Receiver Code 

#include <WiFi.h>
#include <esp_now.h>

// Motor pins
#define ENA 32
#define IN1 12
#define IN2 14

#define ENB 33
#define IN3 27
#define IN4 26

int joyX = 0;
int joyY = 0;

typedef struct struct_message {
  int x;
  int y;
} struct_message;

struct_message incomingData;

// ---------------- ESP-NOW callback ----------------
void onDataReceived(const esp_now_recv_info *info, const uint8_t *data, int data_len) {
  memcpy(&incomingData, data, sizeof(incomingData));

  Serial.print("Received -> X: ");
  Serial.print(incomingData.x);
  Serial.print(" | Y: ");
  Serial.println(incomingData.y);

  joyX = incomingData.x;
  joyY = incomingData.y;
}

// ---------------- Motor Control ----------------
void moveCar(int x, int y) {

  // Forward
  if (y > 1950) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    int speed = map(y, 1950, 4095, 0, 255);
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
    Serial.print("Forward");
    Serial.print("  ");
    Serial.print("Speed:");
    Serial.println(speed);
  }

  // Backward
  else if (y < 1825) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    int speed = map(y, 1825, 0, 0, 255);
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
    Serial.print("Backward");
    Serial.print("  ");
    Serial.print("Speed:");
    Serial.println(speed);
  }



  // Right turn
   else if (x > 1925) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    int speed = map(x, 1600, 4095, 0, 255);
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
    Serial.print("Right");
    Serial.print("  ");
    Serial.print("Speed:");
    Serial.println(speed);
  }

  // Left turn
  else if (x < 1825) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    int speed = map(x, 1400, 0, 0, 255);
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
    Serial.print("Left");
    Serial.print("  ");
    Serial.print("Speed:");
    Serial.println(speed);
  }
    // Stop Y
  else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
    analogWrite(ENA, 0);
    analogWrite(ENB, 0);
  }
}

void setup() {
  Serial.begin(115200);

  // Motor pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // ESP-NOW setup
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed!");
    return;
  }

  esp_now_register_recv_cb(onDataReceived);

  Serial.println("Receiver ready...");
}

void loop() {
  moveCar(joyX, joyY);
}
