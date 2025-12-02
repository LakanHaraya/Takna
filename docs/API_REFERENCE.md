# 📘 `Takna/` – *API Reference*

Ito ang detalyadong talaan ng mga magagamit na *API (Application Programming Interface)* ng aklatan ng **Takna**.

Ang **Takna** ay isang magaan at deterministikong latag ng abstraksiyon ng oras para sa mga nakaembed na sistema. Nagbibigay ito ng:

- *Monotonikong oras*
- *Pagbabakas ng epokang oras*
- *Estado ng antas ng kalidad*
- *Pagfoformat sa ISO-8601*

Ang lahat ng operasyon ay **di-bumabalakid at may-estado**.

---

## 📘 Talaan ng API

- [`struct TaknaTime`](#struct-taknatime)
- [`takna_init()`](#1-bool-takna_init)
- [`takna_update(...)`](#2-bool-takna_updateuint64_t-epoch_ms-uint8_t-quality)
- [`takna_now()`](#3-taknatime-takna_now)
- [`takna_now_ms()`](#4-uint64_t-takna_now_ms)
- [`takna_is_valid()`](#5-bool-takna_is_valid)
- [`takna_quality()`](#6-uint8_t-takna_quality)
- [`takna_monotonic_ms()`](#7-uint64_t-takna_monotonic_ms)
- [`takna_to_iso8601(...)`](#8-string-takna_to_iso8601const-taknatime-t)

---

## 📌 Estruktura ng Datos  
### `struct TaknaTime` 
``` cpp
struct TaknaTime {
    uint64_t epoch_ms;  
    bool     valid;      
    uint8_t  quality;    
};
```

**Paglalarawan:**  
Snapshot ng kasalukuyang estado ng oras sa Takna. 

**Mga Larang**  
| Larang | Uri | Paliwanag |
| --- | --- | --- |
| `epoch_ms` | `uint64_t` | UTC epokang oras (ms). `0` kapag di-balido. |
| `valid` | `bool` | Nagpapahiwatig kung kilala o naisapanahon ang oras. |
| `quality` | `uint8_t` | Antas ng katiyakan ng oras (0–3). |


## 📘 Pampublikong API

### 1. `bool takna_init()`  

**Paglalarawan:**  
Sisimulan ang sistema ng `Takna`. Irereset ang buong estado ng oras at
itatala ang monotonikong batayan mula sa `millis()`.

**Ibabalik:**  
`true` – matagumpay

---

### 2. `bool takna_update(uint64_t epoch_ms, uint8_t quality)`

**Paglalarawan:**  
Isinasapanahon ang kasalukuyang epokang oras at kalidad ng oras.
Awtomatikong ikinaklamp ang kalidad sa 0–3.

**Parametro:**  
| Parametro  | Uri | Deskripsiyon |
| --- | --- | --- |
| `epoch_ms` | `uint64_t` | UTC epokang oras (ms) |
| `quality`  | `uint8_t`  | 0–3 kalidad ng oras |

**Ibabalik:**  
`true` – matagumpay

---

### 3. `TaknaTime takna_now()`

**Paglalarawan:**  
Kumuha ng buong snapshot ng Takna time state.

**Ibabalik:**  
``TaknaTime`` struct (kopya).

---

### 4. `uint64_t takna_now_ms()`

**Paglalarawan:**  
Kunin ang kasalukuyang epokang oras (ms).

**Ibabalik:**  
* Epokang oras (ms)
* `0` kung di-balido ang oras

---

### 5. `bool takna_is_valid()`

**Paglalarawan:**  
Suriin kung ang estado ng oras ay may kilalang epoka.

**Ibabalik:**  
`true` – balido  
`false` – hindi pa naisapanahon

---

### 6. `uint8_t takna_quality()`

**Paglalarawan:**  
Kunin ang kasalukuyang antas ng kalidad (0–3).

**Ibabalik:**  
`uint8_t` – antas ng kalidad

---

### 7. `uint64_t takna_monotonic_ms()`

**Paglalarawan:**  
Monotonic timer mula nang tumawag ang `takna_init()`.
Gumagamit ng `millis()` kaya hindi naaapektuhan ng epokang oeas.

**Ibabalik:**  
Monotonikong milisegundo.

---

### 8. `String takna_to_iso8601(const TaknaTime& t)`

**Paglalarawan:**  
Iformat ang isang `TaknaTime` snapshot bilang **ISO-8601 UTC** string.

**Parametro:**  
| Parametro | Uri | Deskripsiyon |
| --- | --- | --- |
| `t` | `const TaknaTime&` | Snapshot ng oras na ifoformat |

**Ibabalik:**
* `"YYYY-MM-DDTHH:MM:SS.mmmZ"` – Balidong oras 
* `"di-balido"` – Di-balido

---