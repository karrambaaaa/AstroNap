#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Адрес дисплея 0x27, размер 16x2
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Настройка DHT-сенсора
#define DHTPIN 6      // Пин подключения DHT-сенсора
#define DHTTYPE DHT11 // Модель датчика: DHT11 или DHT22
DHT dht(DHTPIN, DHTTYPE);

const int potPin = A0;    // Пин для потенциометра
const int buttonPin = 2;  // Пин для кнопки
const int dirPin1 = 3;    // Направление 1 (вперед)
const int dirPin2 = 4;    // Направление 2 (назад)
const int enablePin = 5;  // Пин для управления скоростью (ШИМ)

int buttonState = 0;
int lastButtonState = 0;
int motorDirection = 1; // 1 - вперед, -1 - назад

void setup() {
  pinMode(potPin, INPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(dirPin1, OUTPUT);
  pinMode(dirPin2, OUTPUT);
  pinMode(enablePin, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Speed: 0.0 m/s");

  dht.begin();
}

void loop() {
  buttonState = digitalRead(buttonPin);
  if (buttonState == LOW && lastButtonState == HIGH) {
    motorDirection *= -1;
    delay(200);
  }
  lastButtonState = buttonState;

  int potValue = analogRead(potPin);
  int motorSpeed = map(potValue, 0, 1023, 0, 255);

  float realSpeed = map(potValue, 0, 1023, 0, 300) / 10.0;

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error");
    delay(3000);
    return;
  }

  if (temperature > 33) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temperature High");
    delay(3000);
  } 
  else if (humidity > 50) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("High Humidity");
    delay(3000);
  } 
  else {
    lcd.setCursor(0, 0);
    lcd.print("Speed: ");
    lcd.print(realSpeed, 1);
    lcd.print(" m/s   ");
    lcd.setCursor(0, 1);
    lcd.print("T:");
    lcd.print(temperature, 1);
    lcd.print("C H:");
    lcd.print(humidity, 1);
    lcd.print("% ");
  }

  if (motorDirection == 1) {
    digitalWrite(dirPin1, HIGH);
    digitalWrite(dirPin2, LOW);
  } else {
    digitalWrite(dirPin1, LOW);
    digitalWrite(dirPin2, HIGH);
  }

  analogWrite(enablePin, motorSpeed);
}
