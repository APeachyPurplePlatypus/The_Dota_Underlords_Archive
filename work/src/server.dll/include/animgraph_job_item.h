#pragma once
// One item of the parallel job that brings the animation graphs up to date (server.dll:0x7e3950, 0x7e3c80, 0x7e4080 call Process
// for each item). guess: names
#include <stdint.h>

class CBaseAnimating;

struct AnimGraphJobItem_t {
    CBaseAnimating* m_pEntity; // +0x00
    uint64_t m_nRest[2];       // +0x08

    void Process(); // server.dll:0x7b5ee0
};
static_assert(sizeof(AnimGraphJobItem_t) == 24, "AnimGraphJobItem_t size");
