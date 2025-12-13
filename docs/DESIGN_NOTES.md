# DESIGN NOTES

v0.1.0		Modelo ng isang opisyal na orasan  
[v0.2.0](#takna-v020--isang-aktibong-orasan-maraming-posibleng-pagmumulan)		Isang aktibong orasan, maraming posibleng pagmumulan

---------------

## Takna v0.2.0 – *Isang Aktibong Orasan, Maraming Posibleng Pagmumulan*

**Tagline:** *Simpleng oras, maraming pagmumulan, isang katotohanan*

1. **Layunin**  
	Palawakin ang PMMS ng Takna upang:
	* tumanggap ng maramihang pinagmumulan ng oras,
	* magbigay ng freshness at validity context, 
	* maghandog ng basic time utilities para sa LNDH,
	habang nanantiling magaan, deterministic, at embedded-friendly.

2. **Saklaw**
	* Multi-source time updates na may simpleng ranking
	* Time validity at freshness tracking
	* Monotonic-based delta at interval helpers
	* Lightweight event-time helpers
	* Basic time packet encode/decode

3. **Hindi Saklaw**
	* Clock drift correction
	* Time smoothing / averaging
	* Dynamic confidence models
	* Full protocol framing (versioning, CRC, encryption)
	* Scheduler / state machine

4. **Core Model**  

    4.1 **Single Active Time**   
    * Isang authroritative time state lamang ang aktibo sa isang sandali.
    * Maraming source ang puwedeng mag-update, ngunit iisa ang nananalo. 

    4.2 **Source Ranking**
	```
    GNSS > NTP > RTC > INT
    ```
	* Mas mataas na source -> mas may awtoridad
	* Kapag pareho ang source, quality ang tie-breaker

5. **Data Structures (Conceptual)**

    5.1 **TaknaTime**  

    * `epoch_ms`	UTC epoch in milliseconds
	* `source`	pinanggagalingan ng oras
	* `quality`	0-3 (clamped)
	* `valid`		may kilalang oras
	* `age_ms`	edad ng oras (monotonic-based)
	* `fresh`		nasa loob ng freshness threshold
	
    5.2 **TaknaPacketTime**

	* `epoch_ms`
	* `source`
	* `quality`
	* `flags` (valid, fresh)

6. **Freshness Model**
	* Freshness ay batay sa monotonic elapsed time mula sa huling update.
	* Threshold ay compute-time constant
	* Walang adaptive logic

7. **Utilities** 
	* Elapsed-time computation
	* Interval-passed helpers
	* Token-based lightweight timers
	* Lahat ay non-blocking at stateless sa user side

8. **Breaking Changes (Minimal)**
	* `TaknaTime` struct ay pinalawak
	* `takna_update()` ay maaaring mapalitan ng source-aware variant
	* Walang pagbabago sa monotonic behavior

9. **Design Principles**
	* Simple over clever
	* Deterministic over adaptive
	* Embedded-first, LNDH-ready
	* Walang heap, walang magic

10. **Target Use**
	* LNDH subsystem timing
	* Telemetry at packet timestamping
	* Event pacing at watchdog logic
	* Pre-Full Takna development layer

*End of Design Note - Takna v0.2.0*
______

