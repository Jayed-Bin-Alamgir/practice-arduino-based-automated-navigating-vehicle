// L298N Motor Driver Control for 4-Wheel Light Seeker
// Purpose: Follow the brightest light source using LDR sensors.

// --- LDR SENSOR PIN DEFINITIONS ---
// User setup: Right LDR (A3), Center LDR (A2), Left LDR (A5)
const int LDR_LEFT_PIN = A5; 
const int LDR_CENTER_PIN = A2; 
const int LDR_RIGHT_PIN = A3; 
const int THRESHOLD_DIFF = 50; // Difference threshold to trigger movement (prevents movement in low/balanced light)
const int MOVE_DURATION = 250; // How long to perform a movement (in ms)
const int mood = 2; // Digital pin for 'mood' setting (currently unused)

// --- L298N PIN DEFINITIONS (Connect 2 motors per channel) ---
// Right Side Motors (FR & RR) connected to L298N Channel B (OUT1/OUT2)
const int ENB_R = 9;   // PWM pin for speed control (Enable B)
const int IN1_R = 8;   // Digital pin for direction (Input 1)
const int IN2_R = 7;   // Digital pin for direction (Input 2)

// Left Side Motors (FL & RL) connected to L298N Channel A (OUT3/OUT4)
const int ENA_L = 6;   // PWM pin for speed control (Enable A)
const int IN1_L = 5;   // Digital pin for direction (Input 3)
const int IN2_L = 4;   // Digital pin for direction (Input 4)

// --- SPEED CONSTANTS ---
const int MOTOR_SPEED = 200; 

// Define custom constants for movement direction
const int FORWARD_DIR = 1;

// --- FUNCTION DECLARATIONS ---
void lightSeekerLogic();
void moveStraight(int direction);
void stopMotors();
void goRightCorner(int duration);
void goLeftCorner(int duration);

void setup() {
  Serial.begin(9900); 
  
  // --- L298N Pin Initialization ---
  pinMode(ENB_R, OUTPUT);
  pinMode(IN1_R, OUTPUT);
  pinMode(IN2_R, OUTPUT);
  pinMode(ENA_L, OUTPUT);
  pinMode(IN1_L, OUTPUT);
  pinMode(IN2_L, OUTPUT);

  // Set the default speed for both channels
  analogWrite(ENB_R, MOTOR_SPEED);
  analogWrite(ENA_L, MOTOR_SPEED);

  stopMotors(); // Ensure motors are off initially
  pinMode(mood, INPUT);
  
  Serial.println("System initialized with L298N. Ready for light-seeking.");
}

void loop() {
  // 1. Run the core LDR logic to read sensors and decide movement
  lightSeekerLogic();
}


void lightSeekerLogic() {
  int leftVal = analogRead(LDR_LEFT_PIN);
  int centerVal = analogRead(LDR_CENTER_PIN);
  int rightVal = analogRead(LDR_RIGHT_PIN);

  Serial.print("L: "); Serial.print(leftVal);
  Serial.print(" | C: "); Serial.print(centerVal);
  Serial.print(" | R: "); Serial.print(rightVal);

  // Find the sensor with the highest reading (brightest light)
  int maxVal = max(leftVal, max(centerVal, rightVal));
  float averageVal = (float)(leftVal + centerVal + rightVal) / 3.0;
  int diff = maxVal - averageVal; // Check how much brighter the max sensor is than the average

  Serial.print(" | Max: "); Serial.print(maxVal);
  Serial.print(" | Avg: "); Serial.print(averageVal);
  Serial.print(" | Diff: "); Serial.print(diff);
  
  // Only move if the light difference is significant
  if (diff > THRESHOLD_DIFF) {
    if (maxVal == leftVal) {
      Serial.println(" -> Turning Left (SPOT TURN)");
      // Light is on the left -> Turn Left
      goLeftCorner(MOVE_DURATION);
    } else if (maxVal == rightVal) {
      Serial.println(" -> Turning Right (SPOT TURN)");
      // Light is on the right -> Turn Right
      goRightCorner(MOVE_DURATION);
    } else { // maxVal == centerVal 
      Serial.println(" -> Moving Straight");
      // Light is centered -> Move Forward
      moveStraight(FORWARD_DIR);
      delay(MOVE_DURATION); 
      stopMotors(); 
    }
  } else {
    // If no strong light is detected, stop
    Serial.println(" -> Light Balanced or Too Dark (Stopping)");
    stopMotors();
  }
}

// ----------------------------------------------------------------------
// --- L298N MOVEMENT FUNCTIONS (Corrected Directional Logic for Spot Turns) ---
// ----------------------------------------------------------------------

// Moves the vehicle straight forward.
void moveStraight(int direction) {
  if (direction == FORWARD_DIR) {
    // The Left and Right sides MUST have opposite logic to spin forward simultaneously.

    // --- RIGHT SIDE FORWARD ---
    digitalWrite(IN1_R, HIGH);
    digitalWrite(IN2_R, LOW);
    
    // --- LEFT SIDE FORWARD (COMPENSATED LOGIC) ---
    digitalWrite(IN1_L, LOW);
    digitalWrite(IN2_L, HIGH);

    // Apply speed
    analogWrite(ENB_R, MOTOR_SPEED);
    analogWrite(ENA_L, MOTOR_SPEED);
  } else {
    stopMotors();
  }
}

// Stops all four DC motors.
void stopMotors() {
  // Set speed to zero
  analogWrite(ENB_R, 0);
  analogWrite(ENA_L, 0);

  // Set direction pins to LOW (Brake/Coast)
  digitalWrite(IN1_R, LOW);
  digitalWrite(IN2_R, LOW);
  digitalWrite(IN1_L, LOW);
  digitalWrite(IN2_L, LOW);
}

// SPOT TURN RIGHT: Left side FORWARD, Right side BACKWARD.
void goRightCorner(int duration) {
  stopMotors(); 
  Serial.println("    (SPOT TURN RIGHT)");
  
  // Left Side: FORWARD (Using compensated forward logic)
  digitalWrite(IN1_L, LOW); digitalWrite(IN2_L, HIGH); 
  // Right Side: BACKWARD (Opposite of Right FORWARD logic)
  digitalWrite(IN1_R, LOW); digitalWrite(IN2_R, HIGH);
  
  // Apply full speed
  analogWrite(ENB_R, MOTOR_SPEED); 
  analogWrite(ENA_L, MOTOR_SPEED);
  
  delay(duration);
  stopMotors(); 
}

// SPOT TURN LEFT: Right side FORWARD, Left side BACKWARD.
void goLeftCorner(int duration) {
  stopMotors(); 
  Serial.println("    (SPOT TURN LEFT)");
  
  // Left Side: BACKWARD (Opposite of Left FORWARD logic)
  digitalWrite(IN1_L, HIGH); digitalWrite(IN2_L, LOW);
  // Right Side: FORWARD (Using standard forward logic)
  digitalWrite(IN1_R, HIGH); digitalWrite(IN2_R, LOW);
  
  // Apply full speed
  analogWrite(ENB_R, MOTOR_SPEED);
  analogWrite(ENA_L, MOTOR_SPEED);
  
  delay(duration);
  stopMotors(); 
}