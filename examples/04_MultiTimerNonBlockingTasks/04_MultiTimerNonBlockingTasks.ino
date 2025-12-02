/*
  Takna Halimbawa 04 – Maraming Tagatiyempong Gawain na Di-Bumabalakid (Multi-Timer Non-Blocking Tasks)

  Layunin:
    Ipakita kung paano magpatakbo ng ilang magkakaibang periodic tasks
    gamit ang isang monotonic timer mula sa Takna. Hindi gumamit ng `delay()`,
    kaya sabay-sabay na tumatakbo ang lahat ng gawain nang hindi
    nagbabara ang main loop.

  Paglalarawan:
    Maraming embedded system ang nangangailangan ng iba't ibang gawain
    na may sariling schedule: pagprint ng logs, pagtsek ng sensors,
    pag-update ng state machines, at iba pa. Sa halimbawang ito ay
    gagamit tayo ng tatlong timer na may kani-kaniyang interval:

      • Task A – bawat  500 ms  → "Fast task"
      • Task B – bawat 1000 ms  → "Heartbeat task"
      • Task C – bawat 2500 ms  → "Slow task"

    Lahat ng ito ay gagamit ng iisang `takna_monotonic_ms()`, kaya ang
    code ay deterministiko, magaan, at madaling sundan.

  Kailan Ito Kapaki-pakinabang:
    — Kapag gumagawa ng scheduler
    — Kapag may ilang sensors na may iba't ibang read intervals
    — Kapag kailangan ng heartbeat logs o periodic status reporting
    — Kapag gumagawa ng state machines

  Board Compatibility:
    Compatible sa lahat ng Arduino-style boards (Nano ESP32, ESP32 series,
    AVR, at iba pa).

*/

#include <Arduino.h>
#include <Takna.h>

// Tatlong independent timers
uint64_t last_fast      = 0;   // 500 ms
uint64_t last_heartbeat = 0;   // 1000 ms
uint64_t last_slow      = 0;   // 2500 ms

void setup() {
  Serial.begin(115200);

  takna_init();
}

void loop() {
  uint64_t now = takna_monotonic_ms();

  // === Task A: Fast Task (bawat 500ms) ===
  if (now - last_fast >= 500) {
    last_fast = now;
    Serial.println("[FAST] 500ms gampanin isinagawa.");
  }

  // === Task B: Heartbeat Task (bawat 1000ms) ===
  if (now - last_heartbeat >= 1000) {
    last_heartbeat = now;
    Serial.println("[HTBT] 1-segundong tibok.");
  }

  // === Task C: Slow Task (bawat 2500ms) ===
  if (now - last_slow >= 2500) {
    last_slow = now;
    Serial.println("[SLOW] 2.5-segundong gampanin isinagawa.");
    Serial.println("-------------------------------");
  }

  // Dito maaaring magdagdag pa ng iba pang non-blocking tasks
}
