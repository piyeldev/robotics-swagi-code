#include <WiFi.h>
#include <WebServer.h>
#include <HardwareSerial.h>
#include <string.h>

#define ledIndicator 0
#define waterPumpInSwitch 2
#define waterPumpOutSwitch 3 
#define waterSensor 1

// You can change network credentials here 
const char* ssid = "SWAGI BloomBot Team AMNHS";
const char* password = "password!=true";

// Create a web server object
WebServer server(80); // 80 for HTTP
HardwareSerial ArduinoSerial(1); // store the arduino serial communication line as a variable

void setup() {
  pinMode(waterPumpInSwitch, OUTPUT);
  pinMode(waterPumpOutSwitch, OUTPUT);
  ArduinoSerial.begin(9600, SERIAL_8N1, 20, 21);

  // computer serial (used for debugging)
  Serial.begin(115200);

  pinMode(ledIndicator, OUTPUT);

  if (!WiFi.softAP(ssid, password)) {
    log_e("Software-Enabled Access Point creation failed.");
    ESP.restart()
  } else {
    Serial.println("AP Created");
  }
  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);
  // Set up the web server to handle different routes

  server.on("/fwd", handleFwd);
  server.on("/bwd", handleBwd);
  server.on("/lft", handleLft);
  server.on("/ryt", handleRyt);
  server.on("/motOff", handleOff);

  server.on("/irrigate", handleIrrigateMsg);
  server.on("/irrigateOff", handleIrrigateOff);
  server.on("/pumpIn", handlePumpMsg);
  server.on("/pumpInOff", handlePumpOff);

  // Start the web server
  server.begin();
  Serial.println("HTTP server started");

  handleOff()
}

void loop() {
  // Handle incoming client requests
  server.handleClient();
  delay(0);
  Serial.println(senseWaterLevel(waterSensor));
}

int senseWaterLevel(uint8_t water_sensor_pin) {
  int water_sensor_readings = analogRead(water_sensor_pin);
  int level_percent = map(water_sensor_readings, 0, 4096, 0, 100);
  int level_percent_adjusted = map(level_percent, 16, 57, 0, 100);
  // Serial.println(level_percent); // for debugging
  return level_percent_adjusted;
}

void handleFwd() {
  handleCommsSend("F");
  digitalWrite(ledIndicator, HIGH);
  // Serial.println("FWD Triggered");
}
void handleBwd() {
  handleCommsSend("B");
  digitalWrite(ledIndicator, HIGH);
  // Serial.println("BWD Triggered");
}
void handleLft() {
  handleCommsSend("L");
  digitalWrite(ledIndicator, HIGH);
  // Serial.println("LFT Triggered");
}
void handleRyt() {
  handleCommsSend("R");
  digitalWrite(ledIndicator, HIGH);
  // Serial.println("RYT Triggered");
}
void handleOff() {
  handleCommsSend("O");
  digitalWrite(ledIndicator, LOW);
  // Serial.println("Released");
}

void handleIrrigateMsg() {
  Serial.println("irrigate");
  digitalWrite(waterPumpOutSwitch, HIGH);
}
void handleIrrigateOff() {
  Serial.println("irrigate off");
  digitalWrite(waterPumpOutSwitch, LOW);
}
void handlePumpMsg() {
  Serial.println("pump in");
  digitalWrite(waterPumpInSwitch, HIGH);
}
void handlePumpOff() {
  Serial.println("pump in off");
  digitalWrite(waterPumpInSwitch, LOW);
}

void handleCommsSend(char msg[]) {
  ArduinoSerial.println(msg);
}
