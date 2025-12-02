#include "takna.h"

static TaknaTime _current = {
    .epoch_ms   = 0,
    .valid      = false,
    .quality    = 0
};

static bool _initialized = false;
static uint64_t _monotonic_start_ms = 0;

bool takna_init() {
    // Reset state
    _current.epoch_ms   = 0;
    _current.valid      = false;
    _current.quality    = 0;

    // Capture monotonic baseline
    _monotonic_start_ms = millis();
    _initialized = true;

    return true;
}

bool takna_update(uint64_t epoch_ms, uint8_t quality) {
    if (!_initialized)
        takna_init();
    
    _current.epoch_ms   = epoch_ms;
    _current.valid      = true;

    // Clamp the quality to 0-3
    _current.quality    = (quality > 3) ? 3 : quality;

    return true;
}

TaknaTime takna_now() {
    if (!_initialized)
        takna_init();
    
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