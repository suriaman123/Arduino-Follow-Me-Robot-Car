// Follow me robot car by Aman Suri


// Motor
#define in1 2
#define in2 3
#define in3 4
#define in4 5
#define ena 9
#define enb 10

//Ultrasonic Sensor
#define trigger_center 6     
#define echo_center 7
#define trigger_left A0      
#define echo_left A1
#define trigger_right A2   
#define echo_right A3

// PIR
#define pir_pin 11


#define too_close 20    
#define too_far 40    
#define distance_lost 150   

#define speed_forward 180           // 0–255
#define speed_backward 160
#define turn_fast 200              // sharp turn
#define turn_slow  130            // gentle curve

#define turn_threshold 8


void setup() {
  pinMode(in1, OUTPUT); 
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT); 
  pinMode(in4, OUTPUT);
  pinMode(ena, OUTPUT);
  pinMode(enb, OUTPUT);

  pinMode(trigger_c, OUTPUT); 
  pinMode(echo_c, INPUT);
  pinMode(trigger_left, OUTPUT); 
  pinMode(echo_left, INPUT);
  pinMode(trigger_right, OUTPUT); 
  pinMode(echo_right, INPUT);

  pinMode(pir_pin, INPUT);

  Serial.begin(9600);
  stopmotors();
  Serial.println("Warming up PIR...");
  delay(2000);
  Serial.println("Robot ready.");
}


void loop() {
  int pir = digitalRead(pir_pin);

  int distancefromleft = getdistance(trigger_left, echo_left);
  delay(10);
  int distancefromcenter = getdistance(trigger_center, echo_center);
  delay(10);
  int distancefromright = getdistance(trigger_right, echo_right);

  Serial.print("Distance from Left Ultrasonic Sensor:"); Serial.print(distancefromleft);
  Serial.print(" Distance from Center Ultrasonic Sensor:"); Serial.print(distancefromcenter);
  Serial.print(" Distance from right Ultrasonic Sensor:"); Serial.print(distancefromright);
  Serial.print(" PIR:"); Serial.println(pir);

  // no human heat detected = stop 
  if (pir == LOW) {
    stopmotors();
    return;
  }

  // All sensors lost the target = search
  if (distancefromleft >= distance_lost && distancefromcenter >= distance_lost && distancefromright >= distance_lost) {
    searchspin();
    return;
  }

  //  which sensor has the closest object
  long minimumdistance = min(distancefromcenter, min(distancefromleft, distancefromright));

  // too close = back up 
  if (distancefromcenter <= too_close) {
    moveBackward(speed_backward, speed_backward);
    return;
  }

  // Turn
  int difference = distancefromleft - distancefromright;  // positive = right is closer, negative = left is closer

  if (abs(difference) > turn_threshold) 
  {
    if (difference > 0) 
    {
      if (distancefromcenter < too_far)    // right sensor sees closer
      {
        turnright(speed_forward, turn_slow);
      } 
      else 
      {
        turnright(turn_fast, turn_fast);           // far away= sharp  right
      }
    } 
    else 
    {
      if (distancefromcenter < too_far)
       {
        turnleft(turn_slow, speed_forward);
      } 
      else 
      {
        turnleft(turn_fast,turn_fast);            // sharp left
      }
    }
  } 
  else 
  {
    if (distancefromcenter <= too_far) {
      movebackward(speed_backward, speed_backward);

    } 
    /*
    else if (distancefromcenter < too_far)
    {
        stopmotors();   
    }
    else
    {
        moveforward(speed_forward, speed_forward);
    }
    */
    else if (distancefromcenter >= too_far)   
    {
      moveforward(speed_forward, speed_forward);

    }
     else 
     {
      stopmotors();
    }

  }

  delay(80);
}


void searchspin() {
  Serial.println("Searching...");
  for (int i = 0; i < 8; i++) {
    turnright(turn_slow,turn_slow );
    delay(300);
    stopmotors();
    delay(50);

    long dc = getdistance(trigger_center, echo_center);
    delay(25);
    long dl = getdistance(trigger_left, echo_left);
    delay(25);
    long dr = getdistance(trigger_right, echo_right);

    if (dc < distance_lost || dl < distance_lost || dr < distance_lost) 
    {
      Serial.println("Target found!");
      return;
    }
  }
  stopmotors();
}


long getdistance(int trigger, int echo) 
{
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);

  long duration = pulseIn(echo, HIGH, 10000); 
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}


void moveforward(int left, int right) 
{
  analogWrite(ena, left);
  analogWrite(enb, right);
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void movebackward(int left, int right) 
{
  analogWrite(ena, left);
  analogWrite(enb, right);
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void turnleft(int left, int right) 
{
  analogWrite(ena, left);
  analogWrite(enb, right);
  digitalWrite(in1, LOW);  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}


void turnright(int left, int right) 
{
  analogWrite(ena, left);
  analogWrite(enb, right);
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
}

void stopmotors() 
{
  analogWrite(ena, 0); 
  analogWrite(enb, 0);
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}