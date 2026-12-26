// src: RTTI .?AVCParticleSystemQuery@@ (client.dll vtable 0xe92620, slot 45 at +0x168);
//      reuses work/include/source2/client_particlequery.h and work/include/source2/resource_strong_handle.h read-only.
// Reconstructed Source 2 client CParticleSystemQuery::GetSceneObjectMaterial (client.dll:0x86ef20, 226 B).
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the g_pResourceHandleUtils load ahead of storing *pMaterialOut (client.dll:0x86ef9b..0x86efa2),
// while the read-only slot entry preserves the method's address-taken virtual ABI (client.dll:0xe92620+0x168).
#include "source2/client_particlequery.h"
#include "source2/resource_strong_handle.h"

typedef CStrongHandle<InfoForResourceTypeIMaterial2> PsqMaterialHandle_t;

// src: guess - GetSceneObjectMaterial queries the scene system for a scene object's material handle and returns it to the caller.
// client.dll:0x86ef20 (226 B, vtable 0xe92620 slot 45)
bool CParticleSystemQuery::GetSceneObjectMaterial(const PsqSceneObjectHandle_t& hObject, ResourceHandle_t* pMaterialOut) {
    if (!g_pPsqSceneSystem) {
        return false;
    }
    int32_t nFlags = 0;
    void* pFirst = nullptr;
    void* pSecond = nullptr;
    PsqMaterialHandle_t hMaterial = {nullptr};
    PsqSceneObjectHandle_t hQuery = hObject;
    g_pPsqSceneSystem->QuerySceneObjectMaterial(&hQuery, &hMaterial.m_pBinding, &nFlags, &pFirst, &pSecond);
    if (!hMaterial.m_pBinding) {
        return false;
    }
    *pMaterialOut = hMaterial.m_pBinding;
    return true;
}

// Read-only table entry mirroring CParticleSystemQuery vtable slot 45 (client.dll:0xe92620+0x168).
typedef bool (CParticleSystemQuery::*PsqGetSceneObjectMaterialFn_t)(const PsqSceneObjectHandle_t&, ResourceHandle_t*);
extern const PsqGetSceneObjectMaterialFn_t g_pfnPsqGetSceneObjectMaterialSlot = &CParticleSystemQuery::GetSceneObjectMaterial;
