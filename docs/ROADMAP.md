# TAKNA — Development Roadmap 

## YUGTO 0 — Pundasyong Arkitektura (Disenyo Muna)

Layunin: Wala pang code, pero wala nang kalabuan

**Deliverables**
- Isapinal:
    - Time Source Interface
    - Authority model
    - State machine
    - Scoring & ranking rules
- Folder structure:
``` txt
takna/
    takna_core.h/.cpp
    takna_source.h
    takna_time.h
    takna_status.h
```
- Sumulat:
    - 1 o 2 pahina ng espesipikasyon ng arkitektura

---

## YUGTO 1 — Batayang Balangkas (Nagliligpit, Nagkukunwari)

Layunin: May Takna core, kahit dummy ang sources.

**Ipatupad**
- `TaknaTime` struct
- `TaknaStatus`
- `TaknaTimeSource` interface
- `TaknaCore` class
- Balangkas ng state machine

**Idagdag**
- Dummy sources:
    - `FakeGNSS`
    - `FakeRTC`
    - `FakeMCU`

**Dapat magawa natin ang**
``` cpp
Takna.begin();
Takna.now();
Takna.status();
```
> Kahit mali ang oras — basta stable at explainable

---

## YUGTO 2 — Lohika ng Awtoridad (Nag-iisip)

Layunin: Marunong nang pumili ng tamang source.

**Ipatupad**
- Scoring system
- Ranking & priority
- Tie-breaking
- Anti-flapping
- State transitions:
    - `NO_TIME`
    - `SYNCHRONIZED`
    - `HOLDOVER`
    - `DEGRADED`

**Senaryong pansubok**
- Lilitaw ang GNSS
- Lalaho ang GNSS
- RTC lang
- Pagbalik sa MCU
- Dalawang source na naglalaban

> Sa puntong ito: may utak na ang Takna.

---

## YUGTO 3 — Pagwawasto at Katuluyan ng Oras

Layunin: Hindi tumatalon ang oras.

**Ipatupad**
- Monotonic time base
- Wall time vs mono time
- Slewing mechanism
- Step correction (binabantayan)
- Holdover extrapolation

**Tuntunin**
- Control loops → monotonic
- Logs/telemetry → wall time

---

## YUGTO 4 — Makina ng Disiplina

Layunin: Nag-aalaga na siya ng ibang orasan.

**Ipatupad**
- `canDiscipline()`
- `discipline(reference)`
- Tuntunin:
    - mas mataas na ranggo lang ang makapagdidisiplina sa mas mababa
- Periodic maintenance tick

**Subukin**
- GNSS ang magwawasto sa RTC
- RTC ang magwawasto sa MCU
- NTP ang magwawasto sa RTC
- Mawawala ang GNSS → RTC nandito pa din

> Sa puntong ito: malinis na ang ekosistema ng oras.

---

## YUGTO 5 — Integrasyon ng mga Tunay na Mulaan

Layunin: Hindi na peke ang kausap natin.

**Pag-isahin**
- Tunay na GNSS library
- Tunay na RTC chip
- NTP client
- MCU clock

Ang bawat isa ay nakabalot bilang:
``` cpp
class TaknaSourceXXX : public TaknaTimeSource
```

> Mahalagang tuntunin:  
> Walang aplication code ang makikipag-usap sa mga ito nang direkta. Ang Takna lang.

---

## YUGTO 6 — Latag ng Pagdispley at Pagformat

Layunin: Maganda na ang itsura ng oras.

**Ipatupad**
- ISO8601
- RFC3339
- Log format
- Compact format
- Timezone handling (kahit laging UTC sa loob)
``` cpp
Takna.formatISO8601();
Takna.formatLog();
```

> Sa puntong ito: Ang logs ay hindi nakakahiya.

---

## YUGTO 7 — Lambat ng Pagsubok at Simulasyon ng Oras

Layunin: Kayang sirain sa lab, hindi sa ere.

**Bumuo**
- Pekeng sources na may:
    - Drift
    - Jumps
    - Dropouts
- Scenario runner:
    - "GNSS mawawala nang 10 minuto"
    - "RTC tumalon ng 5 segundo"
    - "NTP bumalik nang may maling oras"

**Beripikahin**
- Walang time jumps
- State transition correct
- Status reports correct

---

## YUGTO 8 — Napagmamasdan at Naililista

Layunin: Nakikita ang kaluluwa ng oras.

**Idagdag**
- Logs ng pagbabago ng authority
- Logs ng state transition
- Ulat ng kalusugan
- Hudyat ng kumpiyansa
``` cpp
Takna.status();
Takna.dumpDebug();
```

---

## YUGTO 9 — Matikas sa Paglipad

Layunin: Boring na ito. Sa gayon ay mahusay.

**Gawin**
- Stress tests
- Long-run tests
- Power loss tests
- Reset tests
- Memory & CPU profiling

**Huwag baguhin ang API**
- Walang bumabasag na pagbabago
- Bug fixes lang

---

## YUGTO 10 — Kompletong Impraestruktura

Layunin: Hindi na natin iniisip araw-araw.

- Ang Takna ay:
    - Mapagkakatiwalaan
    - Hindi nakikita
    - Nakakabagot
    - Maaasahan
> Ito ang pinakamataas na dangal para sa impraestruktura

---

## Biswal na Buod
``` txt
    Disenyo 
    Balangkas
    Utak
    Katuluyan
    Disiplina
    Tunay na Mulaan
    Pagformat
    Pagsubok
    Napagmamasdan
    Pagpapatikas
    Tapos
```

