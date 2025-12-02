# 📖 `Takna/`

[![Release](https://img.shields.io/github/v/release/LakanHaraya/Takna?include_prereleases)](https://github.com/LakanHaraya/Takna/tags)
![Last Commit](https://img.shields.io/github/last-commit/LakanHaraya/Takna?label=last%20commit&style=flat-square)
![First Commit](https://img.shields.io/badge/first%20commit-2025--12--02-FCD116)
![Language](https://img.shields.io/badge/language-Filipino-0038A8)
[![Mga Pagkilala](https://img.shields.io/badge/%F0%9F%93%9D-ATTRIBUTIONS-blue)](docs/ATTRIBUTIONS.md)

# *Taknang[*](https://diksiyonaryo.ph/search/takna) Abstraksiyon at Kontrol para sa Nagkakasabay na Aplikasyon.*

<div align="center">

  <img src="https://upload.wikimedia.org/wikipedia/commons/8/87/Arduino_Logo.svg" alt="Arduino Logo" title="Arduino" width="90" style="vertical-align:middle;" loading="lazy"/>
  <img src="https://upload.wikimedia.org/wikipedia/commons/c/cd/PlatformIO_logo.svg" alt="PlatformIO Logo" title="PlatformIO" width="90" style="vertical-align:middle;" loading="lazy"/>
  <img src="https://upload.wikimedia.org/wikipedia/commons/e/e3/ISO_Logo_%28Red_square%29.svg" alt="ISO Logo" title="ISO" width="90" style="vertical-align:middle;" loading="lazy"/>
  <img src="https://upload.wikimedia.org/wikipedia/commons/0/0c/MIT_logo.svg" alt="MIT Logo" title="MIT License" width="90" style="vertical-align:middle;" loading="lazy"/>

  <p><em>Ginagamit sa proyektong ito ang mga sumusunod na teknolohiya at pamantayan.<br>Walang ipinahihiwatig na ugnayan o pag-eendorso</em></p>

</div>

Ang **Takna**[*](https://diksiyonaryo.ph/search/takna) ay isang magaan at deterministikong sistema ng UTC oras para sa mga nakaembed na aparato.  
Gumagamit ito ng monotonikong orasan at eksternal na pagsasapanahon ng oras (SNTP, RTC, GNSS, atbp.) upang magbigay ng maaasahang batis ng oras para sa non-blocking firmware.  
Unang dinisenyo sa ilalim ng pilosopiya ng LNDH-PMMS: *Pinakamunting Mabisang Sistema*

## [✨](docs/API_REFERENCE.md) Tampok
- Monotonic timing (`takna_monotonic_ms()`)
- External UTC updates (`takna_update()`)
- [ISO8601](https://www.iso.org/iso-8601-date-and-time-format.html) formatting
- Time validity at quality tracking
- Non-blocking at predictable behavior
- Compatible sa lahat ng Arduino/PlatformIO boards (ESP32, AVR, RP2040, atbp.)

## [📘](examples/) Mga Halimbawa
 - [*01 Basic Initialization*](examples/01_BasicInitialization/01_BasicInitialization.ino)
 - [*02 Non-Blocking Uptime*](examples/02_NonBlockingUptime/02_NonBlockingUptime.ino)
 - [*03 Time Sync (Simulated)*](examples/03_NonBlockingTimeSync/03_NonBlockingTimeSync.ino)  
 - [*04 Multi-Timer Tasks*](examples/04_MultiTimerNonBlockingTasks/04_MultiTimerNonBlockingTasks.ino)  
 - [*05 Finite State Machine*](examples/05_NonBlockingFiniteStateMachine/05_NonBlockingFiniteStateMachine.ino)  
 - [*06 WiFi SNTP Sync (ESP32)*](examples/06_WifiSNTPSync(ESP32)/06_WifiSNTPSync(ESP32).ino) 
 - [*07 Simple Task Scheduler*](examples/07_SimpleTaskScheduler/07_SimpleTaskScheduler.ino)

## 🗃️ Dokumentasyon
- [CHANGELOG.md](CHANGELOG.md) – Ano ang Bago?
- [INSTALLATION.md](docs/INSTALLATION.md) – Paano Mag-instal?
- [API_REFERENCE.md](docs/API_REFERENCE.md) – Paano Gamitin?
- [ATTRIBUTIONS.md](docs/ATTRIBUTIONS.md) – Mga Pagkilala.

## Lisensiya <img src="https://upload.wikimedia.org/wikipedia/commons/0/0c/MIT_logo.svg" alt="Massachusetts Institute of Technology (MIT) Logo" width="40" style="vertical-align:middle;"/>
Ang **Takna** ay inilabas sa ilalim ng [MIT License](LICENSE)

## Mga Pagkilala
Ang proyektong ito ay gumagamit ng ilang opisyal na logo at larawan
para sa pang-impormasyon at pang-edukasyon na layunin. Para sa
detalyadong tala ng mga pinagmulan at lisensiya ng mga ito,
mangyaring basahin ang [docs/ATTRIBUTIONS.md](docs/ATTRIBUTIONS.md).