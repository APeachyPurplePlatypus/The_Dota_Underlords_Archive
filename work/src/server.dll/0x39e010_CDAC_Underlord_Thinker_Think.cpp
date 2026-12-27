// src: RTTI (.?AVCDAC_Underlord_Thinker@@ in server.dll);
//      reuses work/include/source2/server_dac_underlord_thinker.h read-only.
// Reconstructed Source 2 server CDAC_Underlord_Thinker::Think (server.dll:0x39e010, 110 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_underlord_thinker.h"

void DAC_ModifierManager_Update(CDAC_ModifierManager* pMgr); // src: server.dll:0x2a7590

static inline float GetServerCurTime() {
    if (!gpGlobals) {
        return 0.0f;
    }
    return gpGlobals->GetCurTime();
}

class CDAC_Underlord_ThinkerOps : public CDAC_Underlord_Thinker {
public:
    void Think() override; // server.dll:0x39e010 (invokes m_pfnThink, SetNextThink(curtime, nullptr), updates modifier manager)
};

// server.dll:0x39e010 (110 B)
void CDAC_Underlord_ThinkerOps::Think() {
    if (m_pfnThink)
        (this->*m_pfnThink)();
    SetNextThink(GetServerCurTime(), nullptr);
    DAC_ModifierManager_Update(m_pModifierManager);
}
