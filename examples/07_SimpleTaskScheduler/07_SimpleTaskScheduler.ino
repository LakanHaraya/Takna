/*
  Takna Halimbawa 07 – Simpleng Pang-iskedyul ng Gawain (Simple Task Scheduler)

  Layunin:
    Bumuo ng isang napakasimpleng task scheduler na non-blocking at
    gumagamit ng Takna monotonic time. Ang scheduler ay tumatakbo sa
    loob ng main loop, at bawat task ay may sariling interval,
    last-run time, at callback function.

  Paglalarawan:
    Sa halimbawang ito, magtatayo tayo ng maliit na "cooperative
    multitasking" system:

      • Maaaring magparehistro ng tasks gamit ang addTask()
      • Bawat task ay natatawag kapag lumampas ang interval
      • Walang `delay()`, at walang bumabalakid sa main loop
      • Deterministic ang behavior, naaayon sa PMMS ng Takna

    Ito ay pundasyon ng mas malaki pang LNDH systems tulad ng:
      — module managers
      — periodic sensor pollers
      — heartbeat/status subsystems
      — network check loops
      — state machine tickers

  Board Compatibility:
    Compatible sa lahat ng Arduino-style boards (Nano ESP32, ESP32 series,
    AVR, at iba pa).

*/

//  Scheduler Structs and Definitions

#include <Arduino.h>
#include <Takna.h>

struct Task {
  uint32_t interval_ms;          // Gaano kadalas tatawagin
  uint64_t last_run;             // Kailan huling natakbo
  void (*callback)();            // Function pointer sa task logic
};

const int MAX_TASKS = 10;
Task tasks[MAX_TASKS];
int task_count = 0;

// Magrehistro ng bagong task
bool addTask(uint32_t interval_ms, void (*callback)()) {
  if (task_count >= MAX_TASKS) return false;

  tasks[task_count].interval_ms = interval_ms;
  tasks[task_count].callback    = callback;
  tasks[task_count].last_run    = 0;

  task_count++;
  return true;
}

// Patakbuhin ang scheduler
void runScheduler() {
  uint64_t now = takna_monotonic_ms();

  for (int i = 0; i < task_count; i++) {
    if (now - tasks[i].last_run >= tasks[i].interval_ms) {
      tasks[i].last_run = now;
      tasks[i].callback();
    }
  }
}

//  Mga Halimbawang Task Functions

void taskFast() {
  Serial.println("[BILIS] Tumakbo ang taskFast (2000ms)");
}

void taskMedium() {
  Serial.println("[MEDYO] Tumakbo ang taskMedium (5000ms)");
}

void taskSlow() {
  Serial.println("[BAGAL] Tumakbo ang taskSlow (10000ms)");
  Serial.println("--------------------------------------");
}

//  Setup at Loop

void setup() {
  Serial.begin(115200);

  takna_init();

  // Magrehistro ng mga task
  addTask(2000,  taskFast);
  addTask(5000, taskMedium);
  addTask(10000, taskSlow);
}

void loop() {
  runScheduler();

  // Maaaring magdagdag nang iba pang non-blocking logic dito
}
