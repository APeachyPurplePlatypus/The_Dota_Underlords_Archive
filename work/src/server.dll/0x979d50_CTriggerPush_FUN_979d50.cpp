// src: RTTI CTriggerPush (vtable tag CScriptTriggerPush); str "sv_alternateticks"
// Push speed is the entity speed, scaled by the alternate-ticks fix when sv_alternateticks is on.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /d2OptimizeMagicStatics- /fp:fast.
#include "include/w142_trigger_push.h"

// server.dll:0x979d50
void CTriggerPush::FUN_979d50(int nArg) {
    ConVarRef sv_alternateticks("sv_alternateticks");
    if (m_flAlternateTicksFix != 0.0f && sv_alternateticks.GetBool())
        m_flPushSpeed = m_flAlternateTicksFix * m_flSpeed;
    else
        m_flPushSpeed = m_flSpeed;
    FUN_96f490(this, nArg);
}
