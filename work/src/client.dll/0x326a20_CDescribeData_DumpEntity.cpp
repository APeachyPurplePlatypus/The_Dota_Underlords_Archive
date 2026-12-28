// src: client.dll:0x326a20 (507 B); str "CDescribeData::DumpEntity"; public Source SDK game/client/hud_pdump.cpp
#include <string.h>
#include "source2/predictioncopy.h"
#include "source2/tier1/utlsortvector.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*); // src: imp:tier0.dll!V_stricmp_fast

// The list hud_pdump shows for one entity. src: public Source SDK game/client/hud_pdump.cpp, hud_lcd.cpp CDescribeData. guess: member names
struct DescribeField_t { // stride 0x30 (client.dll:0x326b71)
    int m_nIndex;
    CUtlString m_strGroup; // +0x08 (compared in 0x3272f0)
    char m_Rest[0x20];
};
class CDescribeFieldLess { // guess: name; the order that the sorted list uses (its Less is out of line at client.dll:0x3272f0)
public:
    // src: client.dll:0x3272f0
    bool Less(const DescribeField_t& a, const DescribeField_t& b, void*) const {
        int nDiff = V_stricmp_fast(a.m_strGroup.Get(), b.m_strGroup.Get());
        if (nDiff < 0)
            return true;
        if (nDiff > 0)
            return false;
        return a.m_nIndex < b.m_nIndex;
    }
};
class CDescribeData { // str "CDescribeData::DumpEntity"; public Source SDK game/client/hud_lcd.cpp has the class
public:
    void DumpEntity();
    void DescribeField(const CFieldPath* pPath, const char*, const char*, const char*, const char*, int, const char*); // src: client.dll:0x326740
    void Print(); // src: client.dll:0x326c20
    CUtlSortVector<DescribeField_t, CDescribeFieldLess> m_Fields; // +0x00
    C_BaseEntity* m_pEntity; // +0x28
    int m_nUnk30;
    int m_nFieldCount; // +0x34
};

void CDescribeData::DumpEntity() {
    if (!m_pEntity)
        return;
    m_nFieldCount = 0;
    {
        CPredictionCopy copyHelper(PC_EVERYTHING, m_pEntity->GetPredictionCopyable(), m_pEntity->GetPredictionCopyable(),
                                   CPredictionCopy::TRANSFERDATA_ERRORCHECK_DESCRIBE);
        copyHelper.SetDescribeFunc(CPredictionCopy::DescribeFunc_t(this, &CDescribeData::DescribeField));
        copyHelper.TransferData("CDescribeData::DumpEntity", m_pEntity->GetEntityIndex().m_nValue, m_pEntity->GetPredDescMap());
        m_Fields.RedoSort();
        Print();
    }
}
