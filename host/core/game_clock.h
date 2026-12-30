#pragma once
#include <stddef.h>
#include <stdint.h>

namespace vp {

constexpr int32_t kElectFrames = 60;
constexpr int32_t kLostFrames = 90;
constexpr size_t kSeenCap = 32;
constexpr int kListenedNatives = 8;

struct ClockNatives {
    uint64_t frame_count;
    uint64_t system_time;
    uint64_t this_thread;
    uint64_t thread_active;
    uint64_t runner_table;
};
struct ClockStats { uint32_t turns, missed, stood; };

bool clock_install(const ClockNatives& n);

uint32_t clock_ms();
bool clock_gate();
bool clock_worth_waiting();
// The other natives of the game's scripts that are listened to. While its script keeps missing
// frames, any of them can give the mods their turn, if it is that script who calls.
void clock_heard(void* ctx);
bool clock_new_frame();
int32_t clock_thread();
bool clock_stands_in();
void clock_turn_over();
ClockStats clock_stats();

void clock_reset();

}
