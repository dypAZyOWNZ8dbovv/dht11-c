#ifndef DHT11SENSOR_H
#define DHT11SENSOR_H

#include <Arduino.h>
#include <stdlib.h>

struct DHT11
{
  int tx_rx;
  float relative_humidity;
  float temperature;
  short checksum;
  char unit;
};

struct DHT11* dht11_new(int); //There should also be a dht11_delete function which returns a NULL pointer.
int dht11_acquire(struct DHT11*, int);

#endif
