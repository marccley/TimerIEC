#include <TimersIEC.h>

const int PINO_SENSOR = 2; // Sensor de nível (Simulado com botão)
const int PINO_ALARME = 13; // LED indicador de Alarme Crítico

// Configura o TON para 3000ms (3 segundos)
TON alarmeTanque(3000); 

void setup() {
  pinMode(PINO_SENSOR, INPUT_PULLUP);
  pinMode(PINO_ALARME, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // Ativo em nível lógico Baixo (LOW) devido ao resistor interno PULLUP
  bool sensorAtivado = (digitalRead(PINO_SENSOR) == LOW);
  
  // Executa o temporizador TON
  alarmeTanque.rodar(sensorAtivado);
  
  // Aciona a saída se o sensor ficar ativo direto pelo tempo PT
  digitalWrite(PINO_ALARME, alarmeTanque.Q);

  // Monitora o tempo decorrido no Monitor Serial
  if (alarmeTanque.ET > 0 && alarmeTanque.ET < alarmeTanque.PT) {
    Serial.print("Filtrando ruido... Tempo decorrido: ");
    Serial.print(alarmeTanque.ET);
    Serial.println(" ms");
  }
}
