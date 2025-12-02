/*
  Takna Halimbawa 05 – Di-Bumabalakid na Makina ng Hangganing-Estado (Non-Blocking Finite-State Machine)

  Layunin:
    Ipakita kung paano bumuo ng simpleng finite-state machine (FSM) sa
    non-blocking na paraan gamit ang Takna monotonic timer. Ang FSM ay
    pundasyon ng mas komplikadong firmware tulad ng protocol handlers,
    device managers, network connectors, at iba pa.

  Paglalarawan:
    Ang halimbawang ito ay may tatlong estado:

      • STATE_STARTING  – naghahanda; may 1-segundong timeout
      • STATE_RUNNING   – pangunahing operasyon; may periodic action
      • STATE_ERROR     – fallback state kapag lumampas sa timeout

    Ang bawat estado ay:
      — hindi gumagamit ng `delay()`
      — pinapatakbo batay sa oras (non-blocking)
      — may malinaw na paglipat (transition) tungo sa susunod na estado

  Bakit Mahalaga ang FSM:
    — Malinis ang paghahati ng lohika ng system
    — Madaling magdagdag ng bagong estado o behavior
    — Tumutugma sa PMMS philosophy: predictable, simple, composable
    — Hindi nasasakal ang loop gamit ang `delay()`
    
  Board Compatibility:
    Compatible sa lahat ng Arduino-style boards (Nano ESP32, ESP32 series,
    AVR, at iba pa).

*/

#include <Arduino.h>
#include <takna.h>

// --- DEPINISYON NG MGA ESTADO ---
enum SystemState {
  STATE_STARTING,
  STATE_RUNNING,
  STATE_ERROR
};

SystemState currentState = STATE_STARTING;

// --- INTERNAL TIMERS ---
uint64_t stateStartTime = 0;     // Kailan pumasok sa estado
uint64_t heartbeatTimer = 0;     // Para sa ESTADO_TUMATAKBO behavior

void enterState(SystemState newState) {
  currentState = newState;
  stateStartTime = takna_monotonic_ms();

  switch (newState) {
    case STATE_STARTING:
      Serial.println("=> Pumasok: ESTADO_SINISIMULAN");
      break;

    case STATE_RUNNING:
      Serial.println("=> Pumasok: ESTADO_TUMATAKBO");
      break;

    case STATE_ERROR:
      Serial.println("=> Pumasok: ESTADO_ERROR");
      break;
  }
}

void setup() {
  Serial.begin(115200);

  takna_init();

  // Subukang palitan ang estado sa simula
  // o direktang pumunta sa ERROR para sa testing
  enterState(STATE_STARTING); 
  // enterState(STATE_RUNNING);
  // enterState(STATE_ERROR);

}

void loop() {
  uint64_t now = takna_monotonic_ms();

  switch (currentState) {

    // -------------------------------
    //  ESTADO_SINISIMULAN
    // -------------------------------
    case STATE_STARTING:
      if (now - stateStartTime >= 1000) {   // 1-segundong paghahanda
        // Kunwari matagumpay na pagsisimula; palitan kung may tunay na pagtsek
        bool ok = true;

        if (ok) {
          enterState(STATE_RUNNING);
        } else {
          enterState(STATE_ERROR);
        }
      }
      break;

    // -------------------------------
    //  ESTADO_TUMATAKBO
    // -------------------------------
    case STATE_RUNNING:
      // Tibok bawat 750 ms
      if (now - heartbeatTimer >= 750) {
        heartbeatTimer = now;
        Serial.println("[TUMATAKBO] Tibok");
      }

      // Placeholder para sa iba pang mga gawain sa estado ng paggawa.
      break;

    // -------------------------------
    //  ESTADO_ERROR
    // -------------------------------
    case STATE_ERROR:
      // Katangian ng error: magprint bawat 2 segundo
      if (now - heartbeatTimer >= 2000) {
        heartbeatTimer = now;
        Serial.println("[ERROR] Ang sistema ay nagkaroon ng pagkabigo.");
      }
      break;
  }
}
