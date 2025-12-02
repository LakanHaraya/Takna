/*
  Takna Halimbawa 06 – Sabayang WiFi SNTP (WiFi SNTP Sync)
  (ESP32 / Nano ESP32)

  Layunin:
    Ipakita kung paano makakuha ng tumpak na oras mula sa SNTP gamit
    ang WiFi ng ESP32 o Arduino Nano ESP32, at pagkatapos ay i-update
    ang Takna time system nang non-blocking.

  Paglalarawan:
    Ang SNTP ay nagbibigay ng UTC time matapos kumonekta sa WiFi.
    Ang halimbawang ito ay:

      • Kumokonekta sa WiFi (non-blocking check style)
      • Naghihintay hanggang magbigay ng tamang oras ang SNTP
      • Ipiprint ang ISO8601 time mula sa Takna
      • Magre-refresh ng oras tuwing 1 minuto (non-blocking)

    Kapag ang SNTP ay nagbigay ng bagong oras, ginagamit natin ang:
      `takna_update(epoch_ms, quality)`;

    Ang "quality" ay maaari mong itakda sa:
      3 = highest (good SNTP)
      2 = medium (RTC)
      1 = degraded
      0 = unknown/no time

  Kailan Ito Kapaki-pakinabang:
    — IoT devices na nangangailangan ng accurate timestamp
    — Logging systems
    — Schedulers na kailangang nakabase sa real-world UTC time
    — LNDH devices na may WiFi-based clocks

  Board Compatibility:
    Compatible lamang sa ESP32 family boards.

  Paalala:
    — Kailangan ng valid WiFi credentials.
    — Ang oras ay naka-UTC; i-adjust para sa lokal na timezone kung kinakailangan.

*/

#include <Arduino.h>
#include <Takna.h>
#include <WiFi.h>
#include <esp_sntp.h>

// === Mga Kredensiyal ng WiFi ===
// Ilagay ang iyong WiFi SSID at Password dito
const char* WIFI_SSID = "IYONG_WIFI_SSID";
const char* WIFI_PASS = "IYONG_WIFI_PASSWORD";

// === Pagtitiyempo ===
uint64_t last_sync_check = 0;
uint64_t last_periodic_sync = 0;

// === Mga Funsiyon ===
uint64_t get_utc_ms() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return 0;

  time_t now_sec = mktime(&timeinfo);
  uint64_t ms = (uint64_t)now_sec * 1000ULL;
  return ms;
}

void setup() {
  Serial.begin(115200);

  takna_init();

  Serial.print("Kumokonekta sa WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASS);

  // SNTP inisyalisasyon
  configTime(0, 0, "ntp.pagasa.dost.gov.ph", "time.upd.edu.ph", "0.ph.pool.ntp.org");

}

void loop() {
  uint64_t now = takna_monotonic_ms();

  // --- Hakbang 1: Koneksiyon sa WiFi (non-blocking) ---
  if (WiFi.status() != WL_CONNECTED) {
    if (now - last_sync_check >= 500) {
      last_sync_check = now;
      Serial.println("[WiFi] Kumokonekta...");
    }
    return; // Huwag tumuloy sa lohika ng SNTP hangga't walang WiFi
  }

  // --- Hakbang 2: Inisyal na pagkuha ng SNTP Oras ---
  if (!takna_is_valid()) {
    if (now - last_sync_check >= 1000) {
      last_sync_check = now;

      uint64_t utc_ms = get_utc_ms();
      if (utc_ms > 0) {
        takna_update(utc_ms, 3);
        Serial.print("[SNTP] Oras nakuha: ");
        Serial.println(takna_to_iso8601(takna_now()));
      } else {
        Serial.println("[SNTP] Wala pang oras. Naghihintay...");
      }
    }
    return; // Hintayin muna magkaroon ng balidong oras
  }

  // --- Hakbang 3: Umuulit na Represko (bawat 1 minuto) ---
  if (now - last_periodic_sync >= 60000) {  // 60,000 ms = 1 minuto
    last_periodic_sync = now;

    uint64_t utc_ms = get_utc_ms();
    if (utc_ms > 0) {
      takna_update(utc_ms, 3);
      Serial.print("[SNTP] Pagsasapanahon: ");
      Serial.println(takna_to_iso8601(takna_now()));
    } else {
      Serial.println("[SNTP] Pagsasapanahon ay nabigo, walang oras.");
    }
  }

  // --- Hakbang 4: Normal na Operasyon ---
  // Dito ilalagay ang iba pang non-blocking tasks
}
