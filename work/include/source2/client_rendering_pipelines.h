#pragma once
// src: RTTI (.?AVCRenderingPipelineDota@@, .?AVCRenderingPipelineDac@@ in client.dll:0x777d80, 0x777e30)
// Canonical Source 2 rendering pipeline shutdown header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

#include "interfaces/irenderdevice.h"

class ISceneViewPipeline;

class IPipelineSceneViewRegistry {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void UnregisterPipelineDesc(void* pDesc); // slot 26 (+0xd0)
    virtual ISceneViewPipeline* FindPipeline(uint32_t pipelineID); // src: guess - client.dll:0x75c81d, slot 27
};

class IPipelineRenderDevice {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26();
    virtual void ReleaseRenderTarget(void* pTarget); // slot 27 (+0xd8)
};

extern IPipelineSceneViewRegistry* g_pPipelineSceneRegistry; // src: client.dll:0x111bd70
extern IPipelineRenderDevice* g_pPipelineRenderDevice;       // src: client.dll:0x111bc60
extern RenderInputLayout_t* g_hPipelineCommonInputLayout;    // src: client.dll:0x118daa0

// src: RTTI .?AV?$CRenderingPipelineFactory@VCRenderingPipelineDac@@@@ (vtable client.dll:0xe57060); each factory puts itself in front of the
//      list when it is constructed (client.dll:0x3bb56). guess: name of the base class and of the list
class IRenderingPipelineFactory {
public:
    virtual void v00();
    virtual void Shutdown(); // slot 1 (+0x08): client.dll:0x777e30 for the Dac pipeline

    IRenderingPipelineFactory* m_pNext; // +0x08
};
extern IRenderingPipelineFactory* g_pRenderingPipelineFactories; // src: client.dll:0x11420f0

class CRenderingPipelineDac {
public:
    virtual ~CRenderingPipelineDac() {}
    uint64_t m_nReserved08;   // +0x08
    uint64_t m_PipelineDesc;  // +0x10
    uint8_t m_Opaque18[0x10]; // +0x18..+0x28 // RULE-EXCEPTION: filler-member, opaque pipeline descriptor tail before m_pRenderTarget (+0x28)
    void* m_pRenderTarget;    // +0x28

    void Shutdown(); // src: client.dll:0x777e30
};
static_assert(offsetof(CRenderingPipelineDac, m_PipelineDesc) == 0x10, "m_PipelineDesc");
static_assert(offsetof(CRenderingPipelineDac, m_pRenderTarget) == 0x28, "m_pRenderTarget");

class CRenderingPipelineDota {
public:
    virtual ~CRenderingPipelineDota() {}
    uint64_t m_nReserved08;    // +0x08
    uint64_t m_PipelineDesc;   // +0x10
    uint8_t m_Opaque18[0x10];  // +0x18..+0x28 // RULE-EXCEPTION: filler-member, opaque pipeline descriptor tail before m_pRenderTarget (+0x28)
    void* m_pRenderTarget;     // +0x28
    uint8_t m_Opaque30[0x20];  // +0x30..+0x50 // RULE-EXCEPTION: filler-member, opaque dota pipeline fields before m_pExtraResource (+0x50)
    ConstantBufferHandle_t* m_pExtraResource; // +0x50

    void Shutdown(); // src: client.dll:0x777d80
};
static_assert(offsetof(CRenderingPipelineDota, m_pRenderTarget) == 0x28, "m_pRenderTarget");
static_assert(offsetof(CRenderingPipelineDota, m_pExtraResource) == 0x50, "m_pExtraResource");
