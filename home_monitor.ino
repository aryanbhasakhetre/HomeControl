/*
 * IoT Smart Home Monitor
 * Gas detection + Temperature/Humidity monitoring + Relay control
 *
 * Author: Aryan Bhasakhetre
 * Hardware: Arduino Uno + MQ-135 + DHT11 + Relay + Buzzer + LCD (I2C)
 *
 * Wiring:
 *   MQ-135 AO   → A0
 *   DHT11 Data  → D4
 *   Relay IN    → D7  (controls fan/light)
 *   Buzzer      → D8
 *   LCD SDA     → A4
 *   LCD SCL     → A5
 */

#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHT_PIN       4
#define DHT_TYPE      DHT11
#define GAS_PIN       A0
#define RELAY_PIN     7
#define BUZZER_PIN    8

// Thresholds
#define GAS_THRESHOLD   400    // Raw ADC value — calibrate for your sensor
#define TEMP_THRESHOLD  32.0   // Degrees Celsius — relay triggers above this

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change 0x27 to 0x3F if LCD not found

void setup() {
  Serial.begin(9600);
  dht.begin();

  lcd.init();
  lcd.backlight();

  pinMode(RELAY_PIN,  OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Default: relay OFF, buzzer OFF
  digitalWrite(RELAY_PIN,  HIGH); // HIGH = OFF for most relay modules
  digitalWrite(BUZZER_PIN, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Smart Home v1.0");
  delay(2000);
  lcd.clear();

  Serial.println("Timestamp(ms),Gas(ADC),Temp(C),Humidity(%),GasAlert,RelayON");
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity    = dht.readHumidity();
  int   gasLevel    = analogRead(GAS_PIN);

  // Validate DHT readings
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT read error — retrying...");
    delay(1000);
    return;
  }

  bool gasAlert  = (gasLevel > GAS_THRESHOLD);
  bool relayOn   = (temperature > TEMP_THRESHOLD) || gasAlert;

  // Control relay (fan/ventilation)
  digitalWrite(RELAY_PIN, relayOn ? LOW : HIGH); // LOW = ON for most modules

  // Buzzer alert for gas
  if (gasAlert) {
    tone(BUZZER_PIN, 1000, 500); // 1kHz beep for 500ms
  } else {
    noTone(BUZZER_PIN);
  }

  // LCD display — row 0: temp/humidity, row 1: gas status
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print("C H:");
  lcd.print(humidity, 0);
  lcd.print("%  ");

  lcd.setCursor(0, 1);
  lcd.print("Gas:");
  lcd.print(gasLevel);
  lcd.print(gasAlert ? " ALERT! " : " OK     ");

  // Serial log (CSV format — easy to plot in Python/Excel)
  Serial.print(millis());       Serial.print(",");
  Serial.print(gasLevel);       Serial.print(",");
  Serial.print(temperature);    Serial.print(",");
  Serial.print(humidity);       Serial.print(",");
  Serial.print(gasAlert ? 1:0); Serial.print(",");
  Serial.println(relayOn  ? 1:0);

  delay(2000); // Read every 2 seconds
}
