#include <TimersIEC.h>

const int PINO_GATILHO = 2; // Botão de início de ciclo
const int PINO_SIRENE  = 13; // Buzzer/Sirene de aviso

// Configura o TP para gerar um pulso exato de 2000ms (2 segundos)
TP pulsoSirene(2000);

void setup() {
  pinMode(PINO_GATILHO, INPUT_PULLUP);
  pinMode(PINO_SIRENE, OUTPUT);
}

void loop() {
  bool dispararCiclo = (digitalRead(PINO_GATILHO) == LOW);
  
  // Executa o temporizador TP
  // Cria um pulso isolado na saída Q, ignorando variações na entrada até terminar
  pulsoSirene.rodar(dispararCiclo);
  
  // Ativa a sirene
  digitalWrite(PINO_SIRENE, pulsoSirene.Q);
}
