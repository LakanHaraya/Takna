/*
  Takna Halimbawa 02 – Aktibong Oras Di-Bumabalakid (Non-Blocking Uptime)

  Layunin:
    Ipakita kung paano gamitin ang `takna_monotonic_ms()` upang magpatupad
    ng mga gawain nang hindi nakakasagabal sa pangunahing daloy ng program.
    Ginagawa nitong posible ang pagbuo ng gawaing inuulit na hindi gumagamit
    ng `delay()`, at kaya nitong patakbuhin ang maraming gawain nang
    sabay-sabay.

  Paglalarawan:
    Ang monotonic timer ng Takna ay nagsisimula sa zero sa tuwing tatawagin
    ang `takna_init()`.  Katulad ito ng Arduino `millis()`, ngunit nakapaloob
    sa sistema ng Takna upang manatiling konsistent at prediktable ang oras
    sa loob ng ekosistema ng LNDH.

    Sa halimbawang ito:
      — Ipiprint natin ang aktibong oras bawat 1 segundo.
      — Hindi gagamit ng `delay()`.
      — Maaaring dagdagan ang loop ng iba pang gawaing di-bumabalakid.

  Kailan Ito Kapaki-pakinabang:
    — Kapag nais gumawa ng periodic sensor reads.
    — Kapag nais magpatakbo ng maraming gawain na hindi gumagamit ng `delay()`.
    — Kapag gumagawa ng simpleng scheduler o state machine.

  Board Compatibility:
    Compatible sa lahat ng Arduino boards kabilang ang Nano ESP32,
    ESP32 variants, at AVR-based boards.
*/

#include <Arduino.h>
#include <Takna.h>

uint64_t last_print = 0;

void setup() {
  Serial.begin(115200);

  takna_init();  // Simulan ang monotonic timer
}

void loop() {
  uint64_t now = takna_monotonic_ms();

  // Iprint ang aktibong oras bawat 1 segundo (non-blocking)
  if (now - last_print >= 1000) {
    last_print = now;

    Serial.print("Aktibong Oras (ms): ");
    Serial.println(now);

    Serial.println("-------------------------");
  }

  // Maaari pang magdagdag ng ibang non-blocking tasks dito
}
