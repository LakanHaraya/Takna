#pragma once

#include <Arduino.h>

/**
 * @struct TaknaTime
 * @brief Snapshot ng kasalukuyang estado ng oras sa Takna.
 */
struct TaknaTime {
    uint64_t    epoch_ms;   // UTC epokang oras sa milisegundo
    bool        valid;      // Kung may wasto o alam na oras
    uint8_t     quality;    // Antas ng kalidad ng oras (0-3)
};

/**
 * @brief Iininyalisahin ang sistema ng oras ng Takna.
 * Irereset ang internal na estado at ihahanda ang monotonikong batayan.
 * @return `true` kung matagumpay.
 */
bool        takna_init();

/**
 * @brief Isapanahon ang kasalukuyang epokang oras at kalidad.
 * Awtomatikong ikaklamp ang kalidad sa saklaw na 0-3.
 * @param epoch_ms UTC epokang oras sa milisegundo.
 * @param quality Antas ng kalidad ng oras (0-3).
 * @return `true` kung matagumpay.
 */
bool        takna_update(uint64_t epoch_ms, uint8_t quality);

/**
 * @brief Kunin ang buong `TaknaTime` snapshot.
 * @return Kopya ng kasalukuyang estado ng oras.
 */
TaknaTime   takna_now();

/**
 * @brief Kunin ang kasalukuyang epokang oras sa milisegundo.
 * @return Epokang oras o 0 kung hindi wasto ang oras.
 */
uint64_t    takna_now_ms();

/**
 * @brief Tingnan kung may balido o kilalang oras.
 * @return `true` kung balido ang oras.
 */
bool        takna_is_valid();

/**
 * @brief Kunin ang kasalukuyang antas ng kalidad (0-3).
 * @return Antas ng kalidad.
 */
uint8_t     takna_quality();

/**
 * @brief Kunin ang monotonikong milisegundo mula nang mag-inisyalisa.
 * Batay ito sa Arduino `millis()`.
 * @return Monotonikong milisegundo. 
 */
uint64_t    takna_monotonic_ms();

/**
 * @brief Ilipat ang `TaknaTime` bilang ISO-8601 na string (UTC).
 * @param t Snapshot ng oras.
 * @return Format na ISO-8601 o `"di-balido"` kung hindi wasto.
 */
String      takna_to_iso8601(const TaknaTime& t);

