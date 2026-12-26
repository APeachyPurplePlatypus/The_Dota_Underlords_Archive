// src: string tokens "Crystal", "DotaCrystal", "ShadowsOnly", "bDotaWater", "NormalWaterLayer" (hash of the lower-case text);
//      material attributes read through IMaterial2 slots 6, 7 and 9. Callbacks for a scene object that two render initialisers
//      hand to the scene system (slot 108): client.dll:0x7446dc in 0x7443c0 (CRenderingPipelineDac) and 0x74db07 in 0x74d990
//      (CRenderingPipelineDota, str "RenderingPipelineDotaStartup"). Each has its own copy.
//   0x743cf0 (1743 B), 0x74d060 (1796 B). Built with /GL (one object, 14.29.30148).
#include "source2/tier1/utlstring.h"
#include "source2/interfaces/iscenesystem.h"
#include "source2/interfaces/irenderhardwareconfig.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/interfaces/imaterial2.h"
#include "source2/scene_object.h"

// The meshes of a scene object. guess: all names; layout as in work/nearmiss/client.dll/0x60a160_C_DAC_Banner_OnSceneObjectCreated.cpp
struct MaterialDrawDescriptor_t {
    uint8_t m_Opaque00[0xc8];                              // RULE-EXCEPTION: filler-member, opaque draw call fields before m_hMaterial (+0xc8)
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMaterial; // +0xc8

    const IMaterial2* GetMaterial() const { return m_hMaterial.m_pBinding ? static_cast<const IMaterial2*>(m_hMaterial.m_pBinding->m_pData) : nullptr; }
};
static_assert(sizeof(MaterialDrawDescriptor_t) == 0xd0, "MaterialDrawDescriptor_t size");

struct CPropMeshDesc {
    uint64_t m_nUnknown00[4];              // +0x00
    int32_t m_nDrawCalls;                  // +0x20
    MaterialDrawDescriptor_t* m_pDrawCalls; // +0x28
    uint64_t m_nUnknown30[6];              // +0x30
};
static_assert(sizeof(CPropMeshDesc) == 0x60, "CPropMeshDesc size");

struct CPropMeshGroup {
    uint64_t m_nUnknown00[3];  // +0x00
    CPropMeshDesc* m_pMeshes;  // +0x18
};

struct CPropMeshResource {
    bool IsLoaded(int nIndex) const;            // client.dll:0xaedfb0
    CPropMeshGroup* GetGroup(int nIndex) const; // client.dll:0xaed830
};

struct CPropMeshBinding {
    void* m_pVTable;                  // +0x00
    CPropMeshResource** m_ppResource; // +0x08
    int32_t m_nGroup;                 // +0x10
    CPropMeshDesc* m_pOverride;       // +0x18
    uint64_t m_nUnknown20[3];         // +0x20
    CPropMeshBinding* m_pNext;        // +0x38
    uint64_t m_nUnknown40;            // +0x40
    uint32_t m_nUnknown48;            // +0x48
    uint16_t m_nMesh;                 // +0x4c

    CPropMeshResource* GetResource() const { return m_ppResource ? *m_ppResource : nullptr; }

    CPropMeshDesc* GetMesh() const {
        if (GetResource() && GetResource()->IsLoaded(m_nGroup)) {
            CPropMeshGroup* pGroup = GetResource() ? GetResource()->GetGroup(m_nGroup) : nullptr;
            if (!pGroup) {
                return nullptr;
            }
            return m_pOverride ? m_pOverride : &pGroup->m_pMeshes[m_nMesh];
        }
        return m_pOverride;
    }
    MaterialDrawDescriptor_t* GetDrawCalls() const {
        CPropMeshDesc* pMesh = GetMesh();
        if (pMesh) {
            return pMesh->m_pDrawCalls;
        }
        return nullptr;
    }
};
static_assert(offsetof(CPropMeshBinding, m_nMesh) == 0x4c, "CPropMeshBinding::m_nMesh");

// The value of an attribute, or the default one without it. guess: names
static inline int GetMaterialInt(const IMaterial2* pMaterial, CUtlStringToken name, int nDefault) {
    int nValue;
    return pMaterial->GetIntAttribute(&nValue, name) ? nValue : nDefault;
}

static inline bool GetMaterialBool(const IMaterial2* pMaterial, CUtlStringToken name, bool bDefault) {
    bool bValue;
    return pMaterial->GetBoolAttribute(&bValue, name) ? bValue : bDefault;
}

// Bits of CSceneObject::m_nRenderFlags. guess: names
const uint64_t SCENEOBJECT_FLAG_CASTS_SHADOWS = 1ull << 0;
const uint64_t SCENEOBJECT_FLAG_LIGHT_GROUP = 1ull << 4;
const uint64_t SCENEOBJECT_FLAG_BIT15 = 1ull << 15;
const uint64_t SCENEOBJECT_FLAG_HAS_LAYER_TAG = 1ull << 32;
const uint64_t SCENEOBJECT_FLAG_BIT33 = 1ull << 33;
const uint64_t SCENEOBJECT_FLAG_BIT34 = 1ull << 34;
const uint64_t SCENEOBJECT_FLAG_SHADOW_LAYER = 1ull << 40;
const uint64_t SCENEOBJECT_FLAGS_OPAQUE_LAYERS = 0x40000000f7full;

