#include <TimersIEC.h>

const int PINO_BOTAO = 2; // Botão de pulso (sensor de presença)
const int PINO_LUZ   = 13; // Lâmpada da garagem

// Configura o TOF para 5000ms (5 segundos de retardo para desligar)
TOF temporizadorLuz(5000);

void setup() {
  pinMode(PINO_BOTAO, INPUT_PULLUP);
  pinMode(PINO_LUZ, OUTPUT);
}

void loop() {
  bool presencaDetectada = (digitalRead(PINO_BOTAO) == LOW);
  
  // Executa o temporizador TOF
  // Q liga imediatamente com a entrada, e fica ligado por PT ms após a entrada cair
  temporizadorLuz.rodar(presencaDetectada);
  
  // Controla a lâmpada física
  digitalWrite(PINO_LUZ, temporizadorLuz.Q);
}
