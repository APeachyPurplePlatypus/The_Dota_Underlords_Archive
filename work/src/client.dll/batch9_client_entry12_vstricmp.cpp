// src: guess - MSVC <algorithm> std::_Partition_by_median_guess_unchecked & std::_Med3_unchecked
// for 12-byte entry struct comparing int32 (+0x08) then virtual +0x38 string via V_stricmp_fast.
// Targets: client.dll:0x194ae0 (1,469 B), client.dll:0x196ab0 (407 B).

#include <algorithm>
#include <utility>
#include <stdint.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

class ILocalizedStringTable {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual const char* GetString(const char* pszKey) = 0;
};

#pragma pack(push, 4)
struct SortEntry12Packed {
    const char* m_pszKey;
    int32_t m_nCategory;
};
#pragma pack(pop)
static_assert(sizeof(SortEntry12Packed) == 12, "SortEntry12Packed must be 12 bytes");

struct SortEntry12Less {
    ILocalizedStringTable* m_pTable;
    int32_t m_nMode;

    bool operator()(const SortEntry12Packed& lhs, const SortEntry12Packed& rhs) const {
        if (lhs.m_nCategory != rhs.m_nCategory) {
            return lhs.m_nCategory < rhs.m_nCategory;
        }
        const char* pLeft = m_pTable ? m_pTable->GetString(lhs.m_pszKey) : "";
        const char* pRight = m_pTable ? m_pTable->GetString(rhs.m_pszKey) : "";
        return V_stricmp_fast(pLeft, pRight) < 0;
    }
};

void Instantiate_Entry12_Sort(SortEntry12Packed* first, SortEntry12Packed* last, ILocalizedStringTable* pTable) {
    SortEntry12Less pred{ pTable, 0 };
    std::sort(first, last, pred);
}
