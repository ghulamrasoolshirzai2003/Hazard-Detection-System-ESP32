/*
 * Fire Alarm System Project Code - Revised for Debugging and Testing
 * -------------------------------------------------------------------
 * Current Ambient Readings: Temp: 41.5C | Gas: 153
 * Test Thresholds:
 * LED (Temp) set to 45.0C (Hold sensor to activate)
 * Piezo (Gas) set to 170 (Should be OFF in clean air)
 */

float temp;
float vout;
float vout1;
int LED = 13;
int gasSensor;
int piezo = 7;

// --- Thresholds for Testing ---
const float TEMP_TEST_THRESHOLD = 45.0; // LED will turn ON if temp >= 45.0 C
const int GAS_TEST_THRESHOLD = 170;     // Buzzer will turn ON if gasSensor >= 170

void setup()
{
  pinMode(A0, INPUT); 
  pinMode(A1, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(piezo, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  // --- 1. Read and Calculate Temperature (LM35) ---
  vout = analogRead(A1);
  vout1 = (vout / 1023) * 5000;
  temp = (vout1 - 500) / 10;
  
  // --- 2. Read Gas/Smoke Sensor (MQ2) ---
  gasSensor = analogRead(A0);
  
  // --- 3. Serial Output for Debugging ---
  Serial.print("Temperature (C): ");
  Serial.print(temp);
  Serial.print(" | Gas Reading: ");
  Serial.println(gasSensor);

  // --- 4. Alarm Logic: LED (Temperature Check) ---
  if (temp >= TEMP_TEST_THRESHOLD)
  {
    digitalWrite(LED, HIGH);
  }
  else
  {
    digitalWrite(LED, LOW);
  }
  
  // --- 5. Alarm Logic: Piezo Buzzer (Gas/Smoke Check) ---
  if (gasSensor >= GAS_TEST_THRESHOLD)
  {
    digitalWrite(piezo, HIGH);
  }
  else
  {
    digitalWrite(piezo, LOW);
  }
  
  // Delay to prevent flooding the Serial Monitor and stabilize readings
  delay(500); 
}