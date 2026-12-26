// FUN_055430 family (server.dll): file-scope object holding a tier0-allocated element array,
// a count, and a growable pool built with (grow=0, init=0x20, bool). atexit tail-call.
// src: FUN_055430
class IMemAlloc {
public:
    virtual void* Reserved0();
    virtual void* Alloc(unsigned long long nSize);
};
extern "C" __declspec(dllimport) void CMemAllocSystemInitialize();
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
inline IMemAlloc* MemAllocator() { CMemAllocSystemInitialize(); return g_pMemAlloc; }

class CUtlMemoryPoolBase {
public:
    CUtlMemoryPoolBase(int nGrowSize, int nInitSize, bool bGrowable);
    ~CUtlMemoryPoolBase();
    void* m_pHead[16];
};
template <int ELEM, bool GROWABLE, bool TAIL> class CPoolArray;
template <int ELEM, bool GROWABLE> class CPoolArray<ELEM, GROWABLE, false> {
public:
    CPoolArray() : m_pData(MemAllocator()->Alloc((long long)m_nSize * ELEM)), m_Pool(0, 32, GROWABLE) {}
    ~CPoolArray();
    void* m_pData;
    int m_nSize;
    CUtlMemoryPoolBase m_Pool;
};
template <int ELEM, bool GROWABLE> class CPoolArray<ELEM, GROWABLE, true> {
public:
    CPoolArray() : m_pData(MemAllocator()->Alloc((long long)m_nSize * ELEM)), m_Pool(0, 32, GROWABLE), m_nExtra(0) {}
    ~CPoolArray();
    void* m_pData;
    int m_nSize;
    CUtlMemoryPoolBase m_Pool;
    int m_nExtra;
};
static CPoolArray<16, true, false> g_A;
static CPoolArray<8, true, true> g_B;
static CPoolArray<8, false, false> g_C;
static CPoolArray<16, false, false> g_D;
static CPoolArray<16, true, true> g_E;
static CPoolArray<8, true, false> g_F;
static CPoolArray<16, false, true> g_G;
static CPoolArray<8, false, true> g_H;
