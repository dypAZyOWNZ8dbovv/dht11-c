#include "dht11_sensor.h"

void setup()
{
  Serial.begin(1000000);
  struct DHT11 sensor = *(dht11_create(44));
  int r_code = dht11_acquire(&sensor, 0);
  Serial.println(r_code);
  Serial.print("Humidity: ");
  Serial.print(sensor.relative_humidity);
  Serial.print("\nTemperature: ");
  Serial.print(sensor.temperature);
  Serial.print("\nChecksum: ");
  Serial.print(sensor.checksum);
}

void loop()
{
  
}
