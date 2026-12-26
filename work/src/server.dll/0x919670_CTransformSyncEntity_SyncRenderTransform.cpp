// src: schema (CBaseEntity::m_pRenderComponent +0x1a0, CNetworkVar +0xb30/+0xb31), server.dll:0x919670 (148 B)
#include <cstdint>

#define GAME_DLL
#include "source2/networkvar.h"

struct alignas(16) Matrix3x4_919670 {
    float m[3][4];
};

struct CRenderTransform_919670 {
    uint8_t m_aPrefix[0x10];
    Matrix3x4_919670 m_Transform;
};

extern void PrepareTransform_0b49a0(CRenderTransform_919670* pComp);

struct CTransformSyncEntity_919670 {
    typedef CTransformSyncEntity_919670 ThisClass;

    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nIndex = -1, ChangeAccessorFieldPathIndex_t nPath = ChangeAccessorFieldPathIndex_t(-1)) {
        (void)nOffset; (void)nIndex; (void)nPath;
    }

    uint8_t m_aHead[0x198];
    CRenderTransform_919670* m_pRenderComp; // +0x1a0
    uint8_t m_aMid[0xb30 - 0x1a8];
    CNetworkVar(bool, m_bSynced);           // +0xb30
    bool m_bDirty;                          // +0xb31

    void ApplyTransform(Matrix3x4_919670 mat) {
        void** vtbl = *reinterpret_cast<void***>(this);
        typedef void (*Fn)(CTransformSyncEntity_919670*, Matrix3x4_919670);
        reinterpret_cast<Fn>(vtbl[0x868 / 8])(this, mat);
    }

    void SyncRenderTransform();
};

void CTransformSyncEntity_919670::SyncRenderTransform() {
    CRenderTransform_919670* pComp = m_pRenderComp;
    PrepareTransform_0b49a0(pComp);
    ApplyTransform(pComp->m_Transform);
    m_bSynced = true;
    m_bDirty = false;
}
