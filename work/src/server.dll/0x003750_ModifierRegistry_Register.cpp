// src: str "modifier_ignore_max_ms" (FUN_003750, modifier registration via function-local registry static)
// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
class IMemAlloc {
public:
    virtual void* Reserved0();
    virtual void* Alloc(unsigned long long nSize);
};
extern __declspec(dllimport) void CMemAllocSystemInitialize();
extern __declspec(dllimport) IMemAlloc* g_pMemAlloc;
inline IMemAlloc* MemAllocator() { CMemAllocSystemInitialize(); return g_pMemAlloc; }
class CUtlMemoryPoolBase {
public:
    CUtlMemoryPoolBase(int nGrowSize, int nInitSize, bool bGrowable);
    ~CUtlMemoryPoolBase();
    void* m_pHead[16];
};
struct CRegTable {
    CRegTable() : m_nCount(0), m_pData(0), m_nSize(0x80), m_nGrow(0) {
        m_pData = MemAllocator()->Alloc((long long)m_nSize * 8);
    }
    int m_nCount;
    void* m_pData;
    int m_nSize;
    int m_nGrow;
};
class IModifierRegistry {
public:
    virtual void Register(const void* pData, const char* pszName) = 0;
};
class CModifierRegistry : public IModifierRegistry {
public:
    CModifierRegistry() : m_Pool(0, 0x80, false) {}
    ~CModifierRegistry();
    virtual void Register(const void* pData, const char* pszName);
    CRegTable m_Table;
    CUtlMemoryPoolBase m_Pool;
};
extern char g_ModData[];
IModifierRegistry* GetModifierRegistry() {
    static CModifierRegistry s_Registry;
    return &s_Registry;
}
void FUN_003750() {
    GetModifierRegistry()->Register(g_ModData, "modifier_ignore_max_ms");
}
