// src: RTTI .?AUDAC_SynergyData_t@@ (host.dll:0x1dd290, 2003 B, base IDACGameDefinition vtable 0x33d250)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
};

struct DAC_SynergyData_t : public IDACGameDefinition {
    int32_t m_nSynergyID;
    int32_t m_nFlags;
    CUtlVector<int> m_vecTiers;
    uint64_t m_nIconData;
    uint64_t m_nColorData;
    CUtlString m_strName;
    CUtlVector<int> m_vecLevels0;
    CUtlVector<int> m_vecLevels1;
    CUtlVector<int> m_vecLevels2;
    CUtlVector<int> m_vecLevels3;
    CUtlVector<int> m_vecLevels4;
    CUtlVector<int> m_vecLevels5;
    CUtlVector<int> m_vecLevels6;
    CUtlVector<int> m_vecLevels7;
    CUtlVector<int> m_vecLevels8;
    CUtlVector<int> m_vecLevels9;
    CUtlVector<int> m_vecLevels10;
    CUtlVector<int> m_vecLevels11;
    CUtlVector<int> m_vecLevels12;
    CUtlVector<CUtlString> m_vecModifiers;
    uint64_t m_nSortKey;
    CUtlVector<CUtlString> m_vecEffects;
    CUtlVector<int> m_vecUnitIDs;
};
static_assert(sizeof(DAC_SynergyData_t) == 0x1c8, "DAC_SynergyData_t size");
static_assert(offsetof(DAC_SynergyData_t, m_vecTiers) == 0x10, "m_vecTiers");
static_assert(offsetof(DAC_SynergyData_t, m_strName) == 0x38, "m_strName");
static_assert(offsetof(DAC_SynergyData_t, m_vecLevels0) == 0x40, "m_vecLevels0");
static_assert(offsetof(DAC_SynergyData_t, m_vecLevels12) == 0x160, "m_vecLevels12");
static_assert(offsetof(DAC_SynergyData_t, m_vecModifiers) == 0x178, "m_vecModifiers");
static_assert(offsetof(DAC_SynergyData_t, m_vecEffects) == 0x198, "m_vecEffects");
static_assert(offsetof(DAC_SynergyData_t, m_vecUnitIDs) == 0x1b0, "m_vecUnitIDs");

DAC_SynergyData_t* CreateSynergyData() {
    return new DAC_SynergyData_t();
}
