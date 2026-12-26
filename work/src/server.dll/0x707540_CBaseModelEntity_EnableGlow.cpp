// src: schema CGlowProperty (work/schemas/server.dll.json: sizeof 0x48, m_iGlowType +0x30)
//      schema CBaseModelEntity::m_Glow (+0x550); RTTI CBaseModelEntity (server_entities.h)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics-
// The frozen shared header stores CBaseModelEntity::m_Glow as raw bytes; to express the typed
// glow member the shipped code folds ([rcx+0x580]), a local schema-exact view is declared below
// (fields copied from server_entities.h CBaseModelEntity; per COMMON.md when a frozen header type
// does not give matching bytes, declare your own in the source and say so). The polymorphic
// CGlowPropertyNet name follows the CSkyboxFogParams_t precedent in sky_camera_g13.h.
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/server_entities.h"
#include "../../include/source2/server_fog.h"

// ---- CGlowPropertyNet: polymorphic view of schema CGlowProperty (slot 1 NetworkStateChanged) ----
class CGlowPropertyNet {
public:
    virtual void Unk_0(); // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1 (+0x08)

    float m_fGlowColor[3];        // +0x08
    int32_t m_iGlowTeam[7];       // +0x14
    int32_t m_iGlowType;          // +0x30
    int32_t m_nGlowRange;         // +0x34
    int32_t m_nGlowRangeMin;      // +0x38
    uint32_t m_glowColorOverride; // +0x3c
    bool m_bFlashing;             // +0x40
    bool m_bGlowing;              // +0x41
};
static_assert(offsetof(CGlowPropertyNet, m_iGlowType) == 0x30, "CGlowPropertyNet::m_iGlowType");

// ---- CBaseModelEntityTypedGlow: CBaseModelEntity with typed m_Glow (schema +0x550) ----
class CBaseModelEntityTypedGlow : public CBaseEntity {
public:
    uint64_t m_CRenderComponent; // +0x440
    int8_t m_nRenderMode;        // +0x448
    int8_t m_nRenderFX;          // +0x449
    bool m_bAllowFadeInView;     // +0x44a
    uint8_t m_clrRender[5];      // +0x44b
    uint8_t m_RenderAttributeIDs[16]; // +0x450
    uint8_t m_RenderAttributeValues[64]; // +0x460
    uint32_t m_LightGroup;       // +0x4a0
    uint32_t m_bRenderToCubemaps; // +0x4a4
    CCollisionProperty m_Collision; // +0x4a8
    CGlowPropertyNet m_Glow;     // +0x550
};
static_assert(offsetof(CBaseModelEntityTypedGlow, m_Collision) == 0x4a8, "m_Collision");
static_assert(offsetof(CBaseModelEntityTypedGlow, m_Glow) == 0x550, "m_Glow");

// server.dll:0x707540 (57 B)
void CBaseModelEntity_EnableGlow(CBaseModelEntityTypedGlow* pMdl) {
    if (pMdl->m_Glow.m_iGlowType != 3) {
        pMdl->m_Glow.NetworkStateChanged(offsetof(CGlowPropertyNet, m_iGlowType), -1, ChangeAccessorFieldPathIndex_t());
        pMdl->m_Glow.m_iGlowType = 3;
    }
}
