#pragma once
// Hits on the ground: the size of their dust and stones has a limit. SuperGTA makes the dust of a landing as
// big as the speed (10 times at 85 m/s, 26 at 220): it covers the whole screen and the console drops frames.
// A hard hit also puts four clouds in the same place: two of them are left out, so fewer layers are drawn.
#include <stdint.h>
#include <string.h>

namespace vp {
namespace pe {

constexpr uint64_t kGroundFxCall = 0xAEF262DAD70A4BA1ull;   // _TRIGGER_PARTICLE_FX_NON_LOOPED_AT_COORD: effect, place (2 cells), turn (2 cells), size...
constexpr uint32_t kGroundFxSize = 5, kGroundFxArgs = 11;

constexpr uint32_t ground_fx_hash(const char* s) {
    uint32_t h = 0;
    for (; *s; s++) h += static_cast<uint8_t>(*s), h += h << 10, h ^= h >> 6;
    h += h << 3, h ^= h >> 11;
    return h + (h << 15);
}
constexpr float kKeep = 1e9f;
struct GroundFx { uint32_t effect; float most, left_out_over; };
enum class Ground : uint8_t { Same, Smaller, LeftOut };
constexpr GroundFx kGroundFx[] = {
    {ground_fx_hash("debris_dust"), 2.5f, kKeep},
    {ground_fx_hash("sp_interaction_ground_dust_med"), 2.5f, 2.5f},
    {ground_fx_hash("mtl_exp_concrete"), 1.6f, kKeep},
    {ground_fx_hash("col_bang_stone_lrg"), 1.5f, kKeep},
    {ground_fx_hash("ent_brk_rock"), 1.2f, kKeep},
    {ground_fx_hash("mtl_exp_dirt"), 0.8f, 2.0f},
};
inline Ground ground_fx_limit(uint64_t id, uint64_t* args, uint32_t argc) {
    if (id != kGroundFxCall || argc != kGroundFxArgs) return Ground::Same;
    for (const GroundFx& fx : kGroundFx) {
        if (static_cast<uint32_t>(args[0]) != fx.effect) continue;
        float size;
        memcpy(&size, &args[kGroundFxSize], sizeof size);
        if (!(size > fx.most)) return Ground::Same;
        if (size > fx.left_out_over) return Ground::LeftOut;
        args[kGroundFxSize] = 0;
        memcpy(&args[kGroundFxSize], &fx.most, sizeof fx.most);
        return Ground::Smaller;
    }
    return Ground::Same;
}

}
}
