// src: RTTI (.?AVCTeam@@ in server.dll:0x96b7b0, 296 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
// Canonical Source 2 CTeam scalar deleting dtor (size 0x508).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

template <typename T>
struct CServerUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CServerUtlMemory() { Purge(); }
};

template <typename T>
struct CServerUtlVector {
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CServerUtlMemory<T> m_Memory;  // +0x08

    ~CServerUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CServerUtlVector<int32_t>) == 0x18, "CServerUtlVector size");

class CTeamBase {
public:
    virtual ~CTeamBase(); // src: server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
    uint8_t m_aBase[0x438]; // +0x08..+0x440 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix before +0x440
};
static_assert(sizeof(CTeamBase) == 0x440, "CTeamBase size");

class CTeam : public CTeamBase {
public:
    CServerUtlVector<int32_t> m_vec440; // +0x440
    CServerUtlVector<int32_t> m_vec458; // +0x458
    uint8_t m_aTail470[0x98];           // +0x470..+0x508 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CTeam();
    ~CTeam() override = default;
};
static_assert(offsetof(CTeam, m_vec440) == 0x440, "m_vec440");
static_assert(offsetof(CTeam, m_vec458) == 0x458, "m_vec458");
static_assert(sizeof(CTeam) == 0x508, "CTeam size");

// Emit implicit scalar deleting dtor (server.dll:0x96b7b0, 296 B)
CTeam::CTeam() {}
