#pragma once
// src: build 552 librendersystemvulkan.dylib CRenderContextVulkan (RTTI verified); str "IRenderContext" (scenesystem module).
// The slots without a name are named by their number only.

#include <stdint.h>

struct ConstantBufferHandle_t;

// guess: names. What a render pass draws to; the constructor is expanded in client.dll:0x8e310.
struct RenderPassTarget_t {
    uint64_t m_nUnk00; // +0x00
    uint64_t m_nUnk08; // +0x08
};

struct RenderPassTargets_t {
    RenderPassTargets_t() {
        m_nUnk00 = 0;
        for (int i = 0; i < 4; ++i) {
            m_nTargetState[i] = 0;
            m_Targets[i].m_nUnk00 = 0;
            m_Targets[i].m_nUnk08 = 0;
        }
        m_nUnk68 = 0;
        m_nUnk6c = 0;
        m_nUnk6e = 0;
        m_bUnk6f = false;
    }

    uint64_t m_nUnk00;               // +0x00
    RenderPassTarget_t m_Targets[4]; // +0x08
    uint64_t m_nTargetState[4];      // +0x48 // RULE-EXCEPTION: filler-member, not filler: one number per target, cleared in the loop at client.dll:0x8e332
    uint32_t m_nUnk68;               // +0x68
    uint16_t m_nUnk6c;               // +0x6c
    uint8_t m_nUnk6e;                // +0x6e
    bool m_bUnk6f : 1;               // +0x6f
};
static_assert(sizeof(RenderPassTargets_t) == 0x70, "RenderPassTargets_t size");

class IRenderContext {
public:
    virtual void CtxSlot0() = 0;
    virtual void BeginRenderPass(const RenderPassTargets_t& targets) = 0; // slot 1 (+0x08) guess: name; client.dll:0x8e3c4
    virtual void CtxSlot2() = 0;
    virtual void CtxSlot3() = 0;
    virtual void CtxSlot4() = 0;
    virtual void CtxSlot5() = 0;
    virtual void CtxSlot6() = 0;
    virtual void CtxSlot7() = 0;
    virtual void CtxSlot8() = 0;
    virtual void Submit() = 0; // slot 9 (+0x48) guess: name; the end of a CRenderContextPtr calls it before the context goes back, client.dll:0x6d019c
    virtual void CtxSlot10() = 0;
    virtual void CtxSlot11() = 0;
    virtual void CtxSlot12() = 0;
    virtual void CtxSlot13() = 0;
    virtual void CtxSlot14() = 0;
    virtual void CtxSlot15() = 0;
    virtual void CtxSlot16() = 0;
    virtual void CtxSlot17() = 0;
    virtual void CtxSlot18() = 0;
    virtual void CtxSlot19() = 0;
    virtual void CtxSlot20() = 0;
    virtual void CtxSlot21() = 0;
    virtual void CtxSlot22() = 0;
    virtual void CtxSlot23() = 0;
    virtual void CtxSlot24() = 0;
    virtual void CtxSlot25() = 0;
    virtual void CtxSlot26() = 0;
    virtual void CtxSlot27() = 0;
    virtual void CtxSlot28() = 0;
    virtual void CtxSlot29() = 0;
    virtual void CtxSlot30() = 0;
    virtual void CtxSlot31() = 0;
    virtual void CtxSlot32() = 0;
    virtual void CtxSlot33() = 0;
    // guess: the names of slots 34 and 35. A constant buffer of the frame: *ppData is null when there was no room.
    virtual ConstantBufferHandle_t* LockDynamicConstantBuffer(int nSizeInBytes, void** ppData) = 0;             // slot 34 (+0x110) client.dll:0x5c4f6b
    virtual void UnlockDynamicConstantBuffer(ConstantBufferHandle_t* hBuffer, int nSizeInBytes) = 0;           // slot 35 (+0x118) client.dll:0x5c4fa4
    virtual void CtxSlot36() = 0;
    virtual void CtxSlot37() = 0;
    virtual void CtxSlot38() = 0;
    virtual void CtxSlot39() = 0;
    virtual void CtxSlot40() = 0;
    virtual void CtxSlot41() = 0;
    virtual void CtxSlot42() = 0;
    virtual void CtxSlot43() = 0;
    virtual void CtxSlot44() = 0;
    virtual void CtxSlot45() = 0;
    virtual void CtxSlot46() = 0;
    virtual void CtxSlot47() = 0;
    virtual void CtxSlot48() = 0;
    virtual void CtxSlot49() = 0;
    virtual void CtxSlot50() = 0;
    virtual void CtxSlot51() = 0;
    virtual void CtxSlot52() = 0;
    virtual void CtxSlot53() = 0;
    virtual void CtxSlot54() = 0;
    virtual void CtxSlot55() = 0;
    virtual void CtxSlot56() = 0;
    virtual void CtxSlot57() = 0;
    virtual void CtxSlot58() = 0;
    virtual void CtxSlot59() = 0;
    virtual void CtxSlot60() = 0;
    virtual void CtxSlot61() = 0;
    virtual void CtxSlot62() = 0;
    virtual void CtxSlot63() = 0;
    virtual void CtxSlot64() = 0;
    virtual void CtxSlot65() = 0;
    virtual void CtxSlot66() = 0;
    virtual void CtxSlot67() = 0;
    virtual void CtxSlot68() = 0;
    virtual void CtxSlot69() = 0;
    virtual void CtxSlot70() = 0;
    virtual void CtxSlot71() = 0;
    virtual void CtxSlot72() = 0;
    virtual void CtxSlot73() = 0;
    virtual void CtxSlot74() = 0;
    virtual void CtxSlot75() = 0;
    virtual void CtxSlot76() = 0;
    virtual void CtxSlot77() = 0;
    virtual void CtxSlot78() = 0;
    virtual void CtxSlot79() = 0;
    virtual void CtxSlot80() = 0;
    virtual void CtxSlot81() = 0;
    virtual void CtxSlot82() = 0;
    virtual void CtxSlot83() = 0;
    virtual void CtxSlot84() = 0;
    virtual void CtxSlot85() = 0;
    virtual void CtxSlot86() = 0;
    virtual void CtxSlot87() = 0;
    virtual void CtxSlot88() = 0;
    virtual void CtxSlot89() = 0;
    virtual void CtxSlot90() = 0;
    virtual void CtxSlot91() = 0;
    virtual void CtxSlot92() = 0;
    virtual void CtxSlot93() = 0;
    virtual void CtxSlot94() = 0;
    virtual void CtxSlot95() = 0;
    virtual void CtxSlot96() = 0;
    virtual void CtxSlot97() = 0;
    virtual void CtxSlot98() = 0;
    virtual void CtxSlot99() = 0;
    virtual void CtxSlot100() = 0;
    virtual void CtxSlot101() = 0;
    virtual void CtxSlot102() = 0;
    virtual void CtxSlot103() = 0;
    virtual void CtxSlot104() = 0;
    virtual void CtxSlot105() = 0;
    virtual void CtxSlot106() = 0;
    virtual void CtxSlot107() = 0;
    virtual void CtxSlot108() = 0;
    virtual void CtxSlot109() = 0;
    virtual void CtxSlot110() = 0;
    virtual void CtxSlot111() = 0;
    virtual void CtxSlot112() = 0;
    virtual void CtxSlot113() = 0;
    virtual void CtxSlot114() = 0;
    virtual void SetThreadIndex(int nThreadIndex) = 0; // slot 115 (+0x398) guess: name; client.dll:0x8e3b3 passes Plat_GetThreadIndex()
};
