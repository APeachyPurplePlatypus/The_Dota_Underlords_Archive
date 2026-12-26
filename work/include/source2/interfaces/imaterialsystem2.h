#pragma once
// src: build 552 libmaterialsystem2.dylib CMaterialSystem2 (38 slots, RTTI verified) ("VMaterialSystem2_001")
//      + Windows call-site verification on client.dll:0x111bc78:
//        slot 14 (+0x70): FindOrCreateMaterialFromResource (client.dll:0x2b7f1f)
//        slot 15 (+0x78): BindMaterialPass (client.dll:0x79b8d, 0x5c5b50)
//        slot 25 (+0xc8): ReloadMaterials (client.dll:0x207d75)
//        slot 26 (+0xd0): CopyMaterial (client.dll:0x609caa, "_copy%u")

#include <stdint.h>
#include "iapp_system.h"
#include "../resource_strong_handle.h"

struct CRenderAttributes;
struct MaterialPass_t;
class IRenderContext;

class IMaterialSystem2 : public IAppSystem {
public:
    virtual void MatSlot11() = 0;
    virtual void MatSlot12() = 0;
    virtual void MatSlot13() = 0;
    virtual CWeakHandle<InfoForResourceTypeIMaterial2> FindOrCreateMaterialFromResource(const char* pszName) = 0; // slot 14 (+0x70) // src: guess - client.dll:0x2b7f1f, 0x8aa779
    // slot 15 (+0x78) guess: names; prepares the context for one pass of a material mode. src: client.dll:0x79b8d, 0x5c5b50
    virtual void BindMaterialPass(CRenderAttributes* pAttributes, IRenderContext* pRenderContext, void* pShaderBinding, MaterialPass_t* pPass,
                                  void* pUnk5, void* pUnk6, int nMaxTextureSize, int nUnk8) = 0;
    virtual void MatSlot16() = 0;
    virtual void MatSlot17() = 0;
    virtual void MatSlot18() = 0;
    virtual void MatSlot19() = 0;
    virtual void MatSlot20() = 0;
    virtual void MatSlot21() = 0;
    virtual void MatSlot22() = 0;
    virtual void MatSlot23() = 0;
    virtual void MatSlot24() = 0;
    virtual void ReloadMaterials() = 0;                                                          // slot 25 (+0xc8) // src: guess - client.dll:0x207d75
    virtual void** CopyMaterial(void** pOutHandle, void* pSrcHandle, const char* pszName, bool bFlag) = 0; // slot 26 (+0xd0) // src: guess - client.dll:0x609caa "_copy%u"
};

extern IMaterialSystem2* g_pMaterialSystem2; // src: client.dll:0x111bc78
