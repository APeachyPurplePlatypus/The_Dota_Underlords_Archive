// src: str "C_DAC_ChallengeMapClaim" (datamap_t class name); static image of the entry (member name, offset, type) and the values stored at run time.
// client.dll:0x031a90 (205 B): data-description initializer of C_DAC_ChallengeMapClaim (base map C_DynamicProp), one entry.
// Unproven references: 19 of 24, all addresses of data (class map, base map, entry, guard, strings). The comparators do not name them;
//      class, base map and entry were read from the module at these addresses.
// guess: the Source BEGIN_DATADESC_GUTS shape and name of the function. Area game; profile valve, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w171_datadesc.h"

class C_DynamicProp : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_DAC_ChallengeMapClaim : public C_DynamicProp {
public:
    static datamap_t m_DataMap;
};

datamap_t C_DAC_ChallengeMapClaim::m_DataMap = { nullptr, 0, "C_DAC_ChallengeMapClaim", nullptr };

template <typename T> void DataMapInit(T*);

template <> void DataMapInit<C_DAC_ChallengeMapClaim>(C_DAC_ChallengeMapClaim*) {
    typedef C_DAC_ChallengeMapClaim classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_DynamicProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszClaimName", 0xb18, 1, DataDescFlags(6), "ClaimName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
