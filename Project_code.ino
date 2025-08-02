#define BLYNK_TEMPLATE_ID "TMPL3MzIDhkiJ"
#define BLYNK_TEMPLATE_NAME "Food Dispenser"

#include <BlynkSimpleEsp32.h>  // Make sure this is correct for Blynk 1.0 or Blynk Legacy
#include <DHT.h>
#include <ESP32Servo.h>  // Using the ESP32Servo library (not ESP32Servo360)

// Blynk Credentials
char auth[] = "4S4eO5HOevG1BJmAO2ADxkyV16PsSQ3W";
char ssid[] = "Helloo";
char pass[] = "sshettys190";

// Pin Definitions
#define TRIG_PIN 4
#define ECHO_PIN 5
#define DHT_PIN 15
#define IR_PIN 18
#define SERVO_PIN 19  // Pin connected to the servo

// DHT Sensor Configuration
#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

// Servo Configuration (Using ESP32Servo)
Servo feederServo;  // Create a Servo object

float temperature, humidity;
long duration;
int distance;

#define VPIN_TEMP V1
#define VPIN_HUMIDITY V2
#define VPIN_MANUAL_FEED V4

void setup() {
  Serial.begin(115200);

  // Blynk Setup
  Blynk.begin(auth, ssid, pass);
  while (Blynk.connect() == false) {
    Serial.println("Connecting to Blynk...");
    delay(1000);
  }
  Serial.println("Blynk Connected!");

  // Sensor Initialization
  dht.begin();
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_PIN, INPUT);

  // Servo Initialization
  feederServo.attach(SERVO_PIN);  // Attach the servo to the control pin
  feederServo.write(0);           // Set the servo to the initial (closed) position
}

void loop() {
  Blynk.run();

  // Read Temperature and Humidity
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
  } else {
    Blynk.virtualWrite(VPIN_TEMP, temperature);
    Blynk.virtualWrite(VPIN_HUMIDITY, humidity);
  }

  // Measure distance (Ultrasonic sensor)
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration * 0.034 / 2;
}

// Dispense Food Function (updated for ESP32Servo)
void dispenseFood() {
  feederServo.write(90);  // Open the servo (move to 90 degrees)
  delay(2000);            // Wait for 2 seconds
  feederServo.write(0);   // Close the servo (move back to 0 degrees)
}

BLYNK_WRITE(VPIN_MANUAL_FEED) {
  int buttonState = param.asInt();
  if (buttonState == 1) {
    dispenseFood();  // Dispense food when the button is pressed in the app
  }
}
