// src: RTTI .?AUDAC_AbilityData_t@@ (host.dll:0x1d9710, 961 B, pair to 0x1deb20)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

// src: guess - out-of-line template instantiations emitted in host.dll (0x1bafe0, 0x1bc5c0)
template <>
void CUtlVector<int>::SetCountNonDestructively(int count);
template <>
void CUtlVector<float>::SetCountNonDestructively(int count);
template <>
CUtlVector<uint64_t>& CUtlVector<uint64_t>::operator=(const CUtlVector<uint64_t>& other);

class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
};

struct DAC_AbilityData_t : public IDACGameDefinition {
    int32_t m_nAbilityID;
    uint64_t m_nSortKey;
    CUtlString m_strName;
    CUtlString m_strIcon;
    int32_t m_nValue;
    bool m_bFlag0;
    bool m_bFlag1;
    bool m_bFlag2;
    bool m_bFlag3;
    bool m_bFlag4;
    bool m_bFlag5;
    bool m_bFlag6;
    CUtlVector<int> m_vecInt0;
    CUtlVector<float> m_vecFloat1;
    CUtlVector<int> m_vecInt2;
    CUtlVector<int> m_vecInt3;
    CUtlVector<float> m_vecFloat4;
    CUtlVector<float> m_vecFloat5;
    CUtlVector<float> m_vecFloat6;
    CUtlVector<uint64_t> m_vecUint64_7;

    DAC_AbilityData_t& operator=(const DAC_AbilityData_t& other);
};
static_assert(sizeof(DAC_AbilityData_t) == 0xf8, "DAC_AbilityData_t size");
static_assert(offsetof(DAC_AbilityData_t, m_strName) == 0x18, "m_strName");
static_assert(offsetof(DAC_AbilityData_t, m_strIcon) == 0x20, "m_strIcon");
static_assert(offsetof(DAC_AbilityData_t, m_nValue) == 0x28, "m_nValue");
static_assert(offsetof(DAC_AbilityData_t, m_bFlag0) == 0x2c, "m_bFlag0");
static_assert(offsetof(DAC_AbilityData_t, m_bFlag6) == 0x32, "m_bFlag6");
static_assert(offsetof(DAC_AbilityData_t, m_vecInt0) == 0x38, "m_vecInt0");
static_assert(offsetof(DAC_AbilityData_t, m_vecFloat1) == 0x50, "m_vecFloat1");
static_assert(offsetof(DAC_AbilityData_t, m_vecInt2) == 0x68, "m_vecInt2");
static_assert(offsetof(DAC_AbilityData_t, m_vecInt3) == 0x80, "m_vecInt3");
static_assert(offsetof(DAC_AbilityData_t, m_vecFloat4) == 0x98, "m_vecFloat4");
static_assert(offsetof(DAC_AbilityData_t, m_vecFloat5) == 0xb0, "m_vecFloat5");
static_assert(offsetof(DAC_AbilityData_t, m_vecFloat6) == 0xc8, "m_vecFloat6");
static_assert(offsetof(DAC_AbilityData_t, m_vecUint64_7) == 0xe0, "m_vecUint64_7");

DAC_AbilityData_t& DAC_AbilityData_t::operator=(const DAC_AbilityData_t& other) {
    m_nAbilityID = other.m_nAbilityID;
    m_nSortKey = other.m_nSortKey;
    m_strName = other.m_strName;
    m_strIcon = other.m_strIcon;
    m_nValue = other.m_nValue;
    m_bFlag0 = other.m_bFlag0;
    m_bFlag1 = other.m_bFlag1;
    m_bFlag2 = other.m_bFlag2;
    m_bFlag3 = other.m_bFlag3;
    m_bFlag4 = other.m_bFlag4;
    m_bFlag5 = other.m_bFlag5;
    m_bFlag6 = other.m_bFlag6;
    m_vecInt0 = other.m_vecInt0;
    m_vecFloat1 = other.m_vecFloat1;
    m_vecInt2 = other.m_vecInt2;
    m_vecInt3 = other.m_vecInt3;
    m_vecFloat4 = other.m_vecFloat4;
    m_vecFloat5 = other.m_vecFloat5;
    m_vecFloat6 = other.m_vecFloat6;
    m_vecUint64_7 = other.m_vecUint64_7;
    return *this;
}
