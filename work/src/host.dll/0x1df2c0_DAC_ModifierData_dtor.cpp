// src: RTTI .?AUDAC_ModifierData_t@@ (host.dll:0x1df2c0, 1904 B, base IDACGameDefinition vtable 0x33d250)
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition() {}
};

struct DAC_ModifierData_t : public IDACGameDefinition {
    CUtlString m_strName;
    CUtlVector<int> m_vecList0;
    CUtlVector<CUtlString> m_vecStrList1;
    CUtlVector<CUtlString> m_vecStrList2;
    CUtlVector<CUtlString> m_vecStrList3;
    CUtlVector<CUtlString> m_vecStrList4;
    CUtlVector<int> m_vecList5;
    CUtlVector<int> m_vecList6;
    CUtlVector<CUtlString> m_vecStrList7;
    CUtlVector<CUtlString> m_vecStrList8;
    CUtlVector<int> m_vecList9;
    CUtlVector<int> m_vecList10;
    CUtlVector<int> m_vecList11;
    CUtlVector<int> m_vecList12;
    CUtlVector<int> m_vecList13;
    CUtlVector<int> m_vecList14;
};
static_assert(sizeof(DAC_ModifierData_t) == 0x178, "DAC_ModifierData_t size");

DAC_ModifierData_t* CreateModifierData() {
    return new DAC_ModifierData_t();
}
