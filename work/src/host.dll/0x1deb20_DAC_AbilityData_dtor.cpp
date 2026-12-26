// src: RTTI .?AUDAC_AbilityData_t@@ (host.dll:0x1deb20, 897 B, base IDACGameDefinition vtable 0x33d250)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
};

struct DAC_AbilityData_t : public IDACGameDefinition {
    int32_t m_nAbilityID;
    int32_t m_nAbilityFlags;
    uint64_t m_nSortKey;
    CUtlString m_strName;
    CUtlString m_strIcon;
    uint64_t m_nCooldownData;
    uint64_t m_nCostData;
    CUtlVector<int> m_vecValues0;
    CUtlVector<int> m_vecValues1;
    CUtlVector<int> m_vecValues2;
    CUtlVector<int> m_vecValues3;
    CUtlVector<int> m_vecValues4;
    CUtlVector<int> m_vecValues5;
    CUtlVector<int> m_vecValues6;
    CUtlVector<int> m_vecValues7;
};
static_assert(sizeof(DAC_AbilityData_t) == 0xf8, "DAC_AbilityData_t size");
static_assert(offsetof(DAC_AbilityData_t, m_strName) == 0x18, "m_strName");
static_assert(offsetof(DAC_AbilityData_t, m_strIcon) == 0x20, "m_strIcon");
static_assert(offsetof(DAC_AbilityData_t, m_vecValues0) == 0x38, "m_vecValues0");
static_assert(offsetof(DAC_AbilityData_t, m_vecValues7) == 0xe0, "m_vecValues7");

DAC_AbilityData_t* CreateAbilityData() {
    return new DAC_AbilityData_t();
}
