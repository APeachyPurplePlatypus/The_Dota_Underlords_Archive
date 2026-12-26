// src: RTTI CDAC_NPC_AssassinBase (vtable slot 224); schema m_NextLeapTimer (+0x8a0, CountdownTimer)
// Virtual whose real name is unknown: invalidates the next-leap timer.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w164_countdown_timer.h"

// src: schema CDAC_NPC_AssassinBase 0x8b0 [1 field], base CDAC_NPC 0x8a0 (server_entities.h)
class CDAC_NPC_AssassinBase : public CDAC_NPC {
public:
    CountdownTimer m_NextLeapTimer; // +0x8a0

    void FUN_002c8370(); // vtable slot 224 (+0x700)
};
static_assert(offsetof(CDAC_NPC_AssassinBase, m_NextLeapTimer) == 0x8a0, "m_NextLeapTimer");
static_assert(sizeof(CDAC_NPC_AssassinBase) == 0x8b0, "CDAC_NPC_AssassinBase size");

// server.dll:0x2c8370 (70 B)
void CDAC_NPC_AssassinBase::FUN_002c8370() {
    m_NextLeapTimer.Invalidate();
}
