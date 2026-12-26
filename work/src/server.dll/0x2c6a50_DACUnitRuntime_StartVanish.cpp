// The state of a unit when it starts to vanish from the board.
// src: str "duration", "modifier_generic_invisibility" (server.dll:0x2c6a50); schema CountdownTimer; caller 0x2c3170 (state change)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/dac_unit_runtime.h"
#include "source2/dac_pathfinder.h"
#include "source2/dac_npc_modifiers.h"

constexpr float k_flVanishDuration = 0.25f;

static inline void StartTimer(CountdownTimer& timer, float flDuration) // src: public Source SDK 2013 util_shared.h CountdownTimer::Start
{
    const CGlobalVarsBase* pGlobals = gpGlobals;
    timer.m_timestamp = (pGlobals ? pGlobals->GetCurTime() : 0.0f) + flDuration;
    timer.m_duration = flDuration;
}

// server.dll:0x2c6a50 (465 B)
void DACUnitRuntime::StartVanish()
{
    m_eActivity = k_EDACUnitActivity_Vanish;
    m_nValue68 = 0;
    m_Path.Clear();
    g_DACPathfinder.ReleaseUnitCells(m_pUnit);

    KeyValues kv("");
    kv.SetFloat("duration", k_flVanishDuration);
    m_pUnit->AddNewModifier(m_pUnit, nullptr, "modifier_generic_invisibility", &kv, false);
    StartTimer(m_ActivityTimer, k_flVanishDuration);
}
