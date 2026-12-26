// src: RTTI CTriggerProximity; FUN_980940 (base setup, default radius, then the second base step)
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/w142_trigger_proximity.h"

// server.dll:0x980940
void CTriggerProximity::FUN_980940(void* pArg) {
    FUN_96f220(this, pArg);
    if (m_fRadius == 0.0f)
        m_fRadius = 32.0f;
    FUN_96f7c0(this, pArg);
}
