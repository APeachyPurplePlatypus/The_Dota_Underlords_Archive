// src: disasm client.dll:0xa42370 (108 B), server.dll:0xb09080 (108 B, twin).
// src: guess - CompareByPriorityThenPtr (strict weak ordering comparator: key(a) < key(b), tie-break by pointer).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

struct CSorterItem;
float GetSorterItemPriority(const CSorterItem* pItem); // src: client.dll:0x29eaf0

// client.dll:0xa42370 (108 B), server.dll:0xb09080 (108 B)
bool CompareByPriorityThenPtr(const CSorterItem* const& a, const CSorterItem* const& b) {
    float pa = GetSorterItemPriority(a);
    float pb = GetSorterItemPriority(b);
    if (pa < pb) {
        return true;
    }
    if (pa > pb) {
        return false;
    }
    return a < b;
}
