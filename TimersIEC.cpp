#include "TimersIEC.h"

// ==========================================
// IMPLEMENTAÇÃO TON
// ==========================================
TON::TON(unsigned long presetTime) {
  PT = presetTime;
  ET = 0;
  Q = false;
  lastIN = false;
  startMillis = 0;
}

bool TON::rodar(bool IN) {
  if (IN) {
    if (!lastIN) startMillis = millis();
    ET = millis() - startMillis;
    if (ET >= PT) {
      ET = PT;
      Q = true;
    }
  } else {
    ET = 0;
    Q = false;
  }
  lastIN = IN;
  return Q;
}

// ==========================================
// IMPLEMENTAÇÃO TOF
// ==========================================
TOF::TOF(unsigned long presetTime) {
  PT = presetTime;
  ET = 0;
  Q = false;
  lastIN = false;
  startMillis = 0;
}

bool TOF::rodar(bool IN) {
  if (IN) {
    Q = true;
    ET = 0;
  } else {
    if (lastIN) startMillis = millis();
    
    if (Q) {
      ET = millis() - startMillis;
      if (ET >= PT) {
        ET = PT;
        Q = false;
      }
    }
  }
  lastIN = IN;
  return Q;
}

// ==========================================
// IMPLEMENTAÇÃO TP
// ==========================================
TP::TP(unsigned long presetTime) {
  PT = presetTime;
  ET = 0;
  Q = false;
  lastIN = false;
  startMillis = 0;
}

bool TP::rodar(bool IN) {
  if (IN && !lastIN && !Q) {
    Q = true;
    startMillis = millis();
  }

  if (Q) {
    ET = millis() - startMillis;
    if (ET >= PT) {
      ET = PT;
      Q = false;
    }
  } else {
    ET = 0;
  }
  
  lastIN = IN;
  return Q;
}