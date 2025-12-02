# 📝 Changelog
Lahat ng mahahalagang pagbabago sa **Takna** ay idodokumento dito.

Ang format ng file na ito ay nakabatay sa:
- [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
- [Semantic Versioning](https://semver.org/spec/v2.0.0.html)

<!-- ## [Unreleased]
### Idaragdag
- Mga karagdagang halimbawa (e.g., RTC integration, advanced FSM, timezone handling for application guides)
- Mga extension utilities para sa Takna-based scheduling (opt-in modules) -->

---

## [0.1.0] – 2025-12-01
### Idinagdag
- **Unang bersiyon ng `Takna/` at ang mga pangunahing kakayahan:**
  - `takna_init()` – inisyalisasyon ng sistema ng oras.
  - `takna_update(...)` – pagsasapanahon ng epoka at kalidad. 
  - `takna_now()` – pagkuha ng buong snapshot.
  - `takna_now_ms()` – pagkuha ng epokang oras sa ms.
  - `takna_monotonic_ms()` – monotonikong orasan.
  - `takna_is_valid()` – pagtsek ng balidasyon.
  - `takna_quality()` – pantukoy sa kalidad.
  - `takna_to_iso8601()` – pangformat patungo sa IDO-8601.

- **`TaknaTime` struct**
  - Nagpapakita ng epokang oras, pagkabalido, at antas ng kalidad.

- **Pitong halimbawa (Halimbawa 01–07):**
  - *01 – Basic Initialization*
  - *02 – Non-Blocking Uptime*
  - *03 – Non-Blocking Time Sync (Simulated)*
  - *04 – Multi-Timer Non-Blocking Tasks*
  - *05 – Non-Blocking Finite State Machine*
  - *06 – WiFi SNTP Sync (ESP32/Nano ESP32)*
  - *07 – Simple Takna-Based Task Scheduler*

- **Batayang estruktura ng proyekto**
  - `src/takna.h`
  - `src/takna.cpp`
  - `examples/` directory
  - `docs/` directory

- **Supporting files**
  - `LICENSE`
  - `keywords.txt`
  - `library.properties`
  - `CHANGELOG.md`
  - `README.md`

---

### Talaan
- Ang `[Unreleased]` ay para sa mga pagbabago na idedeploy pa lamang.
- Ang bawat bersiyon ay dapat sundin ang Semantic Versioning: `MAJOR.MINOR.PATCH`

