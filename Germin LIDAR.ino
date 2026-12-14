#include <Wire.h>

#define LIDAR_ADDRESS 0x62

void setup()
{
  Serial.begin(9600);
  Wire.begin();

  Serial.println("LIDAR-Lite v3 Started");
}

void loop()
{
  // Start distance measurement
  Wire.beginTransmission(LIDAR_ADDRESS);
  Wire.write(0x00);
  Wire.write(0x04);
  Wire.endTransmission();

  delay(20);

  // Read distance
  Wire.beginTransmission(LIDAR_ADDRESS);
  Wire.write(0x8F);
  Wire.endTransmission(false);

  Wire.requestFrom(LIDAR_ADDRESS, 2);

  if (Wire.available() == 2)
  {
    int highByte = Wire.read();
    int lowByte = Wire.read();

    int distance = (highByte << 8) | lowByte;

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }
  else
  {
    Serial.println("Read Error");
  }

  delay(100);
}
