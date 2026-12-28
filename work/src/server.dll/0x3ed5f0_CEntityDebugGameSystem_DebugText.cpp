// src: RTTI (.?AVCEntityDebugGameSystem@@; server.dll:0x3ed5f0, 0x3ed880; str "[%s]" @ server.dll:0xe2edc8).
// Link-time (/GL) group work/src/tus/server_entity_debug_text.group.json links PruneExpiredDebugText (0x3ed5f0)
// and DrawEntityDebugText (0x3ed880) together so LTCG preserves the homed dead float argument in DrawEntityDebugText.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/debug_overlay_game_system.h"
#include "source2/entity_debug_game_system.h"
#include "source2/server_entity_iteration.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

// server.dll:0x3ed5f0 (643 B, 5 chunks)
void CEntityDebugGameSystem::PruneExpiredDebugText(float flFrameTime, float flCurTime) {
    (void)flFrameTime;
    for (uint16_t i = 0; i < m_EntityDebugText.MaxElement(); ++i) {
        if (!m_EntityDebugText.IsValidIndex(i)) {
            continue;
        }
        CUtlVector<EntityDebugTextEntry_t>* pVec = m_EntityDebugText[i];
        for (int j = pVec->Count(); j-- != 0;) {
            const EntityDebugTextEntry_t& entry = (*pVec)[j];
            if (entry.m_flDuration != -9999.0f && entry.m_flStartTime + entry.m_flDuration <= flCurTime) {
                pVec->Remove(j);
            }
        }
    }
    for (uint16_t i = 0; i < m_EntityDebugText.MaxElement(); ++i) {
        if (!m_EntityDebugText.IsValidIndex(i)) {
            continue;
        }
        CUtlVector<EntityDebugTextEntry_t>* pVec = m_EntityDebugText[i];
        if (pVec->Count() == 0) {
            delete pVec;
            m_EntityDebugText.RemoveAt(i);
        }
    }
}

// server.dll:0x3ed880 (845 B, 3 chunks)
void CEntityDebugGameSystem::DrawEntityDebugText(float flFrameTime, float flCurTime) {
    PruneExpiredDebugText(flFrameTime, flCurTime);
    for (uint16_t i = 0; i < m_EntityDebugText.MaxElement(); ++i) {
        if (!m_EntityDebugText.IsValidIndex(i)) {
            continue;
        }
        CEntityIdentity* pIdent = IdentityFromHandle(m_EntityDebugText.Key(i));
        CBaseEntity* pEnt = pIdent ? pIdent->m_pInstance : nullptr;
        if (!pEnt) {
            continue;
        }
        char szTitle[512];
        V_snprintf(szTitle, sizeof(szTitle), "[%s]", EntityIdentityGetDebugName(pEnt->m_pEntity));
        DebugOverlay_EntityText(g_pCurrentDebugOverlay, pEnt, 0, szTitle, 0.0, 255, 255, 255, 255);
        CUtlVector<EntityDebugTextEntry_t>* pVec = m_EntityDebugText[i];
        int nLine = 1;
        for (int j = 0; j < pVec->Count(); ++j) {
            const EntityDebugTextEntry_t& entry = (*pVec)[j];
            int nAlpha = 255 - static_cast<int>(((flCurTime - entry.m_flStartTime) / entry.m_flDuration) * 255.0f);
            if (nAlpha <= 0) {
                return;
            }
            ColorRGBA_t clr = entry.m_Color;
            clr.a = static_cast<uint8_t>(nAlpha);
            if (nAlpha <= 205) {
                clr.r = static_cast<uint8_t>(clr.r * 0.725);
                clr.g = static_cast<uint8_t>(clr.g * 0.707);
                clr.b = static_cast<uint8_t>(clr.b * 0.707);
            }
            DebugOverlay_EntityText(g_pCurrentDebugOverlay, pEnt, nLine, entry.m_sText.Get(), 0.0,
                                    clr.r, clr.g, clr.b, clr.a);
            ++nLine;
        }
    }
}
