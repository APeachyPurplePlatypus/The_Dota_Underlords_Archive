// src: RTTI (.?AVCBasePlayer@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_entities.h:
//              CBasePlayer::m_TonemapControllers +0xca8, m_hTonemapController +0xe5c,
//              UpdateTonemapController slot 552 +0x1140);
//      xrefs (CTonemapTrigger at server.dll:0x3c034e, 0x3c03e0, 0x3c08a2, 0x3c08ac);
//      guess - CBasePlayer::RemoveTonemapController (not declared in frozen server_entities.h).
// Reconstructed Source 2 server CBasePlayer::RemoveTonemapController (server.dll:0x8e7340, 301 B).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"

class CTonemapController2 : public CBaseEntity {};

namespace {
inline int Tonemap_EntryIndex(const CBaseHandle& h) {
    if (!h.IsValid()) {
        return CBaseHandle::ENT_ENTRY_MASK;
    }
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// forceinline: CBaseEntityList::LookupEntityIdentity expanded at the call site (server.dll:0x8e7406)
__forceinline CEntityIdentity* Tonemap_LookupIdentity(const CBaseHandle& hEnt) {
    uint32_t nHandle = hEnt.m_Index;
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    int i = Tonemap_EntryIndex(hEnt);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[i / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != nHandle) {
        return nullptr;
    }
    return pIdentity;
}
} // namespace

class CBasePlayerTonemapOps : public CBasePlayer {
public:
    void RemoveTonemapController(CTonemapController2* pController); // src: guess - server.dll:0x8e7340 (301 B)
};

void CBasePlayerTonemapOps::RemoveTonemapController(CTonemapController2* pController) {
    for (int i = 0; i < m_TonemapControllers.Count(); ++i) {
        if (m_TonemapControllers[i].m_pController == pController) {
            --m_TonemapControllers[i].m_nCount;
            if (m_TonemapControllers[i].m_nCount == 0) {
                m_TonemapControllers.Remove(i);
                CEntityIdentity* pId = Tonemap_LookupIdentity(m_hTonemapController);
                CBaseEntity* pActive = pId ? pId->m_pInstance : nullptr;
                if (pActive == pController) {
                    UpdateTonemapController();
                }
            }
            return;
        }
    }
}
