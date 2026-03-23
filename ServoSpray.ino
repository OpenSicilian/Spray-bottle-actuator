#include <Servo.h>

Servo myServo;



const int servoPin = 9;
const int buttonPin = 2;

const int standbyAngle = 0;
const int activeAngle = 65;

int incrementor = 0; //test
const unsigned long INTERVAL = 240000UL; // 4 minutes in milliseconds = 240000UL
void activation ();
unsigned long previousMillis = 0;        // Will store the last time the action occurred

const unsigned long moveDelay = 500;  // 1 second

// Debounce parameters
const unsigned long debounceDelay = 30;
bool lastButtonState = LOW;
bool buttonState = LOW;
unsigned long lastDebounceTime = 0;

// State machine
enum State {
  STANDBY,
  MOVED,
  RETURNING
};

State currentState = STANDBY;
unsigned long actionStartTime = 0;

void setup() {
  myServo.attach(servoPin);
  myServo.write(standbyAngle);

  pinMode(buttonPin, INPUT_PULLUP);

  delay(500);  // allow servo to reach position
}

void loop() {

  unsigned long currentMillis = millis();

if (currentMillis - previousMillis >= INTERVAL) {
    // Save the time the action just occurred
    previousMillis = currentMillis;

    
    //Serial.println("5 minutes have passed. Executing action.");
    
    activation();
   
  }


  // ----- BUTTON READ WITH DEBOUNCE -----
  bool reading = digitalRead(buttonPin);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    buttonState = reading;
  }

  lastButtonState = reading;

  // ----- STATE MACHINE -----

  switch (currentState) {

    case STANDBY:
      if (buttonState == HIGH) {
        myServo.write(activeAngle);
        actionStartTime = millis();
        currentState = MOVED;
        /*for(int i = 1; i < 59; i++){
          
          myServo.write((activeAngle/60)*i);
          delay(2);

        }
        */
      }
      
      break;

    case MOVED:
      if (millis() - actionStartTime >= moveDelay) {
        //myServo.write(standbyAngle/60);
        actionStartTime = millis();
        currentState = MOVED;
        for(int j = 1; j < 59; j++){
          
          myServo.write(60-j);
          delay(5);

        }
        currentState = RETURNING;
      }
      
      break;

    case RETURNING:
      // Wait until button released before allowing next cycle
      if (buttonState == LOW) {
        currentState = STANDBY;
      }
      break;
  }
}//end loop

void activation ()
{
  myServo.write(activeAngle/60);
        actionStartTime = millis();
        currentState = MOVED;
        for(int i = 1; i < 59; i++){
          
          myServo.write((activeAngle/60)*i);
          delay(4);
}
}
