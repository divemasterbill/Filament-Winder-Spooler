// =======================================
// Arduino Nano + A4988 + Hall Sensor
// Pot sets move distance  10 K
// Pushbutton manually steps motor
// =======================================
 
#define STEP_PIN 2
#define DIR_PIN 3
#define ENABLE_PIN 4
 
#define HALL_PIN 7
#define BUTTON_PIN 8
 
#define POT_PIN A0
 
bool hallTriggered = false;
bool enablePinEnabled = false; 
void setup()
{
pinMode(STEP_PIN, OUTPUT);
pinMode(DIR_PIN, OUTPUT);
pinMode(ENABLE_PIN, OUTPUT);
Serial.begin(9600);
pinMode(HALL_PIN, INPUT_PULLUP);
pinMode(BUTTON_PIN, INPUT_PULLUP);
 
digitalWrite(DIR_PIN, HIGH);
digitalWrite(ENABLE_PIN, LOW); // Enable driver LOW

delay(100);
digitalWrite(ENABLE_PIN, HIGH); // fake out enabling to release brake amperage issue
delay(100);
digitalWrite(ENABLE_PIN, LOW); // Enable driver LOW
delay(100);
}
 
void loop()
{
// Read potentiometer  10 K 
int potValue = analogRead(POT_PIN);
 
// Convert to move distance
int moveSteps = map(potValue, 0, 1023, 1, 1000);
 
// -------------------------------
// Hall Sensor Trigger
// -------------------------------
if (digitalRead(HALL_PIN) == LOW)
{
if (!hallTriggered)
{
hallTriggered = true;
 
Serial.print("Moving ");
Serial.print(moveSteps);
Serial.println(" steps");
 
moveMotor(moveSteps);
}
}
else
{
hallTriggered = false;
}
 
// -------------------------------
// Manual Step Button
// -------------------------------
static bool lastButton = HIGH;
 
bool buttonState = digitalRead(BUTTON_PIN);
 
if (buttonState == LOW && lastButton == HIGH)
{

Serial.print("Manually Moving ");
Serial.print(moveSteps);
Serial.println(" steps");

moveMotor(moveSteps);
manualStep();
delay(50); // debounce

}
 
lastButton = buttonState;
}
 
void moveMotor(long steps)
{
for(long i = 0; i < steps; i++)
{
manualStep();
}
}
 
void manualStep()
{
digitalWrite(STEP_PIN, HIGH);
delayMicroseconds(500);
 
digitalWrite(STEP_PIN, LOW);
delayMicroseconds(500);
}


