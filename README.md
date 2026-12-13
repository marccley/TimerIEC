# TimerIEC

TimerIEC is a lightweight Arduino library that implements three non-blocking timer types inspired by the IEC 61131-3 PLC timers. It measures elapsed time with `millis()`, so your sketch can continue running while a timer is active.

[Leia em português](README_pt.md)

## Timer types

| Type | Behavior |
| --- | --- |
| `TON` | On-delay. `Q` turns on after `IN` stays true for `PT`; setting `IN` false resets the timer and output. |
| `TOF` | Off-delay. `Q` turns on while `IN` is true and stays on for `PT` after `IN` becomes false. |
| `TP` | Pulse. A rising edge on `IN` turns `Q` on for `PT`. Further input changes are ignored while the pulse is active. |

## Installation

Copy `TimersIEC.h` and `TimersIEC.cpp` into your Arduino library folder, or place them alongside your sketch. Include the library with:

```cpp
#include <TimersIEC.h>
```

## Quick start

Preset times are in milliseconds. Call each timer's `rodar()` method on every pass through `loop()`.

```cpp
#include <TimersIEC.h>

const int BUTTON_PIN = 2;
const int TON_LED_PIN = 11;
const int TOF_LED_PIN = 12;
const int TP_LED_PIN = 13;

TON onDelay(3000);  // 3 seconds
TOF offDelay(4000); // 4 seconds
TP pulse(2000);     // 2-second pulse

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(TON_LED_PIN, OUTPUT);
  pinMode(TOF_LED_PIN, OUTPUT);
  pinMode(TP_LED_PIN, OUTPUT);
}

void loop() {
  const bool input = digitalRead(BUTTON_PIN) == LOW;

  onDelay.rodar(input);
  offDelay.rodar(input);
  pulse.rodar(input);

  digitalWrite(TON_LED_PIN, onDelay.Q);
  digitalWrite(TOF_LED_PIN, offDelay.Q);
  digitalWrite(TP_LED_PIN, pulse.Q);
}
```

## Timer state

Each timer instance exposes these public fields:

- `PT` (`unsigned long`): preset duration in milliseconds. It can be changed at runtime.
- `ET` (`unsigned long`): elapsed time in milliseconds.
- `Q` (`bool`): current output state.

`rodar(bool IN)` updates the timer and returns the current value of `Q`. The timer objects retain their own state, so create a separate instance for each independent timer.

## Examples

The [`examples/`](examples/) folder contains sketches for a `TON` button filter, a `TOF` courtesy light, and a `TP` warning siren.

## License

This project is available under the MIT License. See [LICENSE](LICENSE) for details.
