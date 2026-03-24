// Pin definitions
int tempPin = A0;      
int motorPin = 5;      

float temperature = 0;
int pwmValue = 0;

void setup()
{
  pinMode(motorPin, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  int sensorValue = analogRead(tempPin);

  // Convert to voltage
  float voltage = sensorValue * (5.0 / 1023.0);

  // Convert to temperature (TMP36)
  temperature = (voltage - 0.5) * 100;

  // PWM logic
  if (temperature < 27)
  {
    pwmValue = 0;  // Motor OFF
  }
  else if (temperature >= 27 && temperature < 40)
  {
    pwmValue = (temperature-27.0)*255/(40.0-27.0); // Linear increase
  }
  else
  {
    pwmValue = 255; // Max speed
  }

  // Apply PWM
  analogWrite(motorPin, pwmValue);

  // Print values
  Serial.print("Temperature: ");
  Serial.print((int)(temperature+0.5));
  Serial.print(" °C | PWM: ");
  Serial.println(pwmValue);

  delay(500);
}