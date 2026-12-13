# TimerIEC

TimerIEC é uma biblioteca leve para Arduino que implementa três tipos de temporizadores não bloqueantes inspirados nos temporizadores de CLPs da norma IEC 61131-3. A medição do tempo usa `millis()`, permitindo que o sketch continue executando enquanto um temporizador está ativo.

[Read in English](README.md)

## Tipos de temporizador

| Tipo | Comportamento |
| --- | --- |
| `TON` | Retardo na energização. `Q` liga depois que `IN` permanece verdadeiro durante `PT`; ao definir `IN` como falso, o temporizador e a saída são reiniciados. |
| `TOF` | Retardo na desenergização. `Q` liga enquanto `IN` é verdadeiro e permanece ligada por `PT` depois que `IN` se torna falso. |
| `TP` | Pulso. Uma borda de subida em `IN` liga `Q` durante `PT`. Mudanças posteriores na entrada são ignoradas enquanto o pulso estiver ativo. |

## Instalação

Copie `TimersIEC.h` e `TimersIEC.cpp` para a pasta de bibliotecas do Arduino ou coloque-os junto ao seu sketch. Inclua a biblioteca assim:

```cpp
#include <TimersIEC.h>
```

## Início rápido

Os tempos predefinidos são expressos em milissegundos. Chame o método `rodar()` de cada temporizador em todas as passagens pelo `loop()`.

```cpp
#include <TimersIEC.h>

const int PINO_BOTAO = 2;
const int PINO_LED_TON = 11;
const int PINO_LED_TOF = 12;
const int PINO_LED_TP = 13;

TON retardoLigamento(3000); // 3 segundos
TOF retardoDesligamento(4000); // 4 segundos
TP pulso(2000); // pulso de 2 segundos

void setup() {
  pinMode(PINO_BOTAO, INPUT_PULLUP);
  pinMode(PINO_LED_TON, OUTPUT);
  pinMode(PINO_LED_TOF, OUTPUT);
  pinMode(PINO_LED_TP, OUTPUT);
}

void loop() {
  const bool entrada = digitalRead(PINO_BOTAO) == LOW;

  retardoLigamento.rodar(entrada);
  retardoDesligamento.rodar(entrada);
  pulso.rodar(entrada);

  digitalWrite(PINO_LED_TON, retardoLigamento.Q);
  digitalWrite(PINO_LED_TOF, retardoDesligamento.Q);
  digitalWrite(PINO_LED_TP, pulso.Q);
}
```

## Estado dos temporizadores

Cada instância disponibiliza estes campos públicos:

- `PT` (`unsigned long`): duração predefinida em milissegundos. Pode ser alterada durante a execução.
- `ET` (`unsigned long`): tempo decorrido em milissegundos.
- `Q` (`bool`): estado atual da saída.

`rodar(bool IN)` atualiza o temporizador e retorna o valor atual de `Q`. Cada objeto mantém seu próprio estado; crie uma instância separada para cada temporizador independente.

## Exemplos

A pasta [`examples/`](examples/) contém sketches de filtro de botão com `TON`, luz de cortesia com `TOF` e sirene de aviso com `TP`.

## Licença

Este projeto está disponível sob a licença MIT. Consulte [LICENSE](LICENSE) para ver os termos.

