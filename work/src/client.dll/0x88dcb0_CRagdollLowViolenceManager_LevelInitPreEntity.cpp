// src: RTTI .?AVCRagdollLowViolenceManager@@ (vtable client.dll:0xe99380, slot 18); str "violence_hblood", "ep1_citadel_02",
//      "d3_breen_01"; public Source SDK game/shared/ragdoll_shared.cpp CRagdollLowViolenceManager::SetLowViolence and
//      util_shared.cpp UTIL_IsLowViolence.
#include "../../include/source2/entity_common.h"
#include "../../include/source2/interfaces/ivengineclient2.h"
#include "../../include/source2/tier1/convar.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

extern ConVar hl2_episodic;       // src: client.dll:0x114d730
extern ConVarRef violence_hblood; // src: client.dll:0x11634c8
extern ConVarRef violence_hgibs;  // src: client.dll:0x11634d8
extern ConVarRef violence_ablood; // src: client.dll:0x11634e8
extern ConVarRef violence_agibs;  // src: client.dll:0x11634f8

static inline bool UTIL_IsLowViolence()
{
    // These convars are no longer necessary -- the engine is the final arbiter of
    // violence settings -- but they're here for legacy support and for testing low
    // violence when the engine is in normal violence mode.
    if (!violence_hblood.GetBool() || !violence_ablood.GetBool() || !violence_hgibs.GetBool() || !violence_agibs.GetBool())
        return true;

    return g_pEngineClient->IsLowViolence();
}

struct EventLevelInit_t { // guess: name; the argument of game system slot 18
    uint64_t m_nUnknown00;  // +0x00
    CUtlString m_MapName;   // +0x08
};

class CRagdollLowViolenceManager : public CAutoGameSystem {
public:
    // Slot 18; the shared game system header declares the numbered slots without their arguments. guess: name
    void LevelInitPreEntity(const EventLevelInit_t& msg);

    bool m_bUnknown10;   // +0x10
    bool m_bLowViolence; // +0x11
};

// client.dll:0x88dcb0 (263 B). The public SetLowViolence body stands in the slot itself: the map name is read after the test.
void CRagdollLowViolenceManager::LevelInitPreEntity(const EventLevelInit_t& msg)
{
    // set the value using the engine's low violence settings
    m_bLowViolence = UTIL_IsLowViolence();

    const char* pMapName = msg.m_MapName.Get();

    // Turn the low violence ragdoll stuff off if we're in the HL2 Citadel maps because
    // the player has the super gravity gun and fading ragdolls will break things.
    if (hl2_episodic.GetBool()) {
        if (V_stricmp_fast(pMapName, "ep1_citadel_02") == 0 || V_stricmp_fast(pMapName, "ep1_citadel_02b") == 0
            || V_stricmp_fast(pMapName, "ep1_citadel_03") == 0) {
            m_bLowViolence = false;
        }
    } else {
        if (V_stricmp_fast(pMapName, "d3_citadel_03") == 0 || V_stricmp_fast(pMapName, "d3_citadel_04") == 0
            || V_stricmp_fast(pMapName, "d3_citadel_05") == 0 || V_stricmp_fast(pMapName, "d3_breen_01") == 0) {
            m_bLowViolence = false;
        }
    }
}
