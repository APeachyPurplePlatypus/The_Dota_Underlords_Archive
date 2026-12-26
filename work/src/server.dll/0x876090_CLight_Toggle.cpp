// src: schema (CLight: m_spawnflags +0x254, m_iStyle +0x440, m_pszPattern +0x448), str "m" (0xc90da4), "a" (0xef5694)
#include <cstdint>

#define GAME_DLL
#include "source2/networkvar.h"

class IVEngineServer_876090
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot1a() = 0; virtual void Slot1b() = 0;
    virtual void Slot1c() = 0; virtual void Slot1d() = 0; virtual void Slot1e() = 0; virtual void Slot1f() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void LightStyle(int32_t nStyle, const char* pszPattern) = 0; // +0x128
};

extern IVEngineServer_876090* engine;

class CLight
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t pathIndex) = 0; // +0xa0

    uint8_t m_aBase[0x254 - 0x08];
    uint32_t m_spawnflags; // +0x254
    uint8_t m_aMid[0x440 - 0x258];
    int32_t m_iStyle; // +0x440
    uint32_t m_nAlign; // +0x444
    const char* m_pszPattern; // +0x448

    void SetSpawnFlags(uint32_t nFlags)
    {
        if (m_spawnflags != nFlags)
        {
            NetworkStateChanged(0x254u, -1, ChangeAccessorFieldPathIndex_t{0xffffu});
            m_spawnflags = nFlags;
        }
    }

    void Toggle();
};

void CLight::Toggle()
{
    if ((m_spawnflags & 1u) != 0u)
    {
        if (m_pszPattern != nullptr)
        {
            engine->LightStyle(m_iStyle, m_pszPattern);
        }
        else
        {
            engine->LightStyle(m_iStyle, "m");
        }
        SetSpawnFlags(m_spawnflags & ~1u);
    }
    else
    {
        engine->LightStyle(m_iStyle, "a");
        SetSpawnFlags(m_spawnflags | 1u);
    }
}
