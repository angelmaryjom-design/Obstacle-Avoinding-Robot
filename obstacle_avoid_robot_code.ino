// Obstacle Avoiding Robot
const int sensorPin = 7;
const int R1 = 2, R2 = 3;   // right motor
const int L1 = 4, L2 = 5;   // left motor
const int LIMIT_CM = 20;    // react closer than this

int inches = 0;
int cm = 0;

long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  return pulseIn(echoPin, HIGH, 30000);   // 0 means no echo
}

void motors(int r1, int r2, int l1, int l2)
{
  digitalWrite(R1, r1);
  digitalWrite(R2, r2);
  digitalWrite(L1, l1);
  digitalWrite(L2, l2);
}

void forward()  { motors(LOW, HIGH, LOW, HIGH); }
void backward() { motors(HIGH, LOW, HIGH, LOW); }
void turn()     { motors(HIGH, LOW, LOW, HIGH); }
void halt()     { motors(LOW, LOW, LOW, LOW); }

void setup()
{
  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);
  pinMode(L1, OUTPUT);
  pinMode(L2, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  cm = 0.01723 * readUltrasonicDistance(sensorPin, sensorPin);
  inches = cm / 2.54;
  Serial.print(inches);
  Serial.print("in, ");
  Serial.print(cm);
  Serial.println("cm");

  if (cm > 0 && cm < LIMIT_CM) {
    halt();
    delay(300);
    backward();
    delay(500);
    turn();
    delay(500);
  } else {
    forward();
  }
  delay(100);
}
