#include <avr/io.h>
#include <Servo.h>
#include <AFMotor.h>
#include <SoftwareSerial.h>
#include <string.h>

#define MOTOR34_8KHZ _BV(CS01)
#define DC_MOTOR_PWM_RATE MOTOR34_8KHZ
#define waterSensorContainer A2

AF_DCMotor motorL1(1);
AF_DCMotor motorL2(2);
AF_DCMotor motorR1(4);
AF_DCMotor motorR2(3);

Servo irrigatorServo;
SoftwareSerial ESP32Serial(A5, 13);

int pos = 0;

char latestMotorComm = 'O';
unsigned long prevMillis = 0;
const unsigned long interval = 1000;

void setup() {
  // put your code here, to run once
  Serial.begin(9600);
  ESP32Serial.begin(9600);

  motorL1.setSpeed(255);
  motorL2.setSpeed(255);
  motorR1.setSpeed(255);
  motorR2.setSpeed(255);

  irrigatorServo.attach(9);
}

void loop() {
  // put your main code here, to run repeatedly:
  char comm = handleCommsReceive();

  if (comm) {
    latestMotorComm = comm;   // update last command
    Serial.print("Got command: ");
    Serial.println(comm);
  }

  motorChore(latestMotorComm);

  // Serial.println(latestMotorComm); // comment/uncomment for debugging
  senseWaterLevel(waterSensorContainer);
  
  // autoServo(); // moves servo automatically
}

void autoServo() {
  // sweeps from 0 degrees to 180 degrees (real physical degrees measurement might be lower due to limitations)
	for(pos = 0; pos <= 180; pos += 1) 
	{
		irrigatorServo.write(pos);
		delay(15);
	}
	// sweeps from 180 degrees to 0 degrees
	for(pos = 180; pos>=0; pos-=1)
	{
		irrigatorServo.write(pos);
		delay(15);
	}
}

char handleCommsReceive() {
  if (ESP32Serial.available()) {
    char rx = (char)ESP32Serial.read();
    return rx;
  }
  return 0; // return 0 if nothing
}
int senseWaterLevel(uint8_t water_sensor_pin) {
  int water_sensor_readings = analogRead(water_sensor_pin);
  int level_percent = map(water_sensor_readings, 0, 1023, 0, 100);
  // Serial.println(water_sensor_readings); // for debugging
  return level_percent;
}

void motorChore(char comm) {
  if (comm == 'F') {
    // Serial.println("FWD");
    motorL1.run(FORWARD);
    motorL2.run(FORWARD);
    motorR1.run(FORWARD);
    motorR2.run(FORWARD);
  } 
  else if (comm == 'B') {
    // Serial.println("BWD");
    motorL1.run(BACKWARD);
    motorL2.run(BACKWARD);
    motorR1.run(BACKWARD);
    motorR2.run(BACKWARD);
  }
  else if (comm == 'L') {
    // Serial.println("LFT");
    motorL1.run(BACKWARD);
    motorL2.run(BACKWARD);
    motorR1.run(FORWARD);
    motorR2.run(FORWARD);
  }
  else if (comm == 'R') {
    // Serial.println("RYT");
    motorL1.run(FORWARD);
    motorL2.run(FORWARD);
    motorR1.run(BACKWARD);
    motorR2.run(BACKWARD);
  } else if (comm == 'O') {
    // Serial.println("STOP");
    motorL1.run(RELEASE);
    motorL2.run(RELEASE);
    motorR1.run(RELEASE);
    motorR2.run(RELEASE);
  }
}

