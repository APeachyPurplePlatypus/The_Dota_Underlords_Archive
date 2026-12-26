#pragma once
// src: RTTI (.?AVCGenerateMipsProceduralLayer@@, .?AVIProceduralLayerRenderer@@ in client.dll:0x078360, 0x078390)
// Canonical Source 2 CGenerateMipsProceduralLayer header (standalone, 0 overlap with frozen headers).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

struct CGenMipsResourceBinding {
    uint8_t m_Opaque00[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t prefix before flags (+0x10)
    uint8_t m_nFlags;         // +0x10
    uint8_t m_Opaque11[7];    // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque ResourceBinding_t flags padding before refcount (+0x18)
    // volatile: atomic refcount read after lock dec in CStrongHandle dtor (client.dll:0x0783e5)
    volatile long m_nRefCount; // +0x18
};
static_assert(offsetof(CGenMipsResourceBinding, m_nFlags) == 0x10, "m_nFlags");
static_assert(offsetof(CGenMipsResourceBinding, m_nRefCount) == 0x18, "m_nRefCount");

class IGenMipsResourceSystem {
public:
    virtual void v00(); virtual void v01();
    virtual void OnResourceZeroRef(CGenMipsResourceBinding* pBinding); // slot 2 (+0x10)
    virtual void v03();
    virtual void NotifyResourceUnbind(CGenMipsResourceBinding* pBinding, int32_t nReason, CGenMipsResourceBinding** ppSlot); // slot 4 (+0x20)
};

class IGenMipsRenderDevice {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71();
    virtual void GenerateMips(void* pCmdList, CGenMipsResourceBinding* const& hTexture); // slot 72 (+0x240)
};

extern IGenMipsResourceSystem* g_pGenMipsResourceSystem; // src: client.dll:0x111bc68
extern IGenMipsRenderDevice* g_pGenMipsRenderDevice;     // src: client.dll:0x111bbf0

struct CGenMipsStrongHandle {
    CGenMipsResourceBinding* m_pBinding; // +0x00

    ~CGenMipsStrongHandle() {
        CGenMipsResourceBinding* pBinding = m_pBinding;
        if (!pBinding) {
            return;
        }
        IGenMipsResourceSystem* pSys = g_pGenMipsResourceSystem;
        if (!pSys) {
            return;
        }
        if ((pBinding->m_nFlags & 0x20) != 0) {
            pSys->NotifyResourceUnbind(pBinding, 2, &m_pBinding);
            pBinding = m_pBinding;
        }
        _InterlockedDecrement(&pBinding->m_nRefCount);
        if (g_pGenMipsResourceSystem) {
            if (m_pBinding->m_nRefCount == 0) {
                g_pGenMipsResourceSystem->OnResourceZeroRef(m_pBinding);
            }
        }
        m_pBinding = nullptr;
    }
};
static_assert(sizeof(CGenMipsStrongHandle) == 0x08, "CGenMipsStrongHandle size");

class IProceduralLayerRenderer {
public:
    virtual ~IProceduralLayerRenderer() {}
    virtual void RenderLayer(void* pContext, void* pCmdList) = 0;
};

class CGenerateMipsProceduralLayer : public IProceduralLayerRenderer {
public:
    CGenMipsStrongHandle m_hTexture; // +0x08

    void RenderLayer(void* pContext, void* pCmdList) override; // src: client.dll:0x078360
};
static_assert(offsetof(CGenerateMipsProceduralLayer, m_hTexture) == 0x08, "m_hTexture");
static_assert(sizeof(CGenerateMipsProceduralLayer) == 0x10, "CGenerateMipsProceduralLayer size");
