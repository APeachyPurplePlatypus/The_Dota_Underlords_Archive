// src: RTTI (.?AVCDAC_Modifier_OnFire@@ in server.dll, vtable slot 68);
//      str ("team" at server.dll:0xd29cc4, "health_pct" at server.dll:0xd2a2d8);
//      tier1/keyvalues.h (KeyValues::GetInt 0xbe0a50, KeyValues::GetFloat 0xbe0910).
// Reconstructed Source 2 server CDAC_Modifier_OnFire::OnCreated (server.dll:0x29cd50, 108 B).
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the gpGlobals load ahead of the m_flHealthPct store (server.dll:0x29cd8f..0x29cd9b).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/dac_modifier.h"
#include "source2/server_entities.h"
#include "source2/tier1/keyvalues.h"

class CDAC_Modifier_OnFire : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // slot 68, server.dll:0x29cd50

    float m_flHealthPct; // +0x840 (key "health_pct", default 2.5f)
    int32_t m_nTeam;     // +0x844 (key "team", default 0)
};
static_assert(offsetof(CDAC_Modifier_OnFire, m_flHealthPct) == 0x840, "CDAC_Modifier_OnFire::m_flHealthPct");
static_assert(offsetof(CDAC_Modifier_OnFire, m_nTeam) == 0x844, "CDAC_Modifier_OnFire::m_nTeam");

// server.dll:0x29cd50 (108 B)
void CDAC_Modifier_OnFire::OnCreated(KeyValues* pKV) {
    m_nTeam = pKV->GetInt("team", 0);
    m_flHealthPct = pKV->GetFloat("health_pct", 2.5f);
    m_flThinkInterval = gpGlobals->m_flTickInterval;
    m_flThinkTimeAccumulator = 0.0f;
}
