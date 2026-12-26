// FUN_001840 (host.dll): file-scope dynamic initializer; the object allocates a g_nSlots x 8 byte table from the tier0 allocator.
// src: FUN_001840
class IMemAlloc {
public:
    virtual void *Reserved0(unsigned long long) = 0;
    virtual void *Alloc(unsigned long long nSize) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc *g_pMemAlloc;
extern "C" __declspec(dllimport) void CMemAllocSystemInitialize();
struct Slot { char data[8]; };
extern int g_nSlots;
struct CSlotTable {
    Slot *m_pSlots;
    CSlotTable() { CMemAllocSystemInitialize(); m_pSlots = (Slot *)g_pMemAlloc->Alloc((unsigned long long)g_nSlots * sizeof(Slot)); }
    ~CSlotTable();
};
CSlotTable g_SlotTable;
