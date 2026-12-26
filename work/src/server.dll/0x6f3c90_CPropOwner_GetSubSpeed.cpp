// src: disasm
#include <cstdint>

struct CSubProperties {
    uint32_t m_aFields[65]; // +0x000..+0x103
    float m_flSpeed;        // +0x104
};

class ISubProvider {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual CSubProperties* GetProperties() = 0; // +0x40
};

class CPropOwner {
public:
    uint64_t m_aOwnerFields[52]; // +0x000..+0x19f
    ISubProvider* m_pSub;        // +0x1a0

    float GetSubSpeed();
};

float CPropOwner::GetSubSpeed() {
    return m_pSub->GetProperties()->m_flSpeed;
}
