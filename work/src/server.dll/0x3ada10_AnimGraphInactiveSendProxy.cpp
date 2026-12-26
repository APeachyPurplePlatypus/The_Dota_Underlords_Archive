// src: schema (CBaseAnimating::m_pRenderComponent +0x1a0, CSkeletonInstance +0x3c0/+0xe4), server.dll:0x3ada10 (68 B)
#include <cstdint>
#include <cstring>

struct CSkeletonInstance_3ada10 {
    uint8_t m_aPrefix[0xe4];
    bool m_bAnimGraphActive;
};

struct CBodyComponent_3ada10 {
    uint8_t m_aPrefix[0x3c0];
    CSkeletonInstance_3ada10* m_pSkeleton;
};

struct CRenderComponent_3ada10 {
    void** m_pVTable;

    CBodyComponent_3ada10* GetBodyConst() {
        typedef CBodyComponent_3ada10* (*Fn)(CRenderComponent_3ada10*);
        return reinterpret_cast<Fn>(m_pVTable[0x40 / 8])(this);
    }
};

struct CBaseAnimating_3ada10 {
    uint8_t m_aPrefix[0x1a0];
    CRenderComponent_3ada10* m_pRenderComponent;
};

struct CSendProxyContext_3ada10 {
    void** m_pVTable;

    CBaseAnimating_3ada10* GetEntity() {
        typedef CBaseAnimating_3ada10* (*Fn)(CSendProxyContext_3ada10*);
        return reinterpret_cast<Fn>(m_pVTable[0x158 / 8])(this);
    }
};

void AnimGraphInactiveSendProxy_3ada10(CSendProxyContext_3ada10* pCtx, void* pArg2, void* pArg3, void** ppOut) {
    (void)pArg2;
    (void)pArg3;
    CBaseAnimating_3ada10* pEnt = pCtx->GetEntity();
    if (!pEnt) {
        std::memset(ppOut, 0, sizeof(*ppOut));
        return;
    }
    CBodyComponent_3ada10* pBody = pEnt->m_pRenderComponent->GetBodyConst();
    CSkeletonInstance_3ada10* pSkel = pBody ? pBody->m_pSkeleton : nullptr;
    if (pSkel->m_bAnimGraphActive) {
        std::memset(ppOut, 0, sizeof(*ppOut));
    }
}
