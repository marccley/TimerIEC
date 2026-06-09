# TimerIEC - Biblioteca de Temporizadores Industriais para Arduino

A **TimersIEC** é uma biblioteca leve para Arduino que replica o comportamento dos temporizadores industriais da norma **IEC 61131-3** (usados em CLPs/PLCs). Ela permite criar lógicas de tempo complexas sem bloquear a execução do código principal (não utiliza a função `delay()`), baseando-se na função nativa `millis()`.

---

## ⚙️ Temporizadores Disponíveis

### 1. TON (Timer On-Delay / Retardo na Energização)
* **Comportamento:** Quando a entrada `IN` liga, a contagem de tempo começa. A saída `Q` só liga se `IN` permanecer ligada durante todo o tempo programado (`PT`). Se `IN` desligar, o tempo reseta imediatamente.
* **Uso comum:** Filtros de ruído em botões (debounce), alarmes de falha retidos, partida sequencial de motores.

### 2. TOF (Timer Off-Delay / Retardo na Desenergização)
* **Comportamento:** Quando a entrada `IN` liga, a saída `Q` liga instantaneamente. Quando `IN` desliga, a saída `Q` permanece ligada e começa a contar o tempo. `Q` só desliga após o término do tempo programado (`PT`).
* **Uso comum:** Luz de cortesia (que apaga após um tempo), pós-ventilação de motores após desligamento.

### 3. TP (Timer Pulse / Pulso de Duração Fixa)
* **Comportamento:** Uma borda de subida (transição de falso para verdadeiro) na entrada `IN` dispara a saída `Q` por um tempo fixo definido em `PT`. Mudanças na entrada `IN` durante a contagem são completamente ignoradas.
* **Uso comum:** Acionamento de sirenes de aviso, injetores de lubrificante, pulsos de sinalização.

---

## 📂 Estrutura de Arquivos

Para instalar manualmente no seu projeto, coloque os seguintes arquivos na mesma pasta do seu sketch `.ino`:
* `TimersIEC.h` (Declarações das estruturas e variáveis)
* `TimersIEC.cpp` (Lógica de funcionamento dos temporizadores)

---

## 💻 Exemplo de Código

```cpp
#include "TimersIEC.h"

// Definição de pinos
const int BOTAO = 2;
const int LED_TON = 11;
const int LED_TOF = 12;
const int LED_TP  = 13;

// Inicialização dos temporizadores (tempo em milissegundos)
TON temporizadorOn(3000);  // 3 segundos para ligar
TOF temporizadorOff(4000); // 4 segundos para desligar após soltar
TP  temporizadorPulso(2000); // Gera um pulso exato de 2 segundos

void setup() {
  pinMode(BOTAO, INPUT_PULLUP);
  pinMode(LED_TON, OUTPUT);
  pinMode(LED_TOF, OUTPUT);
  pinMode(LED_TP, OUTPUT);
}

void loop() {
  // Entrada em nível lógico verdadeiro (true) quando o botão é pressionado
  bool entrada = (digitalRead(BOTAO) == LOW);

  // Executa e atualiza a lógica de cada temporizador
  temporizadorOn.rodar(entrada);
  temporizadorOff.rodar(entrada);
  temporizadorPulso.rodar(entrada);

  // Atualiza as saídas físicas com o estado de cada "Q"
  digitalWrite(LED_TON, temporizadorOn.Q);
  digitalWrite(LED_TOF, temporizadorOff.Q);
  digitalWrite(LED_TP, temporizadorPulso.Q);
}
```

---

## 🔍 Variáveis Internas Interativas

Cada instância possui variáveis que podem ser lidas a qualquer momento no seu código:
* `.PT` (unsigned long): Tempo programado de disparo (Preset Time) em ms. Pode ser alterado dinamicamente no código.
* `.ET` (unsigned long): Tempo decorrido atual (Elapsed Time) em ms. Útil para mostrar barras de progresso ou cronômetros em telas LCD/OLED.
* `.Q` (bool): Estado atual da saída do temporizador.