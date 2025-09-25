#include <avr/io.h>
#include <Servo.h>
#include <AFMotor.h>
#include <SoftwareSerial.h>
#include <string.h>

#define MOTOR34_8KHZ _BV(CS01)
#define DC_MOTOR_PWM_RATE MOTOR34_8KHZ
#define waterSensorContainer A2
#define batLvlLogic A3
#define batLvlMotors A4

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

void batLevelCalculator(uint8_t batLvlPin, int maxVolt, int minVolt) {
  int status = analogRead(batLvlPin);
  int batPercent = map(status, minVolt, maxVolt, 0, 100);
}

void setup() {
  Serial.begin(9600);
  ESP32Serial.begin(9600);

  motorL1.setSpeed(255);
  motorL2.setSpeed(255);
  motorR1.setSpeed(255);
  motorR2.setSpeed(255);

  irrigatorServo.attach(9);

  // strcpy(latestMotorComm, "O");

  
  // pinMode(tb6612fng, OUTPUT);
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

  // Serial.println(latestMotorComm);
  senseWaterLevel(waterSensorContainer);
  
  unsigned long currentMillis = millis();
  if (currentMillis - prevMillis >= interval) {
    prevMillis = currentMillis;
    // batLevelCalculator()
  }
  // autoServo();
  // irrigatorServo.write(90);
}

void autoServo() {
  // sweeps from 0 degrees to 180 degrees
	for(pos = 20; pos <= 90; pos += 1) 
	{
		irrigatorServo.write(pos);
		delay(15);
	}
	// sweeps from 180 degrees to 0 degrees
	for(pos = 90; pos>=20; pos-=1)
	{
		irrigatorServo.write(pos);
		delay(15);
	}
}
void servo() {
  int minAngle = 20;
  int maxAngle = 90;
}

String inputString = "";
bool strComplete = false;

char handleCommsReceive() {
  // if (strComplete) {
  //   if (strncmp(inputString.c_str(), "MOT:", 4) == 0) {
  //     strcpy(latestMotorComm, inputString.c_str() + 4);
  //   }
  //   else if (strncmp(inputString.c_str(), "PMP:", 4) == 0) {
  //     char pmp_comm[5];
  //     strcpy(pmp_comm, inputString.c_str() + 4);
  //     // handlePumps(pmp_comm);
  //   }
  //   Serial.print("Got: ");
  //   Serial.println(inputString);

  //   // reset for next message
  //   inputString = "";
  //   strComplete = false;
  // }


  // if (ESP32Serial.available()) {
  //   char rx = (char)ESP32Serial.read();
  //   if (rx == '\n') {
  //     strComplete = true;
  //   } else {
  //     inputString += rx;
  //   }
  // }
  if (ESP32Serial.available()) {
    char rx = (char)ESP32Serial.read();
    return rx;
  }
  return 0; // return 0 if nothing
}
int senseWaterLevel(uint8_t water_sensor_pin) {
  int water_sensor_readings = analogRead(water_sensor_pin);
  int level_percent = map(water_sensor_readings, 0, 1023, 0, 100);
  // Serial.println(water_sensor_readings);
  return level_percent;
}

// void handlePumps(char state[]) {
//   if (strcmp(state, "I")) {
//     digitalWrite(waterPumpInSwitch, HIGH);
//   } else if (strcmp(state, "O")) {
//     digitalWrite(waterPumpOutSwitch, HIGH);
//   } else if (strcmp(state, "I_off")) {
//     digitalWrite(waterPumpInSwitch, LOW);
//   } else if (strcmp(state, "O_off")) {
//     digitalWrite(waterPumpOutSwitch, LOW);
//   } else {
//     return 0;
//   }
// }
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

