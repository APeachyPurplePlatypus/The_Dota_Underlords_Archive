// src: RTTI (.?AVConVar_m_pitch@@ in client.dll:0x82e4e0)
// Reconstructed ConVar_m_pitch::GetFloat.

#include "../../include/source2/client_convar_m_pitch.h"

float ConVar_m_pitch::GetFloat() {
    CMpitchConVarRef* pCheats = g_pMpitchSvCheats;
    if (!pCheats) {
        pCheats = g_pMpitchCvarSystem->FindVar("sv_cheats");
        g_pMpitchSvCheats = pCheats;
    }
    float flVal = m_pParent->m_flValue;
    if (pCheats && pCheats->m_pParent->m_nValue == 0) {
        if (flVal > 0.0f) {
            return 0.022f;
        }
        return -0.022f;
    }
    return flVal;
}
