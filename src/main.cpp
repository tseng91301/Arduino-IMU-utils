#include <Wire.h>
#include <MPU6050_light.h>
#include <Accelerator.h>

MPU6050 mpu(Wire);
#define RESET_BTN 12

Location location(&mpu);

void setup() {
  Serial.begin(9600);
  Wire.begin();
  byte status = mpu.begin();

  Serial.print("MPU6050 status: ");
  Serial.println(status);  // 0 = success

  if (status != 0) {
    Serial.println("MPU6050 initialization failed!");
    while (1);
  }

  delay(1000);  // 建議延遲時間
  mpu.calcOffsets();  // 校正零點（請保持靜止）
  Serial.println("Calibration done!");

  pinMode(RESET_BTN, INPUT_PULLUP);
}

void loop() {
  static unsigned long last_update_time = millis();
  unsigned long time_now = millis();

  location.service();

  // if (time_now - last_update_time > 150) {
  //   last_update_time = time_now;
  //   Serial.print("X: ");
  //   Serial.print(location.x);
  //   Serial.print(" | Y: ");
  //   Serial.print(location.y);
  //   Serial.print(" | Z: ");
  //   Serial.print(location.z);

  //   Serial.print(" || Gyro X: ");
  //   Serial.print(mpu.getGyroX());
  //   Serial.print(" | Y: ");
  //   Serial.print(mpu.getGyroY());
  //   Serial.print(" | Z: ");
  //   Serial.println(mpu.getGyroZ());
  // }

  if (time_now - last_update_time > 100) {
    Serial.println(location.acc_x);
  }

  if(digitalRead(RESET_BTN) == LOW) {
    location.reset();
  }
}
