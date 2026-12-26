// src: guess - IDACGameDefinition-derived operator= (host.dll:0x1d9ae0, 899 B)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include "source2/tier1/utlvector.h"

// src: guess - out-of-line template instantiations emitted in host.dll (0x1bafe0, 0x1db620, 0x1bc5c0)
template <>
void CUtlVector<int>::SetCountNonDestructively(int count);
template <>
void CUtlVector<float>::SetCountNonDestructively(int count);
template <>
CUtlVector<uint32_t>& CUtlVector<uint32_t>::operator=(const CUtlVector<uint32_t>& other);
template <>
CUtlVector<uint64_t>& CUtlVector<uint64_t>::operator=(const CUtlVector<uint64_t>& other);

class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
};

struct DAC_UnitDef_t : public IDACGameDefinition {
    int32_t m_nField08;
    int32_t m_nField0C;
    uint64_t m_nField10;
    uint64_t m_nField18;
    uint64_t m_nField20;
    uint64_t m_nField28;
    uint64_t m_nField30;
    uint64_t m_nField38;
    int32_t m_nField40;
    int32_t m_nField44;
    bool m_bField48;
    uint64_t m_nField50;
    CUtlVector<int> m_vecInt58;
    CUtlVector<int> m_vecInt70;
    CUtlVector<int> m_vecInt88;
    CUtlVector<int> m_vecIntA0;
    CUtlVector<int> m_vecIntB8;
    CUtlVector<float> m_vecFloatD0;
    int32_t m_nFieldE8;
    int32_t m_nFieldEC;
    bool m_bFlagF0;
    bool m_bFlagF1;
    bool m_bFlagF2;
    bool m_bFlagF3;
    bool m_bFlagF4;
    bool m_bFlagF5;
    bool m_bFlagF6;
    bool m_bFlagF7;
    bool m_bFlagF8;
    bool m_bFlagF9;
    bool m_bFlagFA;
    bool m_bFlagFB;
    bool m_bFlagFC;
    bool m_bFlagFD;
    bool m_bFlagFE;
    int32_t m_nField100;
    int32_t m_nField104;
    int32_t m_nField108;
    CUtlVector<uint32_t> m_vecUint110;
    CUtlVector<uint64_t> m_vecUint64_128;

    DAC_UnitDef_t& operator=(const DAC_UnitDef_t& other);
};
static_assert(sizeof(DAC_UnitDef_t) == 0x140, "DAC_UnitDef_t size");
static_assert(offsetof(DAC_UnitDef_t, m_nField50) == 0x50, "m_nField50");
static_assert(offsetof(DAC_UnitDef_t, m_vecInt58) == 0x58, "m_vecInt58");
static_assert(offsetof(DAC_UnitDef_t, m_vecFloatD0) == 0xd0, "m_vecFloatD0");
static_assert(offsetof(DAC_UnitDef_t, m_nFieldE8) == 0xe8, "m_nFieldE8");
static_assert(offsetof(DAC_UnitDef_t, m_bFlagFE) == 0xfe, "m_bFlagFE");
static_assert(offsetof(DAC_UnitDef_t, m_nField100) == 0x100, "m_nField100");
static_assert(offsetof(DAC_UnitDef_t, m_vecUint110) == 0x110, "m_vecUint110");
static_assert(offsetof(DAC_UnitDef_t, m_vecUint64_128) == 0x128, "m_vecUint64_128");

DAC_UnitDef_t& DAC_UnitDef_t::operator=(const DAC_UnitDef_t& other) {
    m_nField08 = other.m_nField08;
    m_nField0C = other.m_nField0C;
    m_nField10 = other.m_nField10;
    m_nField18 = other.m_nField18;
    m_nField20 = other.m_nField20;
    m_nField28 = other.m_nField28;
    m_nField30 = other.m_nField30;
    m_nField38 = other.m_nField38;
    m_nField40 = other.m_nField40;
    m_nField44 = other.m_nField44;
    m_bField48 = other.m_bField48;
    m_nField50 = other.m_nField50;
    m_vecInt58 = other.m_vecInt58;
    m_vecInt70 = other.m_vecInt70;
    m_vecInt88 = other.m_vecInt88;
    m_vecIntA0 = other.m_vecIntA0;
    m_vecIntB8 = other.m_vecIntB8;
    m_vecFloatD0 = other.m_vecFloatD0;
    m_nFieldE8 = other.m_nFieldE8;
    m_nFieldEC = other.m_nFieldEC;
    m_bFlagF0 = other.m_bFlagF0;
    m_bFlagF1 = other.m_bFlagF1;
    m_bFlagF2 = other.m_bFlagF2;
    m_bFlagF3 = other.m_bFlagF3;
    m_bFlagF4 = other.m_bFlagF4;
    m_bFlagF5 = other.m_bFlagF5;
    m_bFlagF6 = other.m_bFlagF6;
    m_bFlagF7 = other.m_bFlagF7;
    m_bFlagF8 = other.m_bFlagF8;
    m_bFlagF9 = other.m_bFlagF9;
    m_bFlagFA = other.m_bFlagFA;
    m_bFlagFB = other.m_bFlagFB;
    m_bFlagFC = other.m_bFlagFC;
    m_bFlagFD = other.m_bFlagFD;
    m_bFlagFE = other.m_bFlagFE;
    m_nField100 = other.m_nField100;
    m_nField104 = other.m_nField104;
    m_nField108 = other.m_nField108;
    m_vecUint110 = other.m_vecUint110;
    m_vecUint64_128 = other.m_vecUint64_128;
    return *this;
}
