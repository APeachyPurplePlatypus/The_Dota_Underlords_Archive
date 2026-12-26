// src: atexit destructors for global CGameModelInfoClient, CSaveRestoreDataMgr, and CUtlVector instances in host.dll:
//        0x2cba20 (137 B), 0x2cbab0 (137 B), 0x2cc080 (137 B), 0x2cbf10 (135 B);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc_iface.h"

void DestroyHostSubobject(void* pObj); // host.dll:0x2a3b20

template <class T>
struct CHostUtlVectorGlobal {
    int32_t m_Size;             // +0x00
    int32_t m_Align04;          // +0x04
    T* m_pMemory;               // +0x08
    int32_t m_nAllocationCount; // +0x10
    int32_t m_nGrowSize;        // +0x14

    void Purge() {
        m_Size = 0;
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CHostUtlVectorGlobal() {
        Purge();
        if ((m_nGrowSize & 0xc0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

class IGameModelInfo {
public:
    virtual ~IGameModelInfo() {}
};

class ISaveRestoreDataMgr {
public:
    virtual ~ISaveRestoreDataMgr() {}
};

template <class IBase>
class CAppSystemGlobal : public IBase {
public:
    CHostUtlVectorGlobal<void*> m_vecEntries; // +0x08..+0x20
};

struct CHostVectorWithTail {
    CHostUtlVectorGlobal<void*> m_vecEntries; // +0x00..+0x18
    uint64_t m_Subobject;                     // +0x18

    ~CHostVectorWithTail() {
        DestroyHostSubobject(&m_Subobject);
    }
};

extern CAppSystemGlobal<IGameModelInfo> g_GameModelInfoA;      // host.dll:0x39a450
extern CAppSystemGlobal<IGameModelInfo> g_GameModelInfoB;      // host.dll:0x39a480
extern CAppSystemGlobal<ISaveRestoreDataMgr> g_SaveRestoreMgr; // host.dll:0x39a910
extern CHostVectorWithTail g_HostVectorWithTail;               // host.dll:0x39a680

// host.dll:0x2cba20 (137 B)
void __cdecl AtexitDestroyGameModelInfoA() {
    g_GameModelInfoA.~CAppSystemGlobal();
}

// host.dll:0x2cbab0 (137 B)
void __cdecl AtexitDestroyGameModelInfoB() {
    g_GameModelInfoB.~CAppSystemGlobal();
}

// host.dll:0x2cc080 (137 B)
void __cdecl AtexitDestroySaveRestoreMgr() {
    g_SaveRestoreMgr.~CAppSystemGlobal();
}

// host.dll:0x2cbf10 (135 B)
void __cdecl AtexitDestroyVectorWithTail() {
    g_HostVectorWithTail.~CHostVectorWithTail();
}
