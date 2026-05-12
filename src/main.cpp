#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

// configuração dos leds e botão
#define LEDR 5
#define LEDG 6
#define LEDY 7
#define BNT 2


// rotina de interrupção do botão 
volatile bool ledState = LOW;
void InterruptRoutine() {
  ledState = !ledState;
  digitalWrite(LEDR, ledState);
}

// task1
void TaskBlinkY(void *pvParameters) {
  // setup inicial
  pinMode(LEDY, OUTPUT);
  bool estadoLed = true;

  while (true) {  // não deixa a tarefa morrer
    digitalWrite(LEDY, estadoLed);
    estadoLed = !estadoLed;
    vTaskDelay(300 / portTICK_PERIOD_MS); // joga a task para o estado bloqueado por 300 milisegundos 
  }
}

// task 2
void TaskBlinkG(void *pvParameters) {
  pinMode(LEDY, OUTPUT);

  bool estadoLed = true;
  while (true) {
    digitalWrite(LEDG, estadoLed);
    estadoLed = !estadoLed;
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
}
void setup() {
  pinMode(LEDR, OUTPUT);
  pinMode(BNT, INPUT_PULLUP);

  // configuração da interrupção
  attachInterrupt(digitalPinToInterrupt(BNT), InterruptRoutine, FALLING);

  xTaskCreate(TaskBlinkY, "Blink 1", 128, NULL, 1, NULL);
  xTaskCreate(TaskBlinkG, "Blink 2", 128, NULL, 1, NULL);
}

// deixar vazio pois também é uma task
void loop() {}