// client.dll:0x743cf0 (1743 B) guess: name
void RenderingPipelineDac_ApplyMaterialAttributes(CSceneObject* pSceneObject) {
    if (!pSceneObject->IsMesh()) {
        return;
    }
    bool bAttribute5cc51bf0 = false; // the names behind these hashes are not known
    bool bAttribute5d9a6706 = false;
    bool bAttribute52010974 = false;
    bool bAttributeE0be7b6e = false;
    bool bShadowsOnly = false;
    bool bCrystal = false;
    bool bWater = false;
    bool bAttribute1a9f22aa = false;
    CUtlString sLightGroup;
    for (CPropMeshBinding* pMesh = (pSceneObject->m_nTypeFlags & 4) != 0 ? pSceneObject->m_pMesh : nullptr; pMesh; pMesh = pMesh->m_pNext) {
        const MaterialDrawDescriptor_t* pDrawCall = pMesh->GetDrawCalls();
        const CPropMeshDesc* pMeshDesc = pMesh->GetMesh();
        if (!pMeshDesc) {
            continue;
        }
        int nDrawCalls = pMeshDesc->m_nDrawCalls;
        for (int i = 0; i < nDrawCalls; ++i, ++pDrawCall) {
            const IMaterial2* pMaterial = pDrawCall->GetMaterial();
            if (!pMaterial) {
                continue;
            }
            if (GetMaterialInt(pMaterial, CUtlStringToken{ 0x5cc51bf0 }, 0) != 0) {
                bAttribute5cc51bf0 = true;
            }
            if (GetMaterialInt(pMaterial, CUtlStringToken{ 0x5d9a6706 }, 0) != 0) {
                bAttribute5d9a6706 = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x52010974 }, false)) {
                bAttribute52010974 = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0xe0be7b6e }, false)) {
                bAttributeE0be7b6e = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x83f9427f /* "ShadowsOnly" */ }, false)) {
                bShadowsOnly = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x29ef5f11 /* "Crystal" */ }, false)) {
                bCrystal = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x3ec3a13b /* "bDotaWater" */ }, false)) {
                bWater = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x1a9f22aa }, false)) {
                bAttribute1a9f22aa = true;
            }
            pMaterial->GetStringAttribute(&sLightGroup, CUtlStringToken{ 0xb2f4b599 });
        }
    }

    if (!sLightGroup.IsEmpty()) {
        g_pSceneSystem->SetSceneObjectLightGroup(pSceneObject, MakeStringToken(sLightGroup.Get()));
        pSceneObject->AddRenderFlags(SCENEOBJECT_FLAG_LIGHT_GROUP);
    }
    if (bAttribute5d9a6706) {
        pSceneObject->RemoveRenderFlags(SCENEOBJECT_FLAGS_OPAQUE_LAYERS);
    } else if (bAttribute5cc51bf0) {
        pSceneObject->GetExtraData()->m_IntAttributes.Set(0x0be5d1a7, 1);
    }
    if (pSceneObject->HasRenderFlag(SCENEOBJECT_FLAG_BIT33) && bAttribute52010974) {
        pSceneObject->RemoveRenderFlags(SCENEOBJECT_FLAG_BIT33);
    }
    if ((pSceneObject->HasRenderFlag(SCENEOBJECT_FLAG_CASTS_SHADOWS) || bShadowsOnly) && !bAttributeE0be7b6e) {
        pSceneObject->AddRenderFlags(SCENEOBJECT_FLAG_SHADOW_LAYER);
    } else {
        pSceneObject->RemoveRenderFlags(SCENEOBJECT_FLAG_SHADOW_LAYER);
    }
    if (bShadowsOnly) {
        pSceneObject->RemoveRenderFlags(SCENEOBJECT_FLAG_CASTS_SHADOWS);
    }
    if (bCrystal) {
        g_pSceneSystem->SetSceneObjectLightGroup(pSceneObject, CUtlStringToken{ 0xc2932f2e /* "DotaCrystal" */ });
    }
    if (bAttribute1a9f22aa && !pSceneObject->HasRenderFlag(SCENEOBJECT_FLAG_BIT15)) {
        pSceneObject->GetExtraData()->m_IntAttributes.Set(0xdfe11103, 1);
        if (g_pRenderHardwareConfig->SupportsFeatureBit28()) {
            pSceneObject->GetExtraData()->m_IntAttributes.Set(0xbefae9cc, 1);
        }
    }
    if (bWater) {
        g_pSceneSystem->SetSceneObjectLightGroup(pSceneObject, CUtlStringToken{ 0x596e5326 /* "NormalWaterLayer" */ });
        if ((pSceneObject->m_nRenderFlags & SCENEOBJECT_FLAG_HAS_LAYER_TAG) == 0) {
            pSceneObject->m_nUnkA4 = 0x596e5326;
        }
    }
}

