// src: RTTI (.?AVCMultiLightProxy@@); public Source SDK CBaseEntity::DrawDebugGeometryOverlays (slot 13);
//      schema (work/schemas/server.dll.json: CMultiLightProxy 0x480, base CLogicalEntity 0x440).
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define GAME_DLL
#include "source2/server_multi_light_proxy.h"
#include "source2/server_light_entity.h"
#include "source2/server_nav_colors.h"

// src: public Source 2 SDK CConcreteEntityList::LookupEntity / CEntityHandle::Get
static inline CEntityIdentity* LookupEntityIdentity(uint32_t nHandle) {
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    int nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
                     ? CBaseHandle::ENT_ENTRY_MASK
                     : static_cast<int>(nHandle & CBaseHandle::ENT_ENTRY_MASK);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
    CEntityIdentity* pIdentity = pChunk ? &pChunk[nEntry % 512] : nullptr;
    if (!pIdentity || pIdentity->m_EHandle != nHandle) {
        return nullptr;
    }
    return pIdentity;
}

static inline CLightEntity* LookupLightEntity(uint32_t nHandle) {
    CEntityIdentity* pIdentity = LookupEntityIdentity(nHandle);
    return pIdentity ? static_cast<CLightEntity*>(pIdentity->m_pInstance) : nullptr;
}

// server.dll:0x3d1070 (299 B, 3 chained .pdata chunks)
void CMultiLightProxy::DrawDebugGeometryOverlays(uint64_t nDebugBits) {
    CLogicalEntity::DrawDebugGeometryOverlays(nDebugBits);
    for (int i = 0; i < m_vecLights.Count(); ++i) {
        CLightEntity* pLight = LookupLightEntity(m_vecLights[i].m_Index);
        NDebugOverlay::Line(m_pGameSceneNode->GetAbsOrigin(), pLight->m_pGameSceneNode->GetAbsOrigin(), 0, 255, 0, false, 0.1f);
    }
}
