#include <Arduino.h>
#include <AccelStepper.h>

//Pre-Processor Directive
#define TRIG 0
#define ECHO 4
#define CURRENT_SENSOR_PIN 34

//Global Variables
long distance = 9999;
long duration;
volatile int robotState = 1; //robotState can be 0(stopped), 1(forward), 2(turn right), 3(halt all operations)

TaskHandle_t moveRobotHandle;
TaskHandle_t distanceSensingHandle;
TaskHandle_t currentSensingHandle;

// Motor 1
#define M1_STEP 16
#define M1_DIR  17

// Motor 2
#define M2_STEP 18
#define M2_DIR  19

// Motor 3
#define M3_STEP 21
#define M3_DIR  22

// Motor 4
#define M4_STEP 23
#define M4_DIR  25

// Define the interface type (1 = Driver)
#define MOTOR_INTERFACE_TYPE 1
//using A4988 motor driver

// Create a new instance of the AccelStepper class for each motor
AccelStepper stepper1(MOTOR_INTERFACE_TYPE, M1_STEP, M1_DIR);
AccelStepper stepper2(MOTOR_INTERFACE_TYPE, M2_STEP, M2_DIR);
AccelStepper stepper3(MOTOR_INTERFACE_TYPE, M3_STEP, M3_DIR);
AccelStepper stepper4(MOTOR_INTERFACE_TYPE, M4_STEP, M4_DIR);

//Function Declarations
void distanceSensing(void *parameter); 
void currentSensing(void *parameter);
void moveRobot(void *parameter);

void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200);
  Serial.println("Starting Multi-Stepper Test...");

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // Configure Motor 1
  stepper1.setMaxSpeed(1000);
  stepper1.setAcceleration(500);

  // Configure Motor 2
  stepper2.setMaxSpeed(1000);
  stepper2.setAcceleration(500);

  // Configure Motor 3
  stepper3.setMaxSpeed(1000);
  stepper3.setAcceleration(500);

  // Configure Motor 4
  stepper4.setMaxSpeed(1000);
  stepper4.setAcceleration(500);

  stepper1.setSpeed(800); 
  stepper2.setSpeed(800);
  stepper3.setSpeed(800);
  stepper4.setSpeed(800);

  //RTOS task for moving the robot - core 1 and importance of 1
  xTaskCreatePinnedToCore(
    moveRobot, "MoveTask", 2000, NULL, 1, &moveRobotHandle, 1
  );

  //RTOS task for sensing the distance - core 0 and importance of 1
  xTaskCreatePinnedToCore(
    distanceSensing, "DistanceSensingTask", 2000, NULL, 1, &distanceSensingHandle, 0
  );

  xTaskCreatePinnedToCore(
    currentSensing, "CurrentSensingTask", 2000, NULL, 2, &currentSensingHandle, 0
  ); //Top priority (the other tasks only happen once this takes a break)

}

void loop() {
  //This will stay empty as we are using RTOS and not a single super loop

}

//Function Definitions
void distanceSensing(void *parameter){
  //run an infinite loop
  for (;;){
    
    //setting up the ultrasonic sensor
    digitalWrite(TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG, LOW);
    duration = pulseIn(ECHO, HIGH, 15000);
    if (duration == 0) {
       distance = 999; // If 0 (timeout), assume the path is clear (Infinity)
    } else {
       distance = (duration / 2) * 0.0346; 
    }
    //Decisions based on robot state and distance
    if (robotState != 3){
      
      //check if wall detected - distance < 30
      if (distance < 30){

        //sets the targets for a right turn 
        stepper1.moveTo(stepper1.currentPosition() + 500); //runs until we add 500 more to the motor
        stepper2.moveTo(stepper2.currentPosition() - 500); 
        stepper3.moveTo(stepper3.currentPosition() + 500); 
        stepper4.moveTo(stepper4.currentPosition() - 500); 

        robotState = 2; //turning right
      }
    }




    //Check every 50ms
    vTaskDelay(50 / portTICK_PERIOD_MS);

  }

}

void moveRobot(void *parameter){
  //run an infinite loop
  for (;;){
    if (robotState == 3){
      stepper1.stop();
      stepper2.stop();
      stepper3.stop();
      stepper4.stop();
    }

    else if (robotState == 1){ //Keeps all four wheels running
      stepper1.runSpeed(); //runs indefinitely unlike .run
      stepper2.runSpeed();
      stepper3.runSpeed();
      stepper4.runSpeed();
    }

    else if (robotState == 2){ //turns right
      stepper1.run(); //runs until it hits the limit
      stepper2.run(); 
      stepper3.run(); //runs until it hits the limit
      stepper4.run(); 

      if (stepper1.distanceToGo() == 0 && stepper2.distanceToGo() == 0 && stepper3.distanceToGo() == 0 && stepper4.distanceToGo() == 0){
        
        stepper1.setSpeed(800);
        stepper2.setSpeed(800);
        stepper3.setSpeed(800);
        stepper4.setSpeed(800);

        robotState = 1; //resumes movement
      }
    }
    else{
      stepper1.stop();
      stepper2.stop();
      stepper3.stop();
      stepper4.stop();
    }

    vTaskDelay(1 / portTICK_PERIOD_MS);
  }
}

void currentSensing(void *parameter){
  //run an infinite loop
  for(;;){
    float sensorReading = analogRead(CURRENT_SENSOR_PIN);
    float voltage = sensorReading * (3.3 / 4095.0);

    if (voltage > 2.5){
      robotState = 3; //halt all operations
      Serial.println("OVERCURRENT DETECTED! STOPPING...");
    }

    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