// client.dll:0x74d060 (1796 B) guess: name
void RenderingPipelineDota_ApplyMaterialAttributes(CSceneObject* pSceneObject) {
    if (!pSceneObject->IsMesh()) {
        return;
    }
    bool bAttribute5cc51bf0 = false; // the names behind these hashes are not known
    bool bAttribute5d9a6706 = false;
    bool bAttribute52010974 = false;
    bool bAttributeE0be7b6e = false;
    bool bShadowsOnly = false;
    bool bCrystal = false;
    bool bWater = false;
    bool bAttribute1a9f22aa = false;
    CUtlString sLightGroup;
    for (CPropMeshBinding* pMesh = (pSceneObject->m_nTypeFlags & 4) != 0 ? pSceneObject->m_pMesh : nullptr; pMesh; pMesh = pMesh->m_pNext) {
        const MaterialDrawDescriptor_t* pDrawCall = pMesh->GetDrawCalls();
        const CPropMeshDesc* pMeshDesc = pMesh->GetMesh();
        if (!pMeshDesc) {
            continue;
        }
        int nDrawCalls = pMeshDesc->m_nDrawCalls;
        for (int i = 0; i < nDrawCalls; ++i, ++pDrawCall) {
            const IMaterial2* pMaterial = pDrawCall->GetMaterial();
            if (!pMaterial) {
                continue;
            }
            if (GetMaterialInt(pMaterial, CUtlStringToken{ 0x5cc51bf0 }, 0) != 0) {
                bAttribute5cc51bf0 = true;
            }
            if (GetMaterialInt(pMaterial, CUtlStringToken{ 0x5d9a6706 }, 0) != 0) {
                bAttribute5d9a6706 = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x52010974 }, false)) {
                bAttribute52010974 = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0xe0be7b6e }, false)) {
                bAttributeE0be7b6e = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x83f9427f /* "ShadowsOnly" */ }, false)) {
                bShadowsOnly = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x29ef5f11 /* "Crystal" */ }, false)) {
                bCrystal = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x3ec3a13b /* "bDotaWater" */ }, false)) {
                bWater = true;
            }
            if (GetMaterialBool(pMaterial, CUtlStringToken{ 0x1a9f22aa }, false)) {
                bAttribute1a9f22aa = true;
            }
            pMaterial->GetStringAttribute(&sLightGroup, CUtlStringToken{ 0xb2f4b599 });
        }
    }

    if (!sLightGroup.IsEmpty()) {
        g_pSceneSystem->SetSceneObjectLightGroup(pSceneObject, MakeStringToken(sLightGroup.Get()));
        pSceneObject->AddRenderFlags(SCENEOBJECT_FLAG_LIGHT_GROUP);
    }
    if (bAttribute5d9a6706) {
        pSceneObject->RemoveRenderFlags(SCENEOBJECT_FLAGS_OPAQUE_LAYERS);
    } else if (bAttribute5cc51bf0) {
        pSceneObject->GetExtraData()->m_IntAttributes.Set(0x0be5d1a7, 1);
    }
    if (pSceneObject->HasRenderFlag(SCENEOBJECT_FLAG_BIT33) && bAttribute52010974) {
        pSceneObject->RemoveRenderFlags(SCENEOBJECT_FLAG_BIT33);
    }
    if ((pSceneObject->HasRenderFlag(SCENEOBJECT_FLAG_CASTS_SHADOWS) || bShadowsOnly) && !bAttributeE0be7b6e) {
        pSceneObject->AddRenderFlags(SCENEOBJECT_FLAG_SHADOW_LAYER);
    } else {
        pSceneObject->RemoveRenderFlags(SCENEOBJECT_FLAG_SHADOW_LAYER);
    }
    if (bShadowsOnly) {
        pSceneObject->RemoveRenderFlags(SCENEOBJECT_FLAG_CASTS_SHADOWS);
    }
    if (bCrystal) {
        g_pSceneSystem->SetSceneObjectLightGroup(pSceneObject, CUtlStringToken{ 0xc2932f2e /* "DotaCrystal" */ });
    }
    if (bAttribute1a9f22aa && !pSceneObject->HasRenderFlag(SCENEOBJECT_FLAG_BIT15)) {
        pSceneObject->GetExtraData()->m_IntAttributes.Set(0xdfe11103, 1);
        if (g_pRenderHardwareConfig->SupportsFeatureBit28()) {
            pSceneObject->GetExtraData()->m_IntAttributes.Set(0xbefae9cc, 1);
        }
    }
    if (bWater) {
        g_pSceneSystem->SetSceneObjectLightGroup(pSceneObject, CUtlStringToken{ 0x596e5326 /* "NormalWaterLayer" */ });
        if ((pSceneObject->m_nRenderFlags & SCENEOBJECT_FLAG_HAS_LAYER_TAG) == 0) {
            pSceneObject->m_nUnkA4 = 0x596e5326;
        }
    }
    pSceneObject->RemoveRenderFlags(SCENEOBJECT_FLAG_BIT34);
}
