// src: schema (work/schemas/client.dll.json: CBaseProp, C_BreakableProp, C_DynamicProp, C_BasePropDoor);
//      RTTI (.?AVC_BasePropDoor@@ @ client.dll:0xe7a2a8, .?AVISceneObjectController@@, .?AVCGameEventListener@@)
// Reconstructed Source 2 C_BasePropDoor methods (5 RVAs in client.dll):
//   ~C_BasePropDoor (0x7ff350, 195 B), Spawn (0x7ff420, 68 B), UpdateOnRemove (0x7ff650, 61 B),
//   OnSceneObjectCreated (0x7ff690, 148 B), OnSceneObjectUpdated (0x7ff730, 118 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_props.h"

extern const Vector g_vecInvalidLightingOrigin; // src: client.dll:0x104a860 (FLT_MAX, FLT_MAX, FLT_MAX)

// client.dll:0x7ff350 (195 B)
C_BasePropDoor::~C_BasePropDoor() {}

// client.dll:0x7ff420 (68 B)
void C_BasePropDoor::Spawn() {
    C_DynamicProp::Spawn();
    m_vWhereToSetLightingOrigin.x = g_vecInvalidLightingOrigin.x;
    m_vWhereToSetLightingOrigin.y = g_vecInvalidLightingOrigin.y;
    m_vWhereToSetLightingOrigin.z = g_vecInvalidLightingOrigin.z;
}

// client.dll:0x7ff650 (61 B)
void C_BasePropDoor::UpdateOnRemove() {
    C_DynamicProp::UpdateOnRemove();
    StopListeningForAllEvents();
}

// client.dll:0x7ff690 (148 B)
int32_t C_BasePropDoor::OnSceneObjectCreated(CSceneObject* pSceneObj) {
    int32_t nRes = C_DynamicProp::OnSceneObjectCreated(pSceneObj);
    if (m_vWhereToSetLightingOrigin != g_vecInvalidLightingOrigin) {
        CSceneObjectExtraData_t* pLight = pSceneObj->m_pExtraData;
        if (!pLight) {
            g_pSceneSystem->AllocateExtraData(pSceneObj);
            pLight = pSceneObj->m_pExtraData;
        }
        pLight->SetLightingOrigin(m_vWhereToSetLightingOrigin);
        pSceneObj->m_pExtraData->m_bUseLightingOrigin = true;
    }
    return nRes;
}

// client.dll:0x7ff730 (118 B)
void* C_BasePropDoor::OnSceneObjectUpdated(void* pUnused, CSceneObject* pSceneObj) {
    (void)pUnused;
    const Vector& vecOrigin = m_vWhereToSetLightingOrigin;
    if (vecOrigin != g_vecInvalidLightingOrigin) {
        CSceneObjectExtraData_t* pLight = pSceneObj->m_pExtraData;
        if (!pLight) {
            g_pSceneSystem->AllocateExtraData(pSceneObj);
            pLight = pSceneObj->m_pExtraData;
        }
        pLight->SetLightingOrigin(vecOrigin);
        pSceneObj->m_pExtraData->m_bUseLightingOrigin = true;
    }
    return nullptr;
}
