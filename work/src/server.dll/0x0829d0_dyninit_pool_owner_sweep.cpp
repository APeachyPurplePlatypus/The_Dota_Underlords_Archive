// FUN_0829d0 (server.dll): file-scope growable pool object: a CUtlMemoryPool-style base
// built with (grow=0, init=0x10, bool), followed by an int count and two pointers.
// src: FUN_0829d0
class CUtlMemoryPoolBase {
public:
    CUtlMemoryPoolBase(int nGrowSize, int nInitSize, bool bGrowable);
    ~CUtlMemoryPoolBase();
    void* m_pHead[16];
};
class CPoolOwner {
public:
    CPoolOwner() : m_Pool(0, 16, false), m_nCount(0), m_pFirst(0), m_pLast(0) {}
    ~CPoolOwner();
    CUtlMemoryPoolBase m_Pool;
    int m_nCount;
    void* m_pFirst;
    void* m_pLast;
};
static CPoolOwner g_PoolOwner;

// FUN_06fdf0 variant: same layout with a trailing 16-bit field
class CPoolOwnerW {
public:
    CPoolOwnerW() : m_Pool(0, 16, false), m_nCount(0), m_pFirst(0), m_pLast(0), m_nFlags(0) {}
    ~CPoolOwnerW();
    CUtlMemoryPoolBase m_Pool;
    int m_nCount;
    void* m_pFirst;
    void* m_pLast;
    unsigned short m_nFlags;
};
static CPoolOwnerW g_PoolOwnerW;
