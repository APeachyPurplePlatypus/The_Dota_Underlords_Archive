// FUN_001800 (host.dll): file-scope dynamic initializer; the object allocates a g_nEntries x 16 byte table from the tier0 allocator.
// src: FUN_001800
class IMemAlloc {
public:
    virtual void *Reserved0(unsigned long long) = 0;
    virtual void *Alloc(unsigned long long nSize) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc *g_pMemAlloc;
extern "C" __declspec(dllimport) void CMemAllocSystemInitialize();
struct Entry { char data[16]; };
extern int g_nEntries;
struct CEntryTable {
    Entry *m_pEntries;
    CEntryTable() { CMemAllocSystemInitialize(); m_pEntries = (Entry *)g_pMemAlloc->Alloc((unsigned long long)g_nEntries * sizeof(Entry)); }
    ~CEntryTable();
};
CEntryTable g_EntryTable;
