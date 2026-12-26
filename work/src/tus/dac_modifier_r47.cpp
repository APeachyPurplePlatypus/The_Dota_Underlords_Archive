// src: RTTI (cls=CDAC_Modifier_Jull_HappyHour)
// src: guess - Compute modifier status/priority enum from unit state flags and modifier name hash.
// Target: server.dll:0x2a4a20 (401 B)

#include <stdint.h>

struct DACModifierStateFlags_t {
    DACModifierStateFlags_t() : m_nLow(0), m_nHigh(0) {}

    bool HasFlag(int nBit) const {
        return ((m_nLow >> nBit) & 1) != 0;
    }

    uint64_t m_nLow;  // +0x00
    uint64_t m_nHigh; // +0x08
};
static_assert(sizeof(DACModifierStateFlags_t) == 16, "DACModifierStateFlags_t size");

class CDACModifierBase {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void CheckState(DACModifierStateFlags_t* pOut) {}
    virtual void Slot3() {}
    virtual void Slot4() {}
    virtual void Slot5() {}
    virtual void Slot6() {}
    virtual void Slot7() {}
    virtual bool IsDebuff() { return false; }

    int GetModifierStatusType();

    uint64_t m_nHeader0;      // +0x08
    uint64_t m_nHeader1;      // +0x10
    uint64_t m_nHeader2;      // +0x18
    uint64_t m_nHeader3;      // +0x20
    uint32_t m_nNameHash;     // +0x28
};

// server.dll:0x2a4a20 (401 B)
int CDACModifierBase::GetModifierStatusType() {
    DACModifierStateFlags_t flags;
    CheckState(&flags);
    if (flags.HasFlag(45)) {
        return 0;
    }
    if (!IsDebuff()) {
        return 13;
    }
    if (flags.HasFlag(11) || m_nNameHash == 0x1db75aa8u) {
        return 2;
    }
    if (m_nNameHash == 0xc82a221cu || m_nNameHash == 0x952f170cu) {
        return 1;
    }
    if (flags.HasFlag(6)) {
        return 4;
    }
    if (flags.HasFlag(5)) {
        return 3;
    }
    if (m_nNameHash == 0xed0916d4u || m_nNameHash == 0x64f1b233u || m_nNameHash == 0x27ef91c6u) {
        return 5;
    }
    if (m_nNameHash == 0x4d743f53u) {
        return 2;
    }
    if (m_nNameHash == 0xe33b43c7u || m_nNameHash == 0x49f0c460u || m_nNameHash == 0x6d98b93bu || m_nNameHash == 0x9a1eecfa) {
        return 6;
    }
    if (flags.HasFlag(4)) {
        return 8;
    }
    if (flags.HasFlag(0)) {
        return 10;
    }
    if (flags.HasFlag(3)) {
        return 9;
    }
    if (flags.HasFlag(1)) {
        return 11;
    }
    if (flags.HasFlag(26)) {
        return 12;
    }
    return 13;
}
