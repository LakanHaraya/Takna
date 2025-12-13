#include "takna.h"

static TaknaTime _current = {
    .epoch_ms   = 0,
    .age_ms     = 0,
    .source     = TAKNA_SRC_NONE,
    .quality    = 0,
    .valid      = false,
    .fresh      = false
};

static bool _initialized = false;
static uint64_t _monotonic_start_ms = 0;
static uint64_t _last_update_mono_ms = 0;
static TaknaSource _active_source = TAKNA_SRC_NONE;

#define TAKNA_FRESH_THRESHOLD_MS    5000

static uint8_t takna_source_rank(TaknaSource s) {
    switch (s) {
        case TAKNA_SRC_GNSS:    return 4;
        case TAKNA_SRC_NTP:     return 3;
        case TAKNA_SRC_RTC:     return 2;
        case TAKNA_SRC_INT:     return 1;
        default:                return 0;
    }
}

bool takna_init() {
    _current = {
        .epoch_ms   = 0,
        .age_ms     = 0,
        .source     = TAKNA_SRC_NONE,
        .quality    = 0,
        .valid      = false,
        .fresh      = false
    };

    _active_source = TAKNA_SRC_NONE;
    _last_update_mono_ms = 0;

    _monotonic_start_ms = millis();
    _initialized = true;

    return true;
}

bool takna_update_from(TaknaSource src, uint64_t epoch_ms, uint8_t quality) {
    if (!_initialized)
        takna_init();
    
    uint8_t new_rank = takna_source_rank(src);
    uint8_t cur_rank = takna_source_rank(_active_source);

    if (!_current.valid || new_rank > cur_rank || (new_rank == cur_rank && quality >= _current.quality)) {

        _current.epoch_ms   = epoch_ms;
        _current.source     = src;
        _current.quality    = (quality > 3) ? 3 : quality;
        _current.valid      = true;

        _last_update_mono_ms = millis();
        _active_source = src;
    }

    return true;
}

TaknaTime takna_now() {
    if (!_initialized)
        takna_init();
    
    if (_current.valid) {
        _current.age_ms = (uint32_t)(millis() - _last_update_mono_ms);
        _current.fresh = (_current.age_ms <= TAKNA_FRESH_THRESHOLD_MS);
    }

    return _current;
}

uint64_t takna_now_ms() {
    if (!_initialized)
        takna_init();

    if (!_current.valid)
        return 0;
    
    return _current.epoch_ms;
}

bool takna_is_valid() {
    if (!_initialized)
        takna_init();
    
    return _current.valid;
}

uint8_t takna_quality() {
    if (!_initialized)
        takna_init();
    
    return _current.quality;
}

uint64_t takna_monotonic_ms() {
    if (!_initialized)
        takna_init();
    
    return (uint64_t)(millis() - _monotonic_start_ms);
}

String takna_to_iso8601(const TaknaTime& t) {
    if (!t.valid) 
        return String(F("di-balido"));

    uint64_t ms = t.epoch_ms % 1000;
    time_t s = (time_t)(t.epoch_ms / 1000ULL);

    struct tm tmv;
    gmtime_r(&s, &tmv);

    char buf[32];
    snprintf(
        buf,
        sizeof(buf),
        "%04d-%02d-%02dT%02d:%02d:%02d.%03lluZ",
        tmv.tm_year + 1900,
        tmv.tm_mon + 1,
        tmv.tm_mday,
        tmv.tm_hour,
        tmv.tm_min,
        tmv.tm_sec,
        (unsigned long long)ms
    );

    return String(buf);
}

uint32_t takna_age_ms() {
    return takna_now().age_ms;
}

bool takna_is_fresh() {
    return takna_now().fresh;
}

TaknaSource takna_source() {
    return takna_now().source;
}

uint32_t takna_elapsed_ms(uint32_t since) {
    return (uint32_t)(takna_monotonic_ms() - since);
}

bool takna_interval_passed(uint32_t* last, uint32_t interval_ms) {
    uint32_t now = (uint32_t)takna_monotonic_ms();
    if ((now - *last) >= interval_ms) {
        *last = now;
        return true;
    }
    return false;
}

bool takna_timer_elapsed(TaknaTimer* t, uint32_t interval_ms) {
    return takna_interval_passed(&t->last_ms, interval_ms);
}

bool takna_pack(TaknaPacketTime* out) {
    if (!out) return false;
    TaknaTime t = takna_now();

    out->epoch_ms = t.epoch_ms;
    out->source   = (uint8_t)t.source;
    out->quality  = t.quality;
    out->flags    = (t.valid ? 0x01 : 0x00) | (t.fresh ? 0x02 : 0x00);

    return true;
}

bool takna_unpack(const TaknaPacketTime* in) {
    if (!in) return false;
    return takna_update_from(
        (TaknaSource)in->source,
        in->epoch_ms,
        in->quality
    );
}