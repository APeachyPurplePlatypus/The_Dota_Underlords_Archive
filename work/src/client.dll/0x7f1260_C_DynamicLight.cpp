// src: RTTI (.?AVC_DynamicLight@@ in client.dll, vtable slots 10 & 86);
//      public Source SDK 2013 game/client/c_dynamiclight.cpp (C_DynamicLight::OnDataChanged, Release/UpdateOnRemove);
//      schema C_DynamicLight (0x710), C_BaseModelEntity (0x6e8).
// Reconstructed C_DynamicLight methods (2 RVAs / 635 B):
//   OnDataChanged  (client.dll:0x7f1260, 324 B, 5 chunks)
//   UpdateOnRemove (client.dll:0x7f13b0, 311 B, 3 chunks)

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_dynamic_light.h"
#include "source2/client_entity_think.h"
#include "source2/client_glow_object_manager.h"

struct dlight_t {
    int m_nKey;          // +0x00
    Vector origin;       // +0x04
    float flColorScale;  // +0x10
    uint8_t r, g, b;     // +0x14
    uint8_t m_nFlags;    // +0x17
    float flDieTime;     // +0x18
    float flRadius;      // +0x1c
};
static_assert(offsetof(dlight_t, flDieTime) == 0x18, "dlight_t::flDieTime");

// client.dll:0x7f1260 (324 B, 5 chunks: 0x7f1260, 0x7f1266, 0x7f1288, 0x7f12f1, 0x7f138b)
void C_DynamicLight::OnDataChanged(int32_t nUpdateType) {
    if (nUpdateType == 0) {
        SetNextClientThink(this, ReadClientCurTime() + 0.05f);
    }

    DynamicLight_BaseEntityOnDataChanged(this, nUpdateType);

    m_pClientAlphaProperty->SetRenderFX(
        static_cast<uint8_t>(m_nRenderFX),
        static_cast<uint8_t>(m_nRenderMode),
        FLT_MAX,
        0.0f);

    {
        IClientAlphaProperty* pAlpha = m_pClientAlphaProperty;
        EntIndex_t nIdx = GetEntityIndex();
        pAlpha->SetEntityIndex(static_cast<uint32_t>(nIdx.m_nValue));
    }

    m_pClientAlphaProperty->SetDistanceFade(m_flFadeScale, m_fadeMinDist, m_fadeMaxDist);

    if (!(m_flShadowStrength <= -1.0f)) {
        if ((static_cast<uint8_t>(m_nSceneObjectOverrideFlags) & 1u) == 0) {
            m_nSceneObjectOverrideFlags = static_cast<int8_t>(static_cast<uint8_t>(m_nSceneObjectOverrideFlags) | 1u);
        }
    }
}

// client.dll:0x7f13b0 (311 B, 3 chunks: 0x7f13b0, 0x7f13c0, 0x7f148b)
void C_DynamicLight::UpdateOnRemove() {
    if (m_pDynamicLight) {
        m_pDynamicLight->flDieTime = ReadClientCurTime();
        m_pDynamicLight = nullptr;
    }
    if (m_pSpotlightEnd) {
        m_pSpotlightEnd->flDieTime = ReadClientCurTime();
        m_pSpotlightEnd = nullptr;
    }

    if (m_bGlowRegistered) {
        uint32_t hEnt = GetEntityRefEHandle(this).m_Index;
        IGlowObjectManager* pGlowMgr = g_pGlowObjectManager;
        if (pGlowMgr) {
            pGlowMgr->UnregisterGlowObject(hEnt);
        }
    }

    C_BaseEntity::UpdateOnRemove();
}
