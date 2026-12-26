// src: schema (CNetworkVar uint8_t m_nRenderMode +0x639, m_nSavedRenderMode +0x638, m_bActive +0x63b), server.dll:0x818420 (140 B)
#include <cstdint>

#define GAME_DLL
#include "source2/networkvar.h"

class CRenderModeToggle_818420
{
public:
    typedef CRenderModeToggle_818420 ThisClass;

    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t pathIndex) = 0; // +0xa0

    uint8_t m_aBase[0x638 - 0x08];
    uint8_t m_nSavedRenderMode;        // +0x638
    CNetworkVar(uint8_t, m_nRenderMode); // +0x639
    uint8_t m_nReserved;               // +0x63a
    bool m_bActive;                    // +0x63b

    void ToggleRenderMode();
};

void CRenderModeToggle_818420::ToggleRenderMode()
{
    if (m_bActive)
    {
        m_nRenderMode = 3u;
        m_bActive = false;
    }
    else
    {
        m_nRenderMode = m_nSavedRenderMode;
        m_bActive = true;
    }
}
