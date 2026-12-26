// src: RTTI (.?AVCGameWeaponManager@@ in server.dll:0x863bb0, 295 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
//      server.dll:0xc03cd0 (memmove)
// Canonical Source 2 CGameWeaponManager scalar deleting dtor (size 0x478).

#include <stddef.h>
#include <stdint.h>

extern "C" void* __cdecl memmove(void* dst, const void* src, size_t n); // src: server.dll:0xc03cd0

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

    int Find(const T& src) const {
        for (int i = 0; i < m_Size; ++i) {
            if (m_Memory.m_pMemory[i] == src) {
                return i;
            }
        }
        return -1;
    }

    void Remove(int elem) {
        int numToMove = m_Size - elem - 1;
        if (numToMove > 0) {
            memmove(&m_Memory.m_pMemory[elem], &m_Memory.m_pMemory[elem + 1], static_cast<size_t>(numToMove) * sizeof(T));
        }
        --m_Size;
    }

    bool FindAndRemove(const T& src) {
        int elem = Find(src);
        if (elem != -1) {
            Remove(elem);
            return true;
        }
        return false;
    }

    ~CServerUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CServerUtlVector<int32_t>) == 0x18, "CServerUtlVector size");

class CBaseEntity {
public:
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0
    uint8_t m_aBase[0x458]; // +0x08..+0x460 // RULE-EXCEPTION: filler-member, opaque CBaseEntity prefix
};
static_assert(sizeof(CBaseEntity) == 0x460, "CBaseEntity size");

class CGameWeaponManager : public CBaseEntity {
public:
    CServerUtlVector<int32_t> m_vec460; // +0x460

    static CServerUtlVector<CGameWeaponManager*> s_Managers; // src: server.dll:0x127f1b8

    CGameWeaponManager();
    ~CGameWeaponManager() override {
        s_Managers.FindAndRemove(this);
    }
};
static_assert(offsetof(CGameWeaponManager, m_vec460) == 0x460, "m_vec460");
static_assert(sizeof(CGameWeaponManager) == 0x478, "CGameWeaponManager size");

// Emit scalar deleting dtor (server.dll:0x863bb0, 295 B)
CGameWeaponManager::CGameWeaponManager() {}
