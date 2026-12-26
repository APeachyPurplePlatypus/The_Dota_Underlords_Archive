// src: RTTI (.?AVC_EntityDissolve@@ in client.dll:0x7f1d90, 0x7f1e20)
// Reconstructed C_EntityDissolve methods: GetRenderBounds, OnDataChanged.

#include "../../include/source2/client_entity_dissolve.h"

#include <float.h>

void C_EntityDissolve::GetRenderBounds(Vector& theMins, Vector& theMaxs) {
    CGameSceneNode* pNode = m_pGameSceneNode;
    CGameSceneNode* pParent = pNode->m_pParent;
    if (pParent && pParent->m_pOwner) {
        IDissolveParentEntity* pParentEnt = static_cast<IDissolveParentEntity*>(pParent->m_pOwner);
        pParentEnt->GetRenderBounds(theMins, theMaxs);
        return;
    }

    pNode->UpdateWorldSpace();
    theMins.x = pNode->m_vecAbsOrigin.x;
    theMins.y = pNode->m_vecAbsOrigin.y;
    theMins.z = pNode->m_vecAbsOrigin.z;
    theMaxs.x = theMins.x;
    theMaxs.y = theMins.y;
    theMaxs.z = theMins.z;
}

static inline uint32_t QueryDissolveEntityIndex(C_EntityDissolve* pEnt) {
    int32_t nEntIdx;
    pEnt->QueryEntityIndex(&nEntIdx);
    return static_cast<uint32_t>(nEntIdx);
}

void C_EntityDissolve::OnDataChanged(int32_t nUpdateType) {
    Dissolve_BaseModelOnDataChanged(this, nUpdateType);

    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX),
        static_cast<uint8_t>(m_nRenderMode),
        FLT_MAX,
        0.0f);

    IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
    pAlpha->SetEntityIndex(QueryDissolveEntityIndex(this));

    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);

    if (!(m_flShadowStrength <= -1.0f)) {
        if ((m_nSceneObjectOverrideFlags & 1) == 0) {
            m_nSceneObjectOverrideFlags |= 1;
        }
    }

    if (nUpdateType == 0) {
        m_flNextSparkTime = m_flStartTime;
        g_DissolveThinkList.SetNextClientThink(GetEntityHandle(), 0, &Dissolve_ClientThinkThunk, -1293.0f);
    }
}
