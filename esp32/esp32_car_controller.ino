/**
 * 2. PHẦN WEB & LẬP TRÌNH (Chạy local trên ESP32)
 * 2.3. Giao diện Web tay cầm điều khiển xe ô tô (HTML / CSS / JS)
 *
 * Phần cứng tương thích: ESP32 + Module cầu H L298N (hoặc TB6612FNG)
 * Mặc định phát Wi-Fi Access Point:
 *   - SSID: ESP32_RC_CAR
 *   - PASS: 12345678
 *   - IP Web Tay Cầm: http://192.168.4.1
 */

#include <WiFi.h>
#include <WebServer.h>
#include "web_ui.h"

const char* AP_SSID = "ESP32_RC_CAR";
const char* AP_PASS = "12345678";

// Chân điều khiển cầu H L298N
const int PIN_ENA = 14; // PWM Kênh Trái
const int PIN_IN1 = 27;
const int PIN_IN2 = 26;
const int PIN_IN3 = 25;
const int PIN_IN4 = 33;
const int PIN_ENB = 32; // PWM Kênh Phải

// Cấu hình xung PWM (8-bit: 0 - 255, tần số 5 kHz)
const int PWM_FREQ = 5000;
const int PWM_RESOLUTION = 8;

WebServer server(80);
int currentPwm = 180;
String currentDir = "S";

void applyMotorPwm(int leftPwm, int rightPwm) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_ENA, leftPwm);
  ledcWrite(PIN_ENB, rightPwm);
#else
  ledcWrite(0, leftPwm);
  ledcWrite(1, rightPwm);
#endif
}

void driveMotors(const String& dir, int pwm) {
  pwm = constrain(pwm, 0, 255);
  int turnInnerPwm = (pwm * 65) / 100;

  if (dir == "F") { // Tiến
    digitalWrite(PIN_IN1, HIGH); digitalWrite(PIN_IN2, LOW);
    digitalWrite(PIN_IN3, HIGH); digitalWrite(PIN_IN4, LOW);
    applyMotorPwm(pwm, pwm);
  } else if (dir == "B") { // Lùi
    digitalWrite(PIN_IN1, LOW);  digitalWrite(PIN_IN2, HIGH);
    digitalWrite(PIN_IN3, LOW);  digitalWrite(PIN_IN4, HIGH);
    applyMotorPwm(pwm, pwm);
  } else if (dir == "L") { // Rẽ Trái tại chỗ
    digitalWrite(PIN_IN1, LOW);  digitalWrite(PIN_IN2, HIGH);
    digitalWrite(PIN_IN3, HIGH); digitalWrite(PIN_IN4, LOW);
    applyMotorPwm(turnInnerPwm, pwm);
  } else if (dir == "R") { // Rẽ Phải tại chỗ
    digitalWrite(PIN_IN1, HIGH); digitalWrite(PIN_IN2, LOW);
    digitalWrite(PIN_IN3, LOW);  digitalWrite(PIN_IN4, HIGH);
    applyMotorPwm(pwm, turnInnerPwm);
  } else { // Dừng (STOP)
    digitalWrite(PIN_IN1, LOW);  digitalWrite(PIN_IN2, LOW);
    digitalWrite(PIN_IN3, LOW);  digitalWrite(PIN_IN4, LOW);
    applyMotorPwm(0, 0);
  }
}

void sendCorsHeaders() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Cache-Control", "no-store");
}

void handleRoot() {
  sendCorsHeaders();
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}

void handleAction() {
  if (server.hasArg("dir")) {
    currentDir = server.arg("dir");
    currentDir.toUpperCase();
  }
  if (server.hasArg("pwm")) {
    int p = server.arg("pwm").toInt();
    if (currentDir != "S") {
      currentPwm = constrain(p, 0, 255);
    }
  }

  int active = (currentDir == "S") ? 0 : currentPwm;
  driveMotors(currentDir, active);

  sendCorsHeaders();
  String json = "{\"ok\":true,\"dir\":\"" + currentDir + "\",\"pwm\":" + String(active) + "}";
  server.send(200, "application/json", json);
}

void handlePwm() {
  if (server.hasArg("val")) {
    currentPwm = constrain(server.arg("val").toInt(), 0, 255);
    if (currentDir != "S") {
      driveMotors(currentDir, currentPwm);
    }
  }
  sendCorsHeaders();
  String json = "{\"ok\":true,\"pwm\":" + String(currentPwm) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);

#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_ENA, PWM_FREQ, PWM_RESOLUTION);
  ledcAttach(PIN_ENB, PWM_FREQ, PWM_RESOLUTION);
#else
  ledcSetup(0, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(PIN_ENA, 0);
  ledcSetup(1, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(PIN_ENB, 1);
#endif

  driveMotors("S", 0);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("ESP32 AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/action", HTTP_GET, handleAction);
  server.on("/pwm", HTTP_GET, handlePwm);
  server.begin();
}

void loop() {
  server.handleClient();
}
