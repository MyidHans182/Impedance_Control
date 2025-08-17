#include <TimerOne.h>
#include <EEPROM.h>

// Constants
const float VOLTAGE_REF = 4.94;
const float CURRENT_SENSITIVITY = 0.185;
const int ADC_RESOLUTION = 1024;
const int EEPROM_ADDRESS = 0;
const int SAMPLE_COUNT = 1000;
const float CAPACITY = 10000.0;
const float TIME_INTERVAL = 1000.0 / 100000.0 / 3600.0;

// Variables
float averageCurrent = 0.0, averageVoltage = 0.0;
int sensorValue = 0;
float initialBranchSOC = 0.0, branchSOC = 0.0;
bool timerFlag = false;
float initialSOC;
int count_flag = 0;
void readROMData() {
  EEPROM.get(EEPROM_ADDRESS, initialSOC);
}

void updateSOCData() {
  EEPROM.put(EEPROM_ADDRESS, branchSOC);
}

void setup() {
  Serial.begin(115200);
  Serial3.begin(115200);
  Timer1.initialize(10000);  // 10us
  Timer1.attachInterrupt(timerISR);
  readROMData();
  branchSOC = initialSOC;
}

void loop() {
  if (timerFlag) {
    calculateAverageCurrent();
    calculateAverageVoltage();
    calculateSOC();
    updateEEPROM();
    timerFlag = false;
  }
  if (count_flag >= 10) {
    printValues();
    count_flag = 0;
  }
}

void calculateAverageCurrent() {
  averageCurrent = 0.0;
  for (int i = 0; i < SAMPLE_COUNT; i++) {
    averageCurrent += (VOLTAGE_REF / (ADC_RESOLUTION * CURRENT_SENSITIVITY)) * analogRead(A0) - 13.418;
  }
  averageCurrent /= SAMPLE_COUNT;
}

void calculateAverageVoltage() {
  sensorValue = analogRead(A1);
  averageVoltage = sensorValue * (VOLTAGE_REF * 5.028) / ADC_RESOLUTION;
}

void calculateSOC() {
  branchSOC = branchSOC + 100 * TIME_INTERVAL * averageCurrent * 1000.0 / CAPACITY;
  branchSOC = constrain(branchSOC, 0.0, 100.0);
}

void updateEEPROM() {
  if (branchSOC != initialSOC) {
    initialSOC = branchSOC;
    updateSOCData();
  }
}

void printValues() {
  Serial.println("Current: " + String(averageCurrent) + " A" + "   " + "Voltage: " + String(averageVoltage) + " V" + "   " + "Branch SOC: " + String(branchSOC) + " %");
}

void timerISR() {
  timerFlag = true;
  count_flag += 1;
}