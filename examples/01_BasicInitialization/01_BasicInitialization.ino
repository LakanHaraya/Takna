/*
  Takna Halimbawa 01: Batayang Inisyalisasyon (Basic Initialization)

  Layunin:
    Ipakita ang pinakapundamental na paggamit ng Takna:
    - Pag-inisyalisa ng internal na sistema ng oras
    - Pagpapasok ng unang epokang oras
    - Pagbasa ng kasalukuyang oras (epoka at ISO8601 format)
    - Di-bumabalakid na pagsasapanahon at pagprint sa Serial Monitor

  Paglalarawan: 
    Ang halimbawang ito ay magsisilbing "Kumusta, Mundo!" para sa Takna.
    Kapaki-pakinabang ito kung nais makita kung gumagana ang Takna
    sa inyong board, o kung kinakailangan ng pinakamadaling paraan
    upang maunawaan kung paano ireset, isapanahon, at basahin ang oras
    nang hindi gumagamit ng `delay()`.

    Pinapanatili nitong di-bumabalakid ang kodigo habang nagbibigay ng
    peryodiko (bawat 1 segundo) na output sa Serial Monitor para makita
    ang aktuwal na takbo ng panahon sa loob ng Takna.

  Board Compatibility:
    Sinusuportahan ang lahat ng Arduino-style boards kabilang ang
    Nano ESP32, ESP32 variants, at AVR-based boards.

  Tandaan:
    - Kung hindi makatiyak ang Serial output, tiyaking nakabukas ang Serial
      Monitor *bago* ireset ang board.
    - Ang oras dito ay isinasapanahon sa pamamagitan ng isang simulated update.
      Sa totoong aplikasyon, ang `takna_update()` ay karaniwang tinatawag
      mula sa isang tagapakinig ng pangyayari o callback na tumatanggap ng
      mga update mula sa isang mapagkakatiwalaang pinagmumulan ng oras
      (hal., NTP server, GNSS module, RTC module, atbp.).
*/

#include <Arduino.h>
#include <takna.h>

uint64_t last_print = 0;

void setup() {
    Serial.begin(115200);

    takna_init();

    if (!takna_is_valid()) {
        Serial.println("Wala pang balidong oras. Magpapasok ng simulated time...");
    }

    // Simulated time update
    takna_update(1735680000000ULL, 3); // Halimbawang epoka

    Serial.println("Inisyal na oras ay naitakda.");
    Serial.println();
}

void loop() {
    uint64_t now = takna_monotonic_ms();

    // Magprint bawat 1000ms (1 segundo)
    if (now - last_print >= 1000) {
        last_print = now;

        Serial.print("Epoka (ms): ");
        Serial.println(takna_now_ms());

        Serial.print("ISO8601   : ");
        Serial.println(takna_to_iso8601(takna_now()));

        Serial.println("------------------------------------");
    }
}
