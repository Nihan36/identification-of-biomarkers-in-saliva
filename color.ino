/*
 * This ESP32 code is created by esp32io.com
 *
 * This ESP32 code is released in the public domain
 *
 * For more detail (instruction and wiring diagram), visit https://esp32io.com/tutorials/esp32-tcs3200d-tcs230-color-sensor
 */

// Define color sensor pins
#define PIN_S0 15            // The ESP32 pin connected to the S0 of the color module
#define PIN_S1 2           // The ESP32 pin connected to the S1 of the color module
#define PIN_S2 18            // The ESP32 pin connected to the S2 of the color module
#define PIN_S3 5             // The ESP32 pin connected to the S3 of the color module
#define PIN_sensorOut 19     // The ESP32 pin connected to the OUT of the color module

// Variables for Color Pulse Width Measurements
int redPW = 0;
int greenPW = 0;
int bluePW = 0;

// Variables to track min and max pulse widths for calibration
int redMin = 10000, redMax = 0;
int greenMin = 10000, greenMax = 0;
int blueMin = 10000, blueMax = 0;

void setup() {
  // Set S0 - S3 as outputs
  pinMode(PIN_S0, OUTPUT);
  pinMode(PIN_S1, OUTPUT);
  pinMode(PIN_S2, OUTPUT);
  pinMode(PIN_S3, OUTPUT);

  // Set Pulse Width scaling to 20%
  digitalWrite(PIN_S0, HIGH);
  digitalWrite(PIN_S1, LOW);

  // Set Sensor output as input
  pinMode(PIN_sensorOut, INPUT);

  // Setup Serial Monitor
  Serial.begin(9600);

  Serial.println("=== TCS3200 Calibration ===");
  Serial.println("Point the sensor at different objects (white, black, colors).");
  Serial.println("Min and Max values are tracked automatically.");
  Serial.println("When values look stable, note them down for the next code.");
  Serial.println("------------------------------------------");
}

void loop() {
  // Read Red Pulse Width
  redPW = getRedPW();
  // Delay to stabilize sensor
  delay(200);

  // Read Green Pulse Width
  greenPW = getGreenPW();
  // Delay to stabilize sensor
  delay(200);

  // Read Blue Pulse Width
  bluePW = getBluePW();
  // Delay to stabilize sensor
  delay(200);

  // Update min and max values
  if (redPW < redMin) redMin = redPW;
  if (redPW > redMax) redMax = redPW;

  if (greenPW < greenMin) greenMin = greenPW;
  if (greenPW > greenMax) greenMax = greenPW;

  if (bluePW < blueMin) blueMin = bluePW;
  if (bluePW > blueMax) blueMax = bluePW;

  // Print the pulse width values with min/max
  Serial.print("Red PW = ");
  Serial.print(redPW);
  Serial.print(" - Green PW = ");
  Serial.print(greenPW);
  Serial.print(" - Blue PW = ");
  Serial.println(bluePW);

  Serial.print("  Min -> R:");
  Serial.print(redMin);
  Serial.print(" G:");
  Serial.print(greenMin);
  Serial.print(" B:");
  Serial.println(blueMin);

  Serial.print("  Max -> R:");
  Serial.print(redMax);
  Serial.print(" G:");
  Serial.print(greenMax);
  Serial.print(" B:");
  Serial.println(blueMax);

  Serial.println("------------------------------------------");

  delay(1000);
}

// Function to read Red Pulse Widths
int getRedPW() {
  // Set sensor to read Red only
  digitalWrite(PIN_S2, LOW);
  digitalWrite(PIN_S3, LOW);
  // Read the Pulse Width
  int PW = pulseIn(PIN_sensorOut, LOW);
  // Return the value
  return PW;
}

// Function to read Green Pulse Widths
int getGreenPW() {
  // Set sensor to read Green only
  digitalWrite(PIN_S2, HIGH);
  digitalWrite(PIN_S3, HIGH);
  // Read the Pulse Width
  int PW = pulseIn(PIN_sensorOut, LOW);
  // Return the value
  return PW;
}

// Function to read Blue Pulse Widths
int getBluePW() {
  // Set sensor to read Blue only
  digitalWrite(PIN_S2, LOW);
  digitalWrite(PIN_S3, HIGH);
  // Read the Pulse Width
  int PW = pulseIn(PIN_sensorOut, LOW);
  // Return the value
  return PW;
}
