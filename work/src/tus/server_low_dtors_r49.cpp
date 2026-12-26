// src: RTTI (.?AVCDAC_Ability_Tombstone_Raise_Zombies@@, .?AVCDAC_Ability_TemplarAssassin_Meld@@ in server.dll)
// src: imp (tier0.dll!g_pMemAlloc)
// Targets:
//   server.dll:0x17ebd0 (310 B) CDAC_Ability_Tombstone_Raise_Zombies::`scalar deleting destructor'
//   server.dll:0x17f270 (310 B) CDAC_Ability_TemplarAssassin_Meld::`scalar deleting destructor'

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

struct AbilityLinkNode_t;

struct AbilityLinkList_t {
    void* m_pTail;
    AbilityLinkNode_t* m_pHead;
};

struct AbilityLinkNode_t {
    AbilityLinkNode_t* m_pNext;
    AbilityLinkNode_t* m_pPrev;
    AbilityLinkList_t* m_pList;

    ~AbilityLinkNode_t() {
        if (m_pList) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pList->m_pHead == this) {
                AbilityLinkNode_t* pNext = m_pNext;
                m_pList->m_pHead = pNext;
                if (pNext) {
                    pNext->m_pPrev = nullptr;
                }
            }
            m_pPrev = nullptr;
            m_pNext = nullptr;
            m_pList = nullptr;
        }
    }
};
static_assert(sizeof(AbilityLinkNode_t) == 0x18, "AbilityLinkNode_t size");

struct AbilityMember28_t {
    int32_t m_Size;
    void* m_pMemory;
    uint64_t m_aData[3];
    ~AbilityMember28_t();
};

struct AbilityMember38_t {
    int32_t m_Size;
    void* m_pMemory;
    uint64_t m_aData[5];
    ~AbilityMember38_t();
};

class CDACAbilityBase {
public:
    virtual ~CDACAbilityBase();
    uint64_t m_aBase[0x488 / 8];
};
static_assert(sizeof(CDACAbilityBase) == 0x490, "CDACAbilityBase size");

class CDAC_Ability : public CDACAbilityBase {
public:
    virtual ~CDAC_Ability() {}

    AbilityMember28_t m_member490;   // +0x490..+0x4b8
    AbilityMember28_t m_member4b8;   // +0x4b8..+0x4e0
    AbilityMember38_t m_member4e0;   // +0x4e0..+0x518
    AbilityLinkNode_t m_linkNode;    // +0x518..+0x530
    uint64_t m_nReserved530;         // +0x530..+0x538
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

// server.dll:0x17ebd0 (310 B)
class CDAC_Ability_Tombstone_Raise_Zombies : public CDAC_Ability {
public:
    CDAC_Ability_Tombstone_Raise_Zombies();
    CUtlVectorRaw m_vecZombies;      // +0x538..+0x550
};
static_assert(offsetof(CDAC_Ability_Tombstone_Raise_Zombies, m_vecZombies) == 0x538, "m_vecZombies");
static_assert(sizeof(CDAC_Ability_Tombstone_Raise_Zombies) == 0x550, "Tombstone size");

CDAC_Ability_Tombstone_Raise_Zombies::CDAC_Ability_Tombstone_Raise_Zombies() {}

// server.dll:0x17f270 (310 B)
class CDAC_Ability_TemplarAssassin_Meld : public CDAC_Ability {
public:
    CDAC_Ability_TemplarAssassin_Meld();
    CUtlVectorRaw m_vecTargets;      // +0x538..+0x550
    uint64_t m_nTail550;             // +0x550..+0x558
};
static_assert(offsetof(CDAC_Ability_TemplarAssassin_Meld, m_vecTargets) == 0x538, "m_vecTargets");
static_assert(sizeof(CDAC_Ability_TemplarAssassin_Meld) == 0x558, "Meld size");

CDAC_Ability_TemplarAssassin_Meld::CDAC_Ability_TemplarAssassin_Meld() {}
