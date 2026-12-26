// src: RTTI (.?AVC_Team@@ in client.dll:0x8106a0, 320 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x7c4ba0 (C_BaseEntity::~C_BaseEntity)
//      client.dll:0xc32060 (memmove)
// Canonical Source 2 C_Team scalar deleting dtor (size 0x588).

#include <stddef.h>
#include <stdint.h>

extern "C" void* __cdecl memmove(void* dst, const void* src, size_t n); // src: client.dll:0xc32060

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
struct CClientUtlMemory {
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

    ~CClientUtlMemory() { Purge(); }
};

template <typename T>
struct CClientUtlVector {
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CClientUtlMemory<T> m_Memory;  // +0x08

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

    ~CClientUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVector<int32_t>) == 0x18, "CClientUtlVector size");

class C_BaseEntity {
public:
    virtual ~C_BaseEntity(); // src: client.dll:0x7c4ba0
    uint8_t m_aPrim08[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque entity prefix
};

class IPredictionCopyable {
public:
    virtual void Sub38() = 0;
};

class IParticlePropertyOuter {
public:
    virtual void Sub40() = 0;
};

class C_Team : public C_BaseEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint8_t m_aTeam48[0x490];           // +0x48..+0x4d8 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CClientUtlVector<int32_t> m_vec4d8; // +0x4d8
    uint8_t m_aTail4f0[0x98];           // +0x4f0..+0x588 // RULE-EXCEPTION: filler-member, opaque scalar tail

    static CClientUtlVector<C_Team*> g_Teams; // src: client.dll:0x115abd8

    C_Team();
    void Sub38() override {}
    void Sub40() override {}
    ~C_Team() override {
        g_Teams.FindAndRemove(this);
    }
};
static_assert(offsetof(C_Team, m_vec4d8) == 0x4d8, "m_vec4d8");
static_assert(sizeof(C_Team) == 0x588, "C_Team size");

// Emit scalar deleting dtor (client.dll:0x8106a0, 320 B)
C_Team::C_Team() {}
