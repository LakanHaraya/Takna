/*
  Takna Halimbawa 03 – Sabayang Oras Di-Bumabalakid (Non-Blocking Time Sync)

  Layunin:
    Ipakita kung paano magsagawa ng periodic time synchronization sa
    non-blocking na paraan. Dito ay magsa-simulate tayo ng external time
    source (hal., RTC, NTP server, GNSS module) at mag-a-update ng oras
    bawat 10 segundo nang hindi gumagamit ng `delay()`.

  Paglalarawan:
    Marami sa mga tunay na sistema ay nangangailangan na ang oras ay
    ina-update kada ilang sandali upang mapanatiling wasto at tama ang takbo.
    Halimbawa: networked devices, logger systems, mga scheduler, o anumang
    prosesong umaasa sa global o external time.

    Sa halimbawang ito:
      — Gagamit tayo ng `takna_monotonic_ms()` para sukatin ang 10 segundo.
      — Hindi tayo gagamit ng `delay()`, kaya tuloy-tuloy ang loop.
      — Bawat 10 segundo, magpapakita tayo ng updated ISO8601 timestamp.
      — Gumagamit tayo ng simulated na epoch time para madaling sundan
        at subukan ang halimbawang ito nang walang external hardware.

  Kailan Ito Kapaki-pakinabang:
    — Kapag kumukuha ng oras mula sa RTC (hal. DS3231).
    — Kapag gumagamit ng SNTP (ESP32 WiFi time).
    — Kapag tumatanggap ng oras mula sa GNSS/GPS.
    — Kapag gumagawa ng task schedulers o event-based systems.

  Board Compatibility:
    Compatible sa lahat ng Arduino boards kabilang ang Nano ESP32,
    ESP32 variants, at AVR-based boards.

*/

#include <Arduino.h>
#include <takna.h>

uint64_t last_sync = 0;
uint64_t fake_epoch = 1735680000000ULL;  // Simulated starting time (2024-12-31 TZ)

void setup() {
  Serial.begin(115200);

  takna_init();

  // Inisyal na pagsabay ng oras
  takna_update(fake_epoch, 3);
  Serial.print("Inisyal na oras: ");
  Serial.println(takna_to_iso8601(takna_now()));
}

void loop() {
  uint64_t now = takna_monotonic_ms();

  // Magsabay bawat 10 segundo nang hindi gumagamit ng `delay()`
  if (now - last_sync >= 10000) {
    last_sync = now;

    // Simulate time advance by +10 seconds (10000 ms)
    fake_epoch += 10000ULL;

    // Update Takna
    takna_update(fake_epoch, 3);

    Serial.print("Nakasabay na oras: ");
    Serial.println(takna_to_iso8601(takna_now()));
    Serial.println("-------------------------------------------");
  }

  // Dito maaaring magdagdag ng iba pang non-blocking tasks
}
