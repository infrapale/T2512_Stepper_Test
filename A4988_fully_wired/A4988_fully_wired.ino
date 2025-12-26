/*
Copyright 2025 k-off (pacovali@42berlin.de)

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

// For synchronization example see simply_wired.ini sketch

#include <A4988.h>

volatile A4988 gStepper(
  8,    // pinEn
  4,    // pinDir
  7,    // pinStep
  5,    // pinSleep
  6,    // pinReset
  9,    // pinMode3
  10,    // pinMode2
  11     // pinMode1
);

void setup() {
  Serial.begin(115200);
  gStepper.disable();       // disable motor driver internal logic and FETs
  gStepper.enable();        // enable  motor driver internal logic and FETs
  gStepper.sleep();         // disable motor driver FETs, motor will not move until wake() function is called
  gStepper.wake();          // enable  motor driver FETs
  gStepper.reset();         // reset motor driver's internal logic and counters
  gStepper.setDirection(Back); // set motor to spin in a direction
  gStepper.setDirection(Forth);// set motor to spin in another direction
  // some functions return different status values
  // a fully wired A4988 allows to set different steps sizes
  if (gStepper.setStepSize(Full) == Success) {
    Serial.print("Step size was successfully set\n");
  }
}

uint8_t state = 0;
uint8_t status = 0;
void loop() {
  // give motor  a task
  // trying to give another task before all steps were completed will not have any effect
  // this function returns Success, SpeedOutOfRange, TaskInProgess statuses
  switch(state)
  {
      case 0:
        state = 10;
        break;
      case 10:
          status = gStepper.addTask(
            200,     // 200 steps
            Half,  // set step size to one eighth of the full step 
            Back,    // in the backward direction
            1.0/4    // at 1/4 of the maximum speed. Speed should be a float in range 0.001 .. 1.0
          );
          state = 20;
          break;
      case 20:
          status = gStepper.addTask(
            200,     // 200 steps
            Half,  // set step size to one eighth of the full step 
            Back,    // in the backward direction
            1.0/4    // at 1/4 of the maximum speed. Speed should be a float in range 0.001 .. 1.0
          );
        if(status == 0) state = 100;
        break;    
      case 100:
        Serial.println("State = 100");
        delay(2000);
        state = 10;
        break;

  }

  uint8_t status = gStepper.addTask(
    200,     // 200 steps
    Half,  // set step size to one eighth of the full step 
    Back,    // in the backward direction
    1.0/4    // at 1/4 of the maximum speed. Speed should be a float in range 0.001 .. 1.0
  );
  Serial.print("Status: "); Serial.println(status);

  gStepper.halfStep(); // toggle step pin of the motor 1 if all conditions are met
  //gStepper.disable();
  

}
