// src: RTTI (.?AVCDAC_GM_Streetfight@@ in server.dll:0x2183a0, 166 B)
//      imp tier0.dll!g_pMemAlloc
//      server.dll:0x1dd410 (subobject dtor at +0x30)
// Canonical Source 2 CDAC_GM_Streetfight scalar deleting dtor (size 0xb0).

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
struct CGMUtlMemory {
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

    ~CGMUtlMemory() { Purge(); }
};

template <typename T>
struct CGMUtlVector {
    int32_t m_Size;            // +0x00
    uint32_t m_nAlign04;       // +0x04
    CGMUtlMemory<T> m_Memory;  // +0x08

    ~CGMUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CGMUtlVector<int32_t>) == 0x18, "CGMUtlVector size");

struct CGMSubObject {
    uint8_t m_aData[0x68]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at server.dll:0x1dd410
    ~CGMSubObject(); // src: server.dll:0x1dd410
};

class CDACGameMode {
public:
    virtual ~CDACGameMode() {}
};

class CDAC_GM_Base : public CDACGameMode {
public:
    uint8_t m_aState08[0x10];       // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque base game mode fields
    CGMUtlVector<int32_t> m_vec18;  // +0x18
    CGMSubObject m_Sub30;           // +0x30
};
static_assert(sizeof(CDAC_GM_Base) == 0x98, "CDAC_GM_Base size");

class CDAC_GM_Streetfight : public CDAC_GM_Base {
public:
    uint8_t m_aStreetfight98[0x18]; // +0x98..+0xb0 // RULE-EXCEPTION: filler-member, opaque derived scalar fields

    CDAC_GM_Streetfight();
    ~CDAC_GM_Streetfight() override = default;
};
static_assert(sizeof(CDAC_GM_Streetfight) == 0xb0, "CDAC_GM_Streetfight size");

// Emit implicit scalar deleting dtor (server.dll:0x2183a0, 166 B)
CDAC_GM_Streetfight::CDAC_GM_Streetfight() {}
