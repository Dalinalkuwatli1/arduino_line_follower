
int IN1 = 11;
int IN2 = 10;
int IN3 = 9;
int IN4 = 8;

int ENA = 5;  
int ENB = 6;  


int sensor0 = 1;  
int sensor1 = 3; 
int sensor2 = 7;  
int sensor3 = 4; 
int sensor4 = 2;  


int normalSpeed = 180;  
int highSpeed   = 200; 
int slowSpeed   = 180; 


unsigned long lostLineTime = 0;
bool lineLost = false;

void setup() {

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);


  pinMode(sensor0, INPUT);
  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);
  pinMode(sensor3, INPUT);
  pinMode(sensor4, INPUT);
}

void forward(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnLeft(int speed) {
  analogWrite(ENA, speed / 2);
  analogWrite(ENB, speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void sharpLeft(int speed) {
  analogWrite(ENA, 0);
  analogWrite(ENB, speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed / 2);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void sharpRight(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, 0);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void loop() {
 
  int s0 = digitalRead(sensor0);
  int s1 = digitalRead(sensor1);
  int s2 = digitalRead(sensor2);
  int s3 = digitalRead(sensor3);
  int s4 = digitalRead(sensor4);

  
  if (s0 && s1 && s2 && s3 && s4) {
    stopMotors();
    delay(2000);
    return;
  }


  if (s0 && !s1 && !s2 && !s3 && !s4) {
    sharpLeft(normalSpeed);
    delay(400);       
    forward(normalSpeed);
    delay(300);         
    return;
  }

  if (!s0 && !s1 && !s2 && !s3 && s4) {
    delay(400);         
    forward(normalSpeed);
    delay(300);        
    return;
  }


  if (s0 && !s1 && !s2 && !s3 && s4) {
    forward(normalSpeed);
    return;
  }


  if (s2 && !s1 && !s3) {
    forward(normalSpeed);
    return;
  }

  
  if (s1 || s0) {
    turnLeft(slowSpeed);
    return;
  }


  if (s3 || s4) {
    turnRight(slowSpeed);
    return;
  }


  if (!s0 && !s1 && !s2 && !s3 && !s4) {
    if (!lineLost) {
      lineLost = true;
      lostLineTime = millis();
    }

    if (millis() - lostLineTime < 1000) {
      forward(highSpeed);  
    } else {
      stopMotors();     
    }

    return;
  } else {
    lineLost = false; 


  forward(normalSpeed);
}
