#include <Arduino.h>

const int SOUND_PIN = 12;  // для управления звуком
const int LIGHT_PIN = 11;  // для управления светом

const unsigned long ACTIVATION_DURATION = 3000; // 15 секунд
const unsigned long BLINK_INTERVAL = 500;        // Интервал мигания 500 мс
const unsigned long SOUND_DELAY = 200;           // Задержка между воспроизведениями звука 100 мс

bool isActive = false;
unsigned long activationStartTime = 0;
unsigned long lastBlinkTime = 0;
bool lightState = false;

void setup() {
  Serial.begin(115200);

  pinMode(SOUND_PIN, OUTPUT);
  pinMode(LIGHT_PIN, OUTPUT);

  digitalWrite(SOUND_PIN, LOW);
  digitalWrite(LIGHT_PIN, LOW);

  Serial.println("Device is ready.");
}

void loop() {
  // Проверяем на наличие новой команды через Serial
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    Serial.print("Received command: ");
    Serial.println(command);
    command.trim();
    if (command == "Ping") {
        Serial.println("Pong");  // Отправляем ответ на "Ping"
    } else if (command == "On") {
      activateAlarm();
    } else if (command == "Off") {
      deactivateAlarm();
    } else {
      Serial.println("Unknown command");
    }
  }

  // Проверяем состояние сигналов при активации
  if (isActive) {
    unsigned long currentTime = millis();

    // Проверяем, прошло ли время активации
    if (currentTime - activationStartTime < ACTIVATION_DURATION) {
      
      // Мигание светодиодом с интервалом BLINK_INTERVAL
      if (currentTime - lastBlinkTime >= BLINK_INTERVAL) {
        lastBlinkTime = currentTime;
        lightState = !lightState;
        digitalWrite(LIGHT_PIN, lightState);
      }

      // Генерируем звук на частоте 1000 Гц с интервалом SOUND_DELAY
      if (currentTime % (2 * SOUND_DELAY) < SOUND_DELAY) {
        tone(SOUND_PIN, 1000);
      } else {
        noTone(SOUND_PIN);
      }

    } else {
      deactivateAlarm(); // Время вышло, деактивируем сигнализацию
    }
  }
}

void activateAlarm() {
  isActive = true;
  activationStartTime = millis();
  lastBlinkTime = millis();  // Сброс времени для мигания
  Serial.println("Alarm activated!");
}

void deactivateAlarm() {
  isActive = false;
  digitalWrite(SOUND_PIN, LOW);
  digitalWrite(LIGHT_PIN, LOW);
  noTone(SOUND_PIN);  // Убедитесь, что звук остановлен
  Serial.println("Alarm deactivated!");
}