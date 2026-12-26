// src: disasm (server.dll:0x421670, 74 B)
#include <cstdint>

struct StateOut_421670 {
    uint64_t m_uA;
    uint64_t m_uB;
    uint16_t m_uC;
    uint8_t m_bFlag;
};

class CEntity_421670 {
public:
    void PrepareState(int32_t nIndex);
    StateOut_421670 CopyState1f0(int32_t nIndex);

    uint64_t m_aPrefix[0x1f0 / 8];
    uint64_t m_uA;
    uint64_t m_uB;
    uint32_t m_uPad200;
    uint16_t m_uC;
};
static_assert(__builtin_offsetof(CEntity_421670, m_uA) == 0x1f0, "a");
static_assert(__builtin_offsetof(CEntity_421670, m_uC) == 0x204, "c");

StateOut_421670 CEntity_421670::CopyState1f0(int32_t nIndex) {
    PrepareState(nIndex);
    StateOut_421670 out;
    out.m_uA = m_uA;
    out.m_uB = m_uB;
    out.m_uC = m_uC;
    out.m_bFlag = 0;
    return out;
}
