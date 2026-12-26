// src: RTTI (.?AVCDAC_Ability_TemplarAssassin_Meld@@ in server.dll:0x17f270, 310 B)
//      imp tier0.dll!g_pMemAlloc
// Canonical Source 2 CDAC_Ability_TemplarAssassin_Meld scalar deleting dtor (size 0x558).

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
struct CAbilityUtlMemory {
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

    ~CAbilityUtlMemory() { Purge(); }
};

template <typename T>
struct CAbilityUtlVector {
    int32_t m_Size;                  // +0x00
    uint32_t m_nAlign04;             // +0x04
    CAbilityUtlMemory<T> m_Memory;   // +0x08

    ~CAbilityUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(CAbilityUtlVector<int32_t>) == 0x18, "CAbilityUtlVector size");

struct CAbilityLink;
struct CAbilityLinkList {
    void* m_pTail;
    CAbilityLink* m_pHead;
};
struct CAbilityLink {
    CAbilityLink* m_pNext;
    CAbilityLink* m_pPrev;
    CAbilityLinkList* m_pList;

    ~CAbilityLink() {
        if (m_pList) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pList->m_pHead == this) {
                CAbilityLink* pNext = m_pNext;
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
static_assert(sizeof(CAbilityLink) == 0x18, "CAbilityLink size");

struct CAbilitySubField40 {
    uint8_t m_aData[0x28]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at server.dll:0x1f3230
    ~CAbilitySubField40(); // src: server.dll:0x1f3230
};
struct CAbilitySubField56 {
    uint8_t m_aData[0x38]; // RULE-EXCEPTION: filler-member, opaque subobject dtor at server.dll:0x1f5220
    ~CAbilitySubField56(); // src: server.dll:0x1f5220
};

class CDAC_AbilityEntityBase {
public:
    virtual ~CDAC_AbilityEntityBase(); // src: server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
    uint8_t m_aBase[0x488]; // RULE-EXCEPTION: filler-member, opaque CBaseEntity/CDAC_Ability prefix before +0x490
};
static_assert(sizeof(CDAC_AbilityEntityBase) == 0x490, "CDAC_AbilityEntityBase size");

class CDAC_Ability : public CDAC_AbilityEntityBase {
public:
    ~CDAC_Ability() override {}
    CAbilitySubField40 m_Sub490;      // +0x490
    CAbilitySubField40 m_Sub4B8;      // +0x4b8
    CAbilitySubField56 m_Sub4E0;      // +0x4e0
    CAbilityLink m_IntrinsicBuffLink; // +0x518
    uint64_t m_nIntrinsicBuffTail;    // +0x530
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

class CDAC_Ability_TemplarAssassin_Meld : public CDAC_Ability {
public:
    CAbilityUtlVector<int32_t> m_vecSpecialValues; // +0x538
    uint64_t m_nReserved550;                       // +0x550

    CDAC_Ability_TemplarAssassin_Meld();
    ~CDAC_Ability_TemplarAssassin_Meld() override = default;
};
static_assert(offsetof(CDAC_Ability_TemplarAssassin_Meld, m_vecSpecialValues) == 0x538, "m_vecSpecialValues");
static_assert(sizeof(CDAC_Ability_TemplarAssassin_Meld) == 0x558, "CDAC_Ability_TemplarAssassin_Meld size");

// Emit implicit scalar deleting dtor (server.dll:0x17f270, 310 B)
CDAC_Ability_TemplarAssassin_Meld::CDAC_Ability_TemplarAssassin_Meld() {}
