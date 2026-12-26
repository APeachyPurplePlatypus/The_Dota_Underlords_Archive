// src: RTTI (.?AVCDAC_Modifier_Beastmaster_WildAxes@@, .?AVCDAC_GM_Streetfight@@,
//            .?AVCDAC_GM_Turbo@@, .?AVCDACGameMode@@ in server.dll)
// src: imp (tier0.dll!g_pMemAlloc)
// Targets:
//   server.dll:0x1f8b60 (206 B) CDAC_Modifier_Beastmaster_WildAxes::`scalar deleting destructor'
//   server.dll:0x2183a0 (166 B) CDAC_GM_Streetfight::`scalar deleting destructor'
//   server.dll:0x1d7550 (166 B) CDAC_GM_Turbo::`scalar deleting destructor'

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

struct CUtlMemoryRaw {
    void* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    void Purge() {
        if ((m_nGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
    ~CUtlMemoryRaw() { Purge(); }
};

struct CUtlVectorRaw {
    int32_t m_Size;
    CUtlMemoryRaw m_Memory;
    ~CUtlVectorRaw() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

struct SubObj1dd410_t {
    uint64_t m_nWord0;
    uint64_t m_nWord1;
    uint64_t m_nWord2;
    uint64_t m_nWord3;
    uint64_t m_nWord4;
    uint64_t m_nWord5;
    uint64_t m_nWord6;
    uint64_t m_nWord7;
    uint64_t m_nWord8;
    uint64_t m_nWord9;
    ~SubObj1dd410_t();
};
static_assert(sizeof(SubObj1dd410_t) == 0x50, "SubObj1dd410_t size");

// ---------------------------------------------------------------------------
// CDAC_Modifier_Beastmaster_WildAxes (server.dll:0x1f8b60, 206 B)
// ---------------------------------------------------------------------------
class CDACModifierBase {
public:
    virtual ~CDACModifierBase();
    uint64_t m_aBase[0x880 / 8];
};
static_assert(sizeof(CDACModifierBase) == 0x888, "CDACModifierBase size");

class CDAC_Modifier_Beastmaster_WildAxes : public CDACModifierBase {
public:
    CDAC_Modifier_Beastmaster_WildAxes();
    CUtlVectorRaw m_vecHitUnits[2];  // +0x888..+0x8b8
    uint64_t m_nField8b8;            // +0x8b8..+0x8c0
    uint64_t m_nField8c0;            // +0x8c0..+0x8c8
    uint64_t m_nField8c8;            // +0x8c8..+0x8d0
};
static_assert(offsetof(CDAC_Modifier_Beastmaster_WildAxes, m_vecHitUnits) == 0x888, "m_vecHitUnits");
static_assert(sizeof(CDAC_Modifier_Beastmaster_WildAxes) == 0x8d0, "WildAxes size");

CDAC_Modifier_Beastmaster_WildAxes::CDAC_Modifier_Beastmaster_WildAxes() {}

// ---------------------------------------------------------------------------
// CDAC_GM_Streetfight (server.dll:0x2183a0, 166 B)
// CDAC_GM_Turbo (server.dll:0x1d7550, 166 B)
// ---------------------------------------------------------------------------
class CDACGameMode {
public:
    virtual ~CDACGameMode() {}
    uint64_t m_aBase[2];             // +0x08..+0x18
};
static_assert(sizeof(CDACGameMode) == 0x18, "CDACGameMode size");

class CDAC_GM_Streetfight : public CDACGameMode {
public:
    CDAC_GM_Streetfight();
    CUtlVectorRaw m_vec18;           // +0x18..+0x30
    SubObj1dd410_t m_sub30;          // +0x30..+0x80
    uint64_t m_nField80;             // +0x80..+0x88
    uint64_t m_nField88;             // +0x88..+0x90
    uint64_t m_nField90;             // +0x90..+0x98
    uint64_t m_nField98;             // +0x98..+0xa0
    uint64_t m_nFielda0;             // +0xa0..+0xa8
    uint64_t m_nFielda8;             // +0xa8..+0xb0
};
static_assert(offsetof(CDAC_GM_Streetfight, m_vec18) == 0x18, "Streetfight m_vec18");
static_assert(offsetof(CDAC_GM_Streetfight, m_sub30) == 0x30, "Streetfight m_sub30");
static_assert(sizeof(CDAC_GM_Streetfight) == 0xb0, "Streetfight size");

CDAC_GM_Streetfight::CDAC_GM_Streetfight() {}

class CDAC_GM_Turbo : public CDACGameMode {
public:
    CDAC_GM_Turbo();
    CUtlVectorRaw m_vec18;           // +0x18..+0x30
    SubObj1dd410_t m_sub30;          // +0x30..+0x80
    uint64_t m_nField80;             // +0x80..+0x88
    uint64_t m_nField88;             // +0x88..+0x90
    uint64_t m_nField90;             // +0x90..+0x98
};
static_assert(offsetof(CDAC_GM_Turbo, m_vec18) == 0x18, "Turbo m_vec18");
static_assert(offsetof(CDAC_GM_Turbo, m_sub30) == 0x30, "Turbo m_sub30");
static_assert(sizeof(CDAC_GM_Turbo) == 0x98, "Turbo size");

CDAC_GM_Turbo::CDAC_GM_Turbo() {}
