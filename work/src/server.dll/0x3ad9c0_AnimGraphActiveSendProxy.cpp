// src: schema (CBaseAnimating::m_pRenderComponent +0x1a0, CSkeletonInstance +0x3c0/+0xe4), server.dll:0x3ad9c0 (68 B)
#include <cstdint>
#include <cstring>

struct CSkeletonInstance_3ad9c0 {
    uint8_t m_aPrefix[0xe4];
    bool m_bAnimGraphActive;
};

struct CBodyComponent_3ad9c0 {
    uint8_t m_aPrefix[0x3c0];
    CSkeletonInstance_3ad9c0* m_pSkeleton;
};

struct CRenderComponent_3ad9c0 {
    void** m_pVTable;

    CBodyComponent_3ad9c0* GetBodyConst() {
        typedef CBodyComponent_3ad9c0* (*Fn)(CRenderComponent_3ad9c0*);
        return reinterpret_cast<Fn>(m_pVTable[0x40 / 8])(this);
    }
};

struct CBaseAnimating_3ad9c0 {
    uint8_t m_aPrefix[0x1a0];
    CRenderComponent_3ad9c0* m_pRenderComponent;
};

struct CSendProxyContext_3ad9c0 {
    void** m_pVTable;

    CBaseAnimating_3ad9c0* GetEntity() {
        typedef CBaseAnimating_3ad9c0* (*Fn)(CSendProxyContext_3ad9c0*);
        return reinterpret_cast<Fn>(m_pVTable[0x158 / 8])(this);
    }
};

void AnimGraphActiveSendProxy_3ad9c0(CSendProxyContext_3ad9c0* pCtx, void* pArg2, void* pArg3, void** ppOut) {
    (void)pArg2;
    (void)pArg3;
    CBaseAnimating_3ad9c0* pEnt = pCtx->GetEntity();
    if (!pEnt) {
        std::memset(ppOut, 0, sizeof(*ppOut));
        return;
    }
    CBodyComponent_3ad9c0* pBody = pEnt->m_pRenderComponent->GetBodyConst();
    CSkeletonInstance_3ad9c0* pSkel = pBody ? pBody->m_pSkeleton : nullptr;
    if (!pSkel->m_bAnimGraphActive) {
        std::memset(ppOut, 0, sizeof(*ppOut));
    }
}
