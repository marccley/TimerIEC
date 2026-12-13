#ifndef TimersIEC_H
#define TimersIEC_H

#include <Arduino.h>

// ==========================================
// TEMPORIZADOR TON (Timer On-Delay)
// ==========================================
struct TON {
  unsigned long PT; 
  unsigned long ET; 
  bool Q;           
  
  private:
    unsigned long startMillis; 
    bool lastIN;              

  public:
    TON(unsigned long presetTime = 0);
    bool rodar(bool IN);
};

// ==========================================
// TEMPORIZADOR TOF (Timer Off-Delay)
// ==========================================
struct TOF {
  unsigned long PT; 
  unsigned long ET; 
  bool Q;           
  
  private:
    unsigned long startMillis;
    bool lastIN;

  public:
    TOF(unsigned long presetTime = 0);
    bool rodar(bool IN);
};

// ==========================================
// TEMPORIZADOR TP (Timer Pulse)
// ==========================================
struct TP {
  unsigned long PT; 
  unsigned long ET; 
  bool Q;           
  
  private:
    unsigned long startMillis;
    bool lastIN;

  public:
    TP(unsigned long presetTime = 0);
    bool rodar(bool IN);
};

#endif
