// src: RTTI (??_7CGameEntitySystem@@6B@, ??_7CEntitySystem@@6B@);
//      str `"kv 0x%p Release refcount == %d\n"`
// Reconstructed Source 2 Translation Unit: game/shared/gameentitysystem.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero `/d2`).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gameentitysystem.h"

// ---- CEntitySystem ----

void CEntitySystem::ReleaseKeyValues(CEntityKeyValues* pKV) { // src: RTTI CEntitySystem (server.dll:0xb2c840, client.dll:0xa5a680, 122B)
    pKV->Release();
}

// ---- CGameEntitySystem ----

CGameEntitySystem::~CGameEntitySystem() {} // src: RTTI CGameEntitySystem vslot 0 (server.dll:0x741220, client.dll:0x7003f0, 204B)

void CGameEntitySystem::VFunc4(void* a, void* b, void* c, void* d, void* e, void* f) { // src: RTTI CGameEntitySystem vslot 4 (server.dll:0x741440, client.dll:0x700610, 70B)
    bool bOld = m_bAllowPrecache;
    m_bAllowPrecache = true;
    CEntitySystem::VFunc4(a, b, c, d, e, f);
    m_bAllowPrecache = bOld;
}

void CGameEntitySystem::VFunc20(int a, void* b, bool bFlag) { // src: RTTI CGameEntitySystem vslot 20 (server.dll:0x747120, client.dll:0x705f40, 100B, LTCG /GL)
    if (bFlag) {
        NotifyV20Helper(a, b, bFlag);
    }
    CEntitySystem::VFunc20(a, b, bFlag);
    if (!bFlag) {
        NotifyV20Helper(a, b, bFlag);
    }
}

void CGameEntitySystem::OnEntityParentChanged(CEntityInstance* pEntity, CEntityInstance* pNewParent) { // src: RTTI CGameEntitySystem (server.dll:0x745df0, client.dll:0x704dc0, 98B)
    for (int i = m_Listeners.Count() - 1; i >= 0; --i) {
        m_Listeners[i]->OnEntityParentChanged(pEntity, pNewParent);
    }
}
