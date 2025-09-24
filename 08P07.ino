#define PIN_LED  9
#define PIN_TRIG 12   // sonar sensor TRIGGER
#define PIN_ECHO 13   // sonar sensor ECHO

#define SND_VEL 346.0     // sound velocity at 24 celsius degree (unit: m/sec)
#define INTERVAL 25       // sampling interval (unit: msec)
#define PULSE_DURATION 10 // ultra-sound Pulse Duration (unit: usec)
#define _DIST_MIN 100.0   // minimum distance to be measured (unit: mm)
#define _DIST_MAX 300.0   // maximum distance to be measured (unit: mm)

#define TIMEOUT ((INTERVAL / 2) * 1000.0) // maximum echo waiting time (unit: usec)
#define SCALE (0.001 * 0.5 * SND_VEL)     // coefficent to convert duration to distance

unsigned long last_sampling_time = 0;   // unit: msec

void setup() {
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  digitalWrite(PIN_TRIG, LOW);
  Serial.begin(57600);
}

void loop() { 
  unsigned long current_time = millis();

  if (current_time - last_sampling_time < INTERVAL)
    return;

  last_sampling_time = current_time;

  float distance = USS_measure(PIN_TRIG, PIN_ECHO);

  if ((distance == 0.0) || (distance > _DIST_MAX)) {
      distance = _DIST_MAX + 10.0;
  } else if (distance < _DIST_MIN) {
      distance = _DIST_MIN - 10.0;
  }

  int ledDuty = 255;

  if (distance >= 100.0 && distance <= 200.0) {
    ledDuty = mapFloat(distance, 100.0, 200.0, 255, 0);
  } else if (distance > 200.0 && distance <= 300.0) {
    ledDuty = mapFloat(distance, 200.0, 300.0, 0, 255);
  } else {
    ledDuty = 255;
  }

  analogWrite(PIN_LED, ledDuty);

  Serial.print("Min:");        Serial.print(_DIST_MIN);
  Serial.print(",distance:");  Serial.print(distance);
  Serial.print(",Max:");       Serial.print(_DIST_MAX);
  Serial.print(",LED duty:");  Serial.println(ledDuty);
}

float USS_measure(int TRIG, int ECHO)
{
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(PULSE_DURATION);
  digitalWrite(TRIG, LOW);
  
  return pulseIn(ECHO, HIGH, TIMEOUT) * SCALE;
}

int mapFloat(float x, float in_min, float in_max, int out_min, int out_max)
{
  if (x <= in_min) return out_min;
  if (x >= in_max) return out_max;
  return (int)((x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min);
}
