#include "dht11_sensor.h"

struct DHT11* dht11_new(int tx_rx)
{
  struct DHT11* sensor = (struct DHT11*)malloc(sizeof(struct DHT11));
  sensor->tx_rx = tx_rx;
  sensor->temperature = 0;
  sensor->relative_humidity = 0;
  sensor->checksum = 0;
  sensor->unit = 'C';
  return sensor;
}

int dht11_acquire(struct DHT11* sensor, int timeout)
{
  char data[5] = {0, 0, 0, 0, 0};
  pinMode(sensor->tx_rx, OUTPUT);
  digitalWrite(sensor->tx_rx, HIGH);
  delay(1000);
  digitalWrite(sensor->tx_rx, LOW);
  delay(18);
  pinMode(sensor->tx_rx, INPUT_PULLUP);
  while (!digitalRead(sensor->tx_rx))
  {
    delayMicroseconds(1);
  }
  while (digitalRead(sensor->tx_rx))
  {
    delayMicroseconds(1);
  }
  while (!digitalRead(sensor->tx_rx))
  {
    delayMicroseconds(1);
  }
  while (digitalRead(sensor->tx_rx))
  {
    delayMicroseconds(1);
  }
  delayMicroseconds(50);
  for (int x = 0; x < 5; x++)
  {
    for(int y=0; y<8; y++)
    {
      delayMicroseconds(35);
      data[x] = data[x] << 1;
      if(digitalRead(sensor->tx_rx))
      {
        data[x] |= 1;
        while(digitalRead(sensor->tx_rx))
        {
          delayMicroseconds(1);
        }
      }
      while(!digitalRead(sensor->tx_rx))
      {
        delayMicroseconds(1);
      }
    }
  }
  pinMode(sensor->tx_rx, OUTPUT);
  digitalWrite(sensor->tx_rx, HIGH);
  sensor->checksum = (short)data[4];
  sensor->relative_humidity = (float)data[0] + ((float)data[1]/(float)10);
  sensor->temperature = (float)data[2] + ((float)data[3]/(float)10);
  if(sensor->unit == "f" || sensor->unit == "F")
  {
	sensor->temperature = (float)sensor->temperature * (float)5/(float)9 + (float)32;
  }
  if(sensor->unit == "k" || sensor->unit == "K")
  {
	sensor->temperature += (float)273.15;
  }
  data[4] = 0;
  for(int x=0; x<4; x++)
  {
	data[4] += data[x];
  }
  if((short)data[4] != sensor->checksum)
  {
	return 1;
  }
  return 0;
}
