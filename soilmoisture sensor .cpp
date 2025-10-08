#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize the LCD with I2C address 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define soilWet 500 // Define max value we consider soil 'wet'
#define soilDry 750 // Define min value we consider soil 'dry'

// Sensor pins
#define sensorPower 7
#define sensorPin A0

// Relay pin for the DC motor pump
#define relayPin 3

void setup()
{
    pinMode(sensorPower, OUTPUT);
    pinMode(relayPin, OUTPUT);
    digitalWrite(sensorPower, LOW); // Initially keep the sensor OFF
    digitalWrite(relayPin, LOW);    // Initially keep the relay OFF (pump OFF)

    // Initialize the LCD
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Soil Moisture:");

    Serial.begin(9600); // Start serial communication
}

void loop()
{
    int moisture = readSensor(); // Get the reading
    Serial.print("Analog Output: ");
    Serial.println(moisture);

    lcd.setCursor(0, 1); // Set cursor to the second line
    // Determine status, display it on the LCD, and control the pump
    if (moisture < soilWet)
    {
        lcd.print("Too Wet       "); // Clear remaining characters
        digitalWrite(relayPin, LOW); // Turn OFF pump
        Serial.println("Status: Soil is too wet");
    }
    else if (moisture >= soilWet && moisture < soilDry)
    {
        lcd.print("Perfect       ");
        digitalWrite(relayPin, LOW); // Turn OFF pump
        Serial.println("Status: Soil moisture is perfect");
    }
    else
    {
        lcd.print("Too Dry       ");
        digitalWrite(relayPin, HIGH); // Turn ON pump
        Serial.println("Status: Soil is too dry - time to water!");
    }

    delay(1000); // Delay for testing (adjust for actual use case)
    Serial.println();
}

// Function to read the sensor value
int readSensor()
{
    digitalWrite(sensorPower, HIGH); // Turn sensor ON
    delay(10);                       // Allow power to stabilize
    int val = analogRead(sensorPin); // Read analog value
    digitalWrite(sensorPower, LOW);  // Turn sensor OFF
    return val;                      // Return the value
}