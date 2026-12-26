// src: schema (m_pSceneNode +0x1a0 -> vtable +0x40 -> +0x3c0 -> vtable +0xc0/+0xa8), server.dll:0x6f4ac0 (78 B)
#include <cstdint>

class CAnimTarget_6f4ac0
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void ApplyKey(uint32_t nKey) = 0;                // +0xa8
    virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual uint32_t* QueryKey(uint32_t* pOutKey) = 0;       // +0xc0
};

struct CAnimHolder_6f4ac0
{
    uint8_t m_aPrefix[0x3c0];
    CAnimTarget_6f4ac0* m_pTarget; // +0x3c0
};

class CSceneNode_6f4ac0
{
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual CAnimHolder_6f4ac0* GetAnimHolder() = 0; // +0x40
};

class CAnimResetEntity_6f4ac0
{
public:
    uint8_t m_aHead[0x1a0];
    CSceneNode_6f4ac0* m_pSceneNode; // +0x1a0

    void RefreshAnimTarget();
};

void CAnimResetEntity_6f4ac0::RefreshAnimTarget()
{
    CAnimHolder_6f4ac0* pHolder = m_pSceneNode->GetAnimHolder();
    CAnimTarget_6f4ac0* pTarget = pHolder != nullptr ? pHolder->m_pTarget : nullptr;
    uint32_t nTemp;
    pTarget->ApplyKey(*pTarget->QueryKey(&nTemp));
}
