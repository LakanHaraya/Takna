#pragma once

#include <Arduino.h>

enum TaknaSource {
    TAKNA_SRC_NONE = 0,
    TAKNA_SRC_GNSS,
    TAKNA_SRC_NTP,
    TAKNA_SRC_RTC,
    TAKNA_SRC_INT
};

struct TaknaTime {
    uint64_t    epoch_ms;   // UTC epoch time in milliseconds
    uint32_t    age_ms;     // Age of this time sample in milliseconds
    TaknaSource source;     // Pinagmulan ng oras
    uint8_t     quality;    // Antas ng kalidad ng oras (0-3)
    bool        valid;      // Kung may wasto o alam na oras
    bool        fresh;      // nasa freshness window
};

struct TaknaTimer {
    uint32_t    last_ms;    // Huling timestamp sa milliseconds
};

struct TaknaPacketTime {
    uint64_t    epoch_ms;   // UTC epoch time in milliseconds
    uint8_t     source;     // Pinagmulan ng oras
    uint8_t     quality;    // Antas ng kalidad ng oras (0-3)
    uint8_t     flags;      // bit0=valid, bit1=fresh
};

bool        takna_init();
bool        takna_update_from(TaknaSource src, uint64_t epoch_ms, uint8_t quality);
TaknaTime   takna_now();
uint64_t    takna_now_ms();
bool        takna_is_valid();
uint8_t     takna_quality();
uint64_t    takna_monotonic_ms();
String      takna_to_iso8601(const TaknaTime& t);

uint32_t    takna_age_ms();
bool        takna_is_fresh();
TaknaSource takna_source();
uint32_t    takna_elapsed_ms(uint32_t since);
bool        takna_interval_passed(uint32_t* last, uint32_t interval_ms);
bool        takna_timer_elapsed(TaknaTimer* t, uint32_t interval_ms);
bool        takna_pack(TaknaPacketTime* out);
bool        takna_unpack(const TaknaPacketTime* in);