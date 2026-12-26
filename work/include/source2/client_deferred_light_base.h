#pragma once
// src: RTTI (.?AVCDeferredLightBase@@ in client.dll:0x5c5f20)
//      schema (work/schemas/client.dll.json CDeferredLightBase sizeof 400, 9 fields)
// Canonical Source 2 CDeferredLightBase header (standalone, 0 overlap with frozen headers).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "interfaces/iscenesystem.h"

class CSchemaClassBinding;

struct CDefLightResourceBinding {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t prefix before flags (+0x10)
    uint8_t m_nFlags;         // +0x10
    uint8_t m_Opaque11[7];    // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t flags padding before refcount (+0x18)
    // volatile: atomic refcount read after lock dec in CStrongHandle dtor (client.dll:0x5c5fa9)
    volatile long m_nRefCount; // +0x18
};
static_assert(offsetof(CDefLightResourceBinding, m_nFlags) == 0x10, "m_nFlags");
static_assert(offsetof(CDefLightResourceBinding, m_nRefCount) == 0x18, "m_nRefCount");

class IDefLightResourceSystem {
public:
    virtual void v00(); virtual void v01();
    virtual void OnResourceZeroRef(CDefLightResourceBinding* pBinding); // slot 2 (+0x10)
    virtual void v03();
    virtual void NotifyResourceUnbind(CDefLightResourceBinding* pBinding, int32_t nReason, CDefLightResourceBinding** ppSlot); // slot 4 (+0x20)
};

extern IDefLightResourceSystem* g_pDefLightResourceSystem; // src: client.dll:0x111bc68

struct CDefLightStrongHandle {
    CDefLightResourceBinding* m_pBinding; // +0x00

    ~CDefLightStrongHandle() {
        CDefLightResourceBinding* pBinding = m_pBinding;
        if (!pBinding) {
            return;
        }
        IDefLightResourceSystem* pSys = g_pDefLightResourceSystem;
        if (!pSys) {
            return;
        }
        if ((pBinding->m_nFlags & 0x20) != 0) {
            pSys->NotifyResourceUnbind(pBinding, 2, &m_pBinding);
            pBinding = m_pBinding;
        }
        _InterlockedDecrement(&pBinding->m_nRefCount);
        if (g_pDefLightResourceSystem) {
            if (m_pBinding->m_nRefCount == 0) {
                g_pDefLightResourceSystem->OnResourceZeroRef(m_pBinding);
            }
        }
        m_pBinding = nullptr;
    }
};
static_assert(sizeof(CDefLightStrongHandle) == 0x08, "CDefLightStrongHandle size");

class CDeferredLightBase {
public:
    CDeferredLightBase(); // called by ops 2 and 4 of the schema class ops client.dll:0x97b3a0
    CDeferredLightBase& operator=(const CDeferredLightBase& other); // src: client.dll:0x97b480
    uint64_t m_nReserved08;                    // +0x008
    uint32_t m_LightColor;                     // +0x010
    float m_flIntensity;                       // +0x014
    float m_flLightSize;                       // +0x018
    float m_flSpotFoV;                         // +0x01c
    float m_vLightDirection[3];                // +0x020
    float m_flStartFalloff;                    // +0x02c
    float m_flDistanceFalloff;                 // +0x030
    uint32_t m_nFlags;                         // +0x034
    char m_ProjectedTextureName[256];          // +0x038..+0x138
    uint64_t m_nReserved138;                   // +0x138
    CSceneObject* m_pSceneLightObject;         // +0x140
    uint8_t m_Opaque148[0x20];                 // +0x148..+0x168 // RULE-EXCEPTION: filler-member, opaque light state before texture handle (+0x168)
    CDefLightStrongHandle m_hProjectedTexture; // +0x168
    uint8_t m_Opaque170[0x20];                 // +0x170..+0x190 // RULE-EXCEPTION: filler-member, opaque deferred light tail (sizeof 0x190)

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0: client.dll:0x5c4570
    virtual ~CDeferredLightBase();                       // slot 1: client.dll:0x5c5f20
};
static_assert(offsetof(CDeferredLightBase, m_LightColor) == 0x10, "m_LightColor");
static_assert(offsetof(CDeferredLightBase, m_ProjectedTextureName) == 0x38, "m_ProjectedTextureName");
static_assert(offsetof(CDeferredLightBase, m_pSceneLightObject) == 0x140, "m_pSceneLightObject");
static_assert(offsetof(CDeferredLightBase, m_hProjectedTexture) == 0x168, "m_hProjectedTexture");
static_assert(sizeof(CDeferredLightBase) == 400, "CDeferredLightBase size");
