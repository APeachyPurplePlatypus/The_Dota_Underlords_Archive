// src: RTTI (.?AVC_PointClientUIHUD@@ in client.dll:0x07cf90, 206 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x0746d0 (base dtor), 0x087910 (subobject +0x860), 0x077a80 (subobject +0x730)
// Canonical Source 2 C_PointClientUIHUD scalar deleting dtor (size 0x8e0).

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
    int32_t m_Size;                  // +0x00
    uint32_t m_nAlign04;             // +0x04
    CClientUtlMemory<T> m_Memory;    // +0x08

    ~CClientUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CClientUtlVector<int32_t>) == 0x18, "CClientUtlVector size");

struct CHudSub730 {
    uint8_t m_aData[0x130]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at client.dll:0x077a80
    ~CHudSub730(); // src: client.dll:0x077a80
};

struct CHudSub860 {
    uint8_t m_aData[0x68]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at client.dll:0x087910
    ~CHudSub860(); // src: client.dll:0x087910
};

class C_PointClientUIHUDBase {
public:
    virtual ~C_PointClientUIHUDBase(); // src: client.dll:0x0746d0
    uint8_t m_aBase[0x728]; // +0x08..+0x730 // RULE-EXCEPTION: filler-member, opaque base entity prefix before +0x730
};
static_assert(sizeof(C_PointClientUIHUDBase) == 0x730, "C_PointClientUIHUDBase size");

class C_PointClientUIHUD : public C_PointClientUIHUDBase {
public:
    CHudSub730 m_Sub730;                  // +0x730
    CHudSub860 m_Sub860;                  // +0x860
    CClientUtlVector<int32_t> m_vec8C8;   // +0x8c8

    C_PointClientUIHUD();
    ~C_PointClientUIHUD() override = default;
};
static_assert(offsetof(C_PointClientUIHUD, m_Sub730) == 0x730, "m_Sub730");
static_assert(offsetof(C_PointClientUIHUD, m_Sub860) == 0x860, "m_Sub860");
static_assert(offsetof(C_PointClientUIHUD, m_vec8C8) == 0x8c8, "m_vec8C8");
static_assert(sizeof(C_PointClientUIHUD) == 0x8e0, "C_PointClientUIHUD size");

// Emit implicit scalar deleting dtor (client.dll:0x07cf90, 206 B)
C_PointClientUIHUD::C_PointClientUIHUD() {}
