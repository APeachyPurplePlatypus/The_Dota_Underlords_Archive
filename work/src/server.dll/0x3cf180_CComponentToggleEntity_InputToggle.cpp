// src: schema (CBaseModelEntity m_pComponent +0x638, CNetworkVar bool +0x128 via chainer +0x48/+0x50), server.dll:0x3cf180 (100 B)
#include <cstdint>

#define GAME_DLL
#include "source2/networkvar.h"

struct CEntityIdentity_3cf180
{
    uint8_t m_aPrefix[0x30];
    uint32_t m_nFlags; // +0x30
};

class CNetworkOwner_3cf180
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t pathIndex) = 0; // +0xa0

    void* m_pReserved08;
    CEntityIdentity_3cf180* m_pIdentity; // +0x10
};

struct CNetworkComponent_3cf180
{
    uint8_t m_aHead[0x48];
    CNetworkOwner_3cf180* m_pOwner;      // +0x48
    uint16_t m_nPathIndex;               // +0x50
    uint8_t m_aMid[0x128 - 0x52];
    bool m_bEnabled;                     // +0x128

    void SetEnabled(bool bValue)
    {
        if (m_bEnabled != bValue)
        {
            CNetworkOwner_3cf180* pOwner = m_pOwner;
            if (pOwner != nullptr && (pOwner->m_pIdentity->m_nFlags & 0x400u) == 0u)
            {
                pOwner->NetworkStateChanged(0x128u, -1, ChangeAccessorFieldPathIndex_t(m_nPathIndex));
            }
            m_bEnabled = bValue;
        }
    }
};

class CComponentToggleEntity_3cf180
{
public:
    uint8_t m_aBase[0x638];
    CNetworkComponent_3cf180* m_pComponent; // +0x638

    void InputToggle();
};

void CComponentToggleEntity_3cf180::InputToggle()
{
    CNetworkComponent_3cf180* pComp = m_pComponent;
    pComp->SetEnabled(!pComp->m_bEnabled);
}
