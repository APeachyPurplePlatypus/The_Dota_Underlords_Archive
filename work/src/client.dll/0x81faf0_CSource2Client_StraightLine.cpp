// src: RTTI (.?AVCSource2Client@@ in client.dll, vtable 0xe82b28)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 CSource2Client straight-line virtual method (1 RVA):
//   CreateOrUpdateSceneObject (0x81faf0, 140 B, slot 97).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/scene_object.h"

struct CSceneObjectBoundsBlock {
    uint8_t m_OpaqueBoundsData[0xe8]; // RULE-EXCEPTION: filler-member, opaque non-schema engine scene-object bounds block (no schema entry in client.dll.json)
};
static_assert(sizeof(CSceneObjectBoundsBlock) == 0xe8, "CSceneObjectBoundsBlock size");

class CSceneLightObject : public CSceneObject { // src: str "CSceneLightObject" (scenesystem module)
public:
    CSceneObjectBoundsBlock m_BoundsState; // +0x0b0..+0x198
    uint32_t m_nBoundsFlags;               // +0x198
    Vector m_vecBoundsMin;                 // +0x19c
    Vector m_vecBoundsMax;                 // +0x1a8
    Vector m_vecBoundsCenter;              // +0x1b4..+0x1c0
    bool m_bUpdatingBounds;                // +0x1c0
};
static_assert(offsetof(CSceneLightObject, m_BoundsState) == 0xb0, "CSceneLightObject::m_BoundsState offset");
static_assert(offsetof(CSceneLightObject, m_vecBoundsMin) == 0x19c, "CSceneLightObject::m_vecBoundsMin offset");
static_assert(offsetof(CSceneLightObject, m_vecBoundsMax) == 0x1a8, "CSceneLightObject::m_vecBoundsMax offset");
static_assert(offsetof(CSceneLightObject, m_bUpdatingBounds) == 0x1c0, "CSceneLightObject::m_bUpdatingBounds offset");

struct CSource2ClientHelpers {
    static void UpdateObjectBoundsData(void* pBoundsState, void* pDesc); // src: client.dll:0x2593f0
};

// client.dll:0x81faf0 (140 B, slot 97)
CSceneLightObject* CSource2Client::CreateOrUpdateSceneObject(void* pOwner, void* pDesc, CSceneLightObject** ppObj) {
    CSceneLightObject* pObj = *ppObj;
    if (pObj) {
        pObj->m_bUpdatingBounds = true;
        CSource2ClientHelpers::UpdateObjectBoundsData(&pObj->m_BoundsState, pDesc);
        g_pSceneSystem->SetObjectBounds(pObj, pObj->m_vecBoundsMin, pObj->m_vecBoundsMax);
        pObj->m_bUpdatingBounds = false;
        return pObj;
    }
    CSceneLightObject* pNew = g_pSceneSystem->CreateLight(pDesc, static_cast<ISceneWorld*>(pOwner), 0);
    *ppObj = pNew;
    return pNew;
}
