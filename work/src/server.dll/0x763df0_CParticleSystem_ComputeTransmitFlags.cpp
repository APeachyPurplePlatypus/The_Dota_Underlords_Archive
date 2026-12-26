// src: RTTI (CParticleSystem), schema (m_pSceneNode +0x1a0, m_bNoSave +0x888), server.dll:0x763df0 (124 B)
#include <cstdint>

class CBaseEntity_763df0
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual uint32_t GetTransmitFlags() = 0; // +0x90
    virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0;
    virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot1a() = 0;
    virtual void Slot1b() = 0; virtual void Slot1c() = 0; virtual void Slot1d() = 0; virtual void Slot1e() = 0;
    virtual void Slot1f() = 0; virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0;
    virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0;
    virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot2a() = 0;
    virtual void Slot2b() = 0; virtual void Slot2c() = 0; virtual void Slot2d() = 0; virtual void Slot2e() = 0;
    virtual void Slot2f() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0;
    virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0;
    virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0; virtual void Slot3a() = 0;
    virtual void Slot3b() = 0; virtual void Slot3c() = 0; virtual void Slot3d() = 0; virtual void Slot3e() = 0;
    virtual void Slot3f() = 0; virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0;
    virtual void Slot43() = 0; virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0;
    virtual void Slot47() = 0; virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot4a() = 0;
    virtual void Slot4b() = 0; virtual void Slot4c() = 0; virtual void Slot4d() = 0; virtual void Slot4e() = 0;
    virtual void Slot4f() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0; virtual void Slot52() = 0;
    virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0; virtual void Slot56() = 0;
    virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0; virtual void Slot5a() = 0;
    virtual void Slot5b() = 0; virtual void Slot5c() = 0; virtual void Slot5d() = 0; virtual void Slot5e() = 0;
    virtual void Slot5f() = 0; virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0;
    virtual void Slot63() = 0; virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0;
    virtual void Slot67() = 0; virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot6a() = 0;
    virtual void Slot6b() = 0; virtual void Slot6c() = 0; virtual void Slot6d() = 0; virtual void Slot6e() = 0;
    virtual void Slot6f() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0; virtual void Slot72() = 0;
    virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0; virtual void Slot76() = 0;
    virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0; virtual void Slot7a() = 0;
    virtual void Slot7b() = 0; virtual void Slot7c() = 0; virtual void Slot7d() = 0; virtual void Slot7e() = 0;
    virtual void Slot7f() = 0; virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0;
    virtual void Slot83() = 0; virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0;
    virtual void Slot87() = 0; virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot8a() = 0;
    virtual void Slot8b() = 0; virtual void Slot8c() = 0; virtual void Slot8d() = 0; virtual void Slot8e() = 0;
    virtual void Slot8f() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0; virtual void Slot92() = 0;
    virtual bool IsPlayer() = 0; // +0x498
};

struct CSceneNode_763df0
{
    uint8_t m_aPrefix[0x40];
    CBaseEntity_763df0* m_pOwner; // +0x40
    CSceneNode_763df0* m_pParent; // +0x48
};

class CParticleSystem
{
public:
    uint8_t m_aHead[0x1a0];
    CSceneNode_763df0* m_pSceneNode; // +0x1a0
    uint8_t m_aMid[0x888 - 0x1a8];
    bool m_bNoSave;                  // +0x888

    uint32_t ComputeTransmitFlags() const;
};

uint32_t CParticleSystem::ComputeTransmitFlags() const
{
    uint32_t nFlags = m_bNoSave ? 0x80000000u : 0u;
    CSceneNode_763df0* pParent = m_pSceneNode->m_pParent;
    if (pParent != nullptr && pParent->m_pOwner != nullptr)
    {
        CBaseEntity_763df0* pOwner = pParent->m_pOwner;
        uint32_t nParentFlags = pOwner->GetTransmitFlags() & 0x8fu;
        if (pOwner->IsPlayer())
        {
            nParentFlags |= 0x80u;
        }
        nFlags |= nParentFlags;
    }
    else
    {
        nFlags |= 0x80u;
    }
    return nFlags;
}
