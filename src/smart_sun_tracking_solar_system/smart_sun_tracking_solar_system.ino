#include <ESP32Servo.h>

// Servo objects
Servo horizontalServo;
Servo verticalServo;

// LDR sensor pins
#define TOP_LEFT     32
#define TOP_RIGHT    33
#define BOTTOM_LEFT  34
#define BOTTOM_RIGHT 35

// Servo signal pins
#define HORIZONTAL_SERVO_PIN 18
#define VERTICAL_SERVO_PIN   19

// Servo positions
int horizontalPosition = 90;
int verticalPosition = 90;

// Mechanical movement limits
const int HORIZONTAL_MIN = 10;
const int HORIZONTAL_MAX = 170;

const int VERTICAL_MIN = 20;
const int VERTICAL_MAX = 160;

// Tracking sensitivity
const int tolerance = 50;

// Servo movement speed
const int stepSize = 1;

void setup()
{
    Serial.begin(115200);

    // Configure servo frequency
    horizontalServo.setPeriodHertz(50);
    verticalServo.setPeriodHertz(50);

    // Attach servos
    horizontalServo.attach(
        HORIZONTAL_SERVO_PIN, 500, 2400
    );

    verticalServo.attach(
        VERTICAL_SERVO_PIN, 500, 2400
    );

    // Set initial position
    horizontalServo.write(horizontalPosition);
    verticalServo.write(verticalPosition);

    delay(1000);

    Serial.println("SMART SUN TRACKING SYSTEM STARTED");
}

void loop()
{
    // Read all four LDR sensors
    int topLeft = analogRead(TOP_LEFT);
    int topRight = analogRead(TOP_RIGHT);

    int bottomLeft = analogRead(BOTTOM_LEFT);
    int bottomRight = analogRead(BOTTOM_RIGHT);

    // Calculate average light intensity
    int topAverage = (topLeft + topRight) / 2;
    int bottomAverage = (bottomLeft + bottomRight) / 2;

    int leftAverage = (topLeft + bottomLeft) / 2;
    int rightAverage = (topRight + bottomRight) / 2;

    // Calculate directional differences
    int verticalDifference = topAverage - bottomAverage;
    int horizontalDifference = leftAverage - rightAverage;

    // Horizontal tracking
    if (abs(horizontalDifference) > tolerance)
    {
        if (horizontalDifference > 0)
        {
            horizontalPosition -= stepSize;
        }
        else
        {
            horizontalPosition += stepSize;
        }

        horizontalPosition = constrain(
            horizontalPosition,
            HORIZONTAL_MIN,
            HORIZONTAL_MAX
        );

        horizontalServo.write(horizontalPosition);
    }

    // Vertical tracking
    if (abs(verticalDifference) > tolerance)
    {
        if (verticalDifference > 0)
        {
            verticalPosition += stepSize;
        }
        else
        {
            verticalPosition -= stepSize;
        }

        verticalPosition = constrain(
            verticalPosition,
            VERTICAL_MIN,
            VERTICAL_MAX
        );

        verticalServo.write(verticalPosition);
    }

    // Display sensor readings
    Serial.println("---------------------------");

    Serial.print("Top Left: ");
    Serial.println(topLeft);

    Serial.print("Top Right: ");
    Serial.println(topRight);

    Serial.print("Bottom Left: ");
    Serial.println(bottomLeft);

    Serial.print("Bottom Right: ");
    Serial.println(bottomRight);

    Serial.print("Horizontal Position: ");
    Serial.println(horizontalPosition);

    Serial.print("Vertical Position: ");
    Serial.println(verticalPosition);

    delay(100);
}
