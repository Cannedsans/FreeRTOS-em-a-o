# FreeRTOS em ação

Código de como 3 leds podem ser controlados através do freeRTOS, tasks como essas:

```cpp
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
```

controlam um led o qual irá *'revezar'* com outra task igual a essa graças ao `scheduler`:

![scheduler](media/scheduler.png)