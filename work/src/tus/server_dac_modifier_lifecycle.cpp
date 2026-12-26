// src: RTTI of the modifier classes; vtable slots 59 (IsAuraActive), 67 (OnIntervalThink), 68 (OnCreated), 69 (OnRefresh) and
//      71 (OnDestroy) of server.dll; the strings in each function.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/dac_modifier_handles.h"
#include "source2/server_dac_modifier_lifecycle.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_dac_particlemgr.h"

// src: guess - prioritized modifier query, the same declaration as in server_dac_ability_wild_axes.h; server.dll:0x2b1cd0.
bool FUN_2b1cd0(CDAC_NPC* pUnit);

// server.dll:0x107010 (131 B)
void CDAC_Modifier_Juggernaut_BladeFury::OnDestroy()
{
    g_pDACGameRules->EmitSoundOnUnit(GetParentUnit(this), true, "Hero_Juggernaut.BladeFuryStop", nullptr, false);
}

// server.dll:0x118540 (131 B)
void CDAC_Modifier_Tusk_WalrusPunch_AirTime::OnDestroy()
{
    g_pDACGameRules->EmitSoundOnUnit(GetParentUnit(this), true, "Hero_Tusk.WalrusPunch.Damage", nullptr, false);
}

// server.dll:0x1253c0 (131 B)
void CDAC_Modifier_Disruptor_StaticStormThinker::OnDestroy()
{
    g_pDACGameRules->EmitSoundOnUnit(GetParentUnit(this), true, "Hero_Disruptor.StaticStorm.End", nullptr, false);
}

// server.dll:0x23f760 (130 B)
int CDAC_Modifier_RadianceOld::IsAuraActive()
{
    return !FUN_2b1cd0(GetParentUnit(this));
}

// server.dll:0x15a5c0 (86 B)
void CDAC_Modifier_Bristleback_QuillSpray::OnRefresh(KeyValues* pKV)
{
    float flSize = GetStackCount() * 0.2f;
    g_pDACParticleManager->SetParticleControl(m_nParticle, 3, Vector(flSize, flSize, flSize));
}

// server.dll:0x30bca0 (149 B)
void CDAC_Modifier_Spectre_SpectralDagger_Buff::OnIntervalThink()
{
    m_bChasingTarget = false;
    if (!m_pTarget)
        return;
    if (GetParentUnit(this)->CanAttackTarget(m_pTarget, 4))
        m_bChasingTarget = true;
}

// server.dll:0x391770 (149 B)
void CDAC_Modifier_Hobgen_HotRod::OnCreated(KeyValues* pKV)
{
    CDAC_NPC* pParent = GetParentUnit(this);
    m_nSpeed = pKV->GetInt("speed_per_level", 0) * pParent->m_nRank;
}
