// src: RTTI .?AVCRagdollLowViolenceManager@@ slot 18; str "ep1_citadel_02"; Source SDK game/shared/ragdoll_shared.cpp
//      CRagdollLowViolenceManager::SetLowViolence and util_shared.cpp UTIL_IsLowViolence.
// The object build differs by one instruction position (the store of m_bLowViolence and the load of g_pGameRules are swapped);
// the source is bound as a link-time group of one member (work/briefs/COMMON.md "Link-time (LTCG) groups").
#include "source2/server_entities.h"
#include "source2/server_ragdoll_low_violence.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/gamemovement.h" // ConVarRef

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*); // src: imp:tier0.dll!V_stricmp_fast

extern ConVarRef violence_hblood; // src: server.dll:0x127e1a8
extern ConVarRef violence_hgibs;  // src: server.dll:0x127e1b8
extern ConVarRef violence_ablood; // src: server.dll:0x127e1c8
extern ConVarRef violence_agibs;  // src: server.dll:0x127e1d8
extern ConVar g_hl2_episodic;     // src: server.dll:0x1276c40

inline bool GetBool(const ConVarRef& var) { return var.m_pConVarState->m_nValue != 0; }

// These convars are no longer necessary -- the engine is the final arbiter of violence settings -- but they're here
// for legacy support and for testing low violence when the engine is in normal violence mode.
inline bool UTIL_IsLowViolence() {
    if (!GetBool(violence_hblood) || !GetBool(violence_ablood) || !GetBool(violence_hgibs) || !GetBool(violence_agibs))
        return true;
    return engine->IsLowViolence();
}

// server.dll:0x92de60 (292 B)
void CRagdollLowViolenceManager::SetLowViolence(const EventLevelInit_t* pMessage) {
    m_bLowViolence = UTIL_IsLowViolence();
    if (g_pGameRules && g_pGameRules->IsMultiplayer())
        m_bLowViolence = false;

    const char* pszMapName = pMessage->m_pszMapName ? pMessage->m_pszMapName : "";
    // Turn the low violence ragdoll stuff off if we're in the HL2 Citadel maps because the player has the super gravity
    // gun and fading ragdolls will break things.
    if (g_hl2_episodic.GetInt()) {
        if (V_stricmp_fast(pszMapName, "ep1_citadel_02") == 0 || V_stricmp_fast(pszMapName, "ep1_citadel_02b") == 0 ||
            V_stricmp_fast(pszMapName, "ep1_citadel_03") == 0)
            m_bLowViolence = false;
    } else {
        if (V_stricmp_fast(pszMapName, "d3_citadel_03") == 0 || V_stricmp_fast(pszMapName, "d3_citadel_04") == 0 ||
            V_stricmp_fast(pszMapName, "d3_citadel_05") == 0 || V_stricmp_fast(pszMapName, "d3_breen_01") == 0)
            m_bLowViolence = false;
    }
}
