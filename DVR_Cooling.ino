#include <OneWire.h>
#include <DallasTemperature.h>

#define TEMP_PIN 2

#define FAN_LOW_PIN  3
#define FAN_HIGH_PIN 4

OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);

// Temperature limits
const float LOW_FAN_ON   = 36.0;
const float LOW_FAN_OFF  = 35.0;

const float HIGH_FAN_ON  = 45.0;
const float HIGH_FAN_OFF = 38.0;

bool lowFanState = false;
bool highFanState = false;

void setup()
{
  Serial.begin(9600);

  sensors.begin();

  pinMode(FAN_LOW_PIN, OUTPUT);
  pinMode(FAN_HIGH_PIN, OUTPUT);

  digitalWrite(FAN_LOW_PIN, LOW);
  digitalWrite(FAN_HIGH_PIN, LOW);

  Serial.println("================================");
  Serial.println("     DVR COOLING SYSTEM");
  Serial.println("================================");
  Serial.println("Temperature Sensor: DS18B20");
  Serial.println();
}

void loop()
{
  // Request temperature
  sensors.requestTemperatures();

  float temperature = sensors.getTempCByIndex(0);

  // Check sensor
  if (temperature == DEVICE_DISCONNECTED_C)
  {
    Serial.println("ERROR: DS18B20 NOT CONNECTED!");

    // Safety: both fans ON
    digitalWrite(FAN_LOW_PIN, HIGH);
    digitalWrite(FAN_HIGH_PIN, HIGH);

    lowFanState = true;
    highFanState = true;

    delay(1000);
    return;
  }

  // =========================
  // LOW TEMPERATURE FAN
  // =========================

  if (!lowFanState && temperature >= LOW_FAN_ON)
  {
    digitalWrite(FAN_LOW_PIN, HIGH);
    lowFanState = true;
  }

  else if (lowFanState && temperature <= LOW_FAN_OFF)
  {
    digitalWrite(FAN_LOW_PIN, LOW);
    lowFanState = false;
  }


  // =========================
  // HIGH TEMPERATURE FAN
  // =========================

  if (!highFanState && temperature >= HIGH_FAN_ON)
  {
    digitalWrite(FAN_HIGH_PIN, HIGH);
    highFanState = true;
  }

  else if (highFanState && temperature <= HIGH_FAN_OFF)
  {
    digitalWrite(FAN_HIGH_PIN, LOW);
    highFanState = false;
  }


  // =========================
  // SERIAL MONITOR
  // =========================

  Serial.print("Temperature: ");
  Serial.print(temperature, 2);
  Serial.print(" °C");

  Serial.print("  |  Low Fan: ");

  if (lowFanState)
    Serial.print("ON");
  else
    Serial.print("OFF");

  Serial.print("  |  High Fan: ");

  if (highFanState)
    Serial.println("ON");
  else
    Serial.println("OFF");


  delay(1000);
}
