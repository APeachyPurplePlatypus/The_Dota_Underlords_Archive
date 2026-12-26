// src: RTTI (.?AVCDAC_Ability_Tombstone_Raise_Zombies@@, .?AVCDAC_Ability_TemplarAssassin_Meld@@,
//            .?AVCDAC_Item_ManaSponge@@, .?AVCDAC_Item_Black_King_BarOLD@@,
//            .?AVCDACPlayerLinkableComponent@@, .?AVCPointHintUi@@ in server.dll)
// src: str ("CDACPlayerLinkableComponent::~CDACPlayerLinkableComponent", "m_vecParentPlayerSlots.IsEmpty()")
// src: imp (tier0.dll!g_pMemAlloc, tier0.dll!AssertMsg_ConditionFailed)
// Targets:
//   server.dll:0x17ebd0 (310 B) CDAC_Ability_Tombstone_Raise_Zombies::`scalar deleting destructor'
//   server.dll:0x17f270 (310 B) CDAC_Ability_TemplarAssassin_Meld::`scalar deleting destructor'
//   server.dll:0x2546a0 (296 B) CDAC_Item_ManaSponge::`scalar deleting destructor'
//   server.dll:0x255a30 (296 B) CDAC_Item_Black_King_BarOLD::`scalar deleting destructor'
//   server.dll:0x325f90 (297 B) CDACPlayerLinkableComponent::`scalar deleting destructor'
//   server.dll:0x0a0750 (298 B) CPointHintUi::`scalar deleting destructor'

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "source2/tier1/utlvector.h"

struct AssertInfo_t {
    const void* m_pAnchor;
};

extern "C" __declspec(dllimport) bool __cdecl AssertMsg_ConditionFailed(
    const AssertInfo_t* pInfo, const char* pszFmt, const char* pszFunc, const char* pszExpr);

extern int g_AssertAnchor;

// ---------------------------------------------------------------------------
// Intrusive doubly-linked list node used by CDAC_Ability_* subclasses
// (server.dll:0x17ec5f, 0x17f2f8)
// ---------------------------------------------------------------------------
struct AbilityLinkNode_t;

struct AbilityLinkNode_t;

struct AbilityLinkList_t {
    uint64_t m_nVTableOrPad;      // +0x00
    AbilityLinkNode_t* m_pHead;   // +0x08
};

struct AbilityLinkNode_t {
    AbilityLinkNode_t* m_pNext;     // +0x00
    AbilityLinkNode_t* m_pPrev;     // +0x08
    AbilityLinkList_t* m_pList;     // +0x10

    ~AbilityLinkNode_t() {
        if (m_pList) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pList->m_pHead == this) {
                m_pList->m_pHead = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = nullptr;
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
    uint64_t m_nWords[5]; // 0x28 bytes
    ~AbilityMember28_t();
};

struct AbilityMember38_t {
    uint64_t m_nWords[7]; // 0x38 bytes
    ~AbilityMember38_t();
};

class CDACAbilityBase {
public:
    virtual ~CDACAbilityBase();
    uint64_t m_nBaseFields[145]; // +0x08..+0x490
};
static_assert(sizeof(CDACAbilityBase) == 0x490, "CDACAbilityBase size");

class CDAC_Ability : public CDACAbilityBase {
public:
    virtual ~CDAC_Ability() override {}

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
    CUtlVector<int> m_vecZombies;    // +0x538..+0x550
};
static_assert(offsetof(CDAC_Ability_Tombstone_Raise_Zombies, m_vecZombies) == 0x538, "m_vecZombies");
static_assert(sizeof(CDAC_Ability_Tombstone_Raise_Zombies) == 0x550, "Tombstone size");

CDAC_Ability_Tombstone_Raise_Zombies::CDAC_Ability_Tombstone_Raise_Zombies() {}

// server.dll:0x17f270 (310 B)
class CDAC_Ability_TemplarAssassin_Meld : public CDAC_Ability {
public:
    CDAC_Ability_TemplarAssassin_Meld();
    CUtlVector<int> m_vecTargets;    // +0x538..+0x550
    uint64_t m_nTail550;             // +0x550..+0x558
};
static_assert(offsetof(CDAC_Ability_TemplarAssassin_Meld, m_vecTargets) == 0x538, "m_vecTargets");
static_assert(sizeof(CDAC_Ability_TemplarAssassin_Meld) == 0x558, "Meld size");

CDAC_Ability_TemplarAssassin_Meld::CDAC_Ability_TemplarAssassin_Meld() {}

// ---------------------------------------------------------------------------
// CDAC_Item_* subclasses (server.dll:0x2546a0, 0x255a30)
// ---------------------------------------------------------------------------
class CDACItemBase {
public:
    virtual ~CDACItemBase();
    uint64_t m_nBaseFields[174]; // +0x08..+0x578
};
static_assert(sizeof(CDACItemBase) == 0x578, "CDACItemBase size");

// server.dll:0x2546a0 (296 B)
class CDAC_Item_ManaSponge : public CDACItemBase {
public:
    CDAC_Item_ManaSponge();
    CUtlVector<int> m_vecA; // +0x578..+0x590
    CUtlVector<int> m_vecB; // +0x590..+0x5a8
};
static_assert(offsetof(CDAC_Item_ManaSponge, m_vecA) == 0x578, "m_vecA");
static_assert(offsetof(CDAC_Item_ManaSponge, m_vecB) == 0x590, "m_vecB");
static_assert(sizeof(CDAC_Item_ManaSponge) == 0x5a8, "ManaSponge size");

CDAC_Item_ManaSponge::CDAC_Item_ManaSponge() {}

// server.dll:0x255a30 (296 B)
class CDAC_Item_Black_King_BarOLD : public CDACItemBase {
public:
    CDAC_Item_Black_King_BarOLD();
    CUtlVector<int> m_vecA; // +0x578..+0x590
    CUtlVector<int> m_vecB; // +0x590..+0x5a8
    uint64_t m_nTail5a8;    // +0x5a8..+0x5b0
};
static_assert(sizeof(CDAC_Item_Black_King_BarOLD) == 0x5b0, "BKBOLD size");

CDAC_Item_Black_King_BarOLD::CDAC_Item_Black_King_BarOLD() {}

// ---------------------------------------------------------------------------
// CDACPlayerLinkableComponent (server.dll:0x325f90, 297 B)
// ---------------------------------------------------------------------------
struct CDACPlayerLinkComponentTail {
    uint64_t m_nWords[11]; // 0x58 bytes (+0x38..+0x90)
    ~CDACPlayerLinkComponentTail();
};

class CDACPlayerLinkableComponent {
public:
    virtual ~CDACPlayerLinkableComponent() {
        if (!m_vecParentPlayerSlots.IsEmpty()) {
            static const AssertInfo_t s_info = { &g_AssertAnchor };
            if (AssertMsg_ConditionFailed(
                    &s_info,
                    "Assertion Failed in function %s():\n%s",
                    "CDACPlayerLinkableComponent::~CDACPlayerLinkableComponent",
                    "m_vecParentPlayerSlots.IsEmpty()")) {
                __debugbreak();
            }
        }
    }

    CUtlVector<int> m_vecParentPlayerSlots; // +0x08..+0x20
};

class CDACPlayerLinkableComponentOwner : public CDACPlayerLinkableComponent {
public:
    CDACPlayerLinkableComponentOwner();
    CUtlVector<int> m_vecChildPlayerSlots;  // +0x20..+0x38
    CDACPlayerLinkComponentTail m_tail;     // +0x38..+0x90
};
static_assert(offsetof(CDACPlayerLinkableComponentOwner, m_vecParentPlayerSlots) == 0x08, "m_vecParentPlayerSlots");
static_assert(offsetof(CDACPlayerLinkableComponentOwner, m_vecChildPlayerSlots) == 0x20, "m_vecChildPlayerSlots");
static_assert(offsetof(CDACPlayerLinkableComponentOwner, m_tail) == 0x38, "m_tail");
static_assert(sizeof(CDACPlayerLinkableComponentOwner) == 0x90, "CDACPlayerLinkableComponentOwner size");

CDACPlayerLinkableComponentOwner::CDACPlayerLinkableComponentOwner() {}

// ---------------------------------------------------------------------------
// CPointHintUi (server.dll:0x0a0750, 298 B)
// ---------------------------------------------------------------------------
class IPointHintUiAutoList {
public:
    virtual void OnHintUiEvent();
    ~IPointHintUiAutoList();
};

extern CUtlVector<IPointHintUiAutoList*> g_vecPointHintUis;

IPointHintUiAutoList::~IPointHintUiAutoList() {
    g_vecPointHintUis.FindAndFastRemove(this);
}

class CPointHintUiBase {
public:
    virtual ~CPointHintUiBase();
    uint64_t m_nBaseFields[258]; // +0x08..+0x818
};
static_assert(sizeof(CPointHintUiBase) == 0x818, "CPointHintUiBase size");

class CPointClientUIWorldPanel : public CPointHintUiBase {
public:
    virtual ~CPointClientUIWorldPanel() override {}
    CUtlVector<int> m_vecItems;         // +0x818..+0x830
};

class CPointHintUi : public CPointClientUIWorldPanel {
public:
    CPointHintUi();
    uint64_t m_nReserved830[2];         // +0x830..+0x840
    IPointHintUiAutoList m_listener;    // +0x840..+0x848
};
static_assert(offsetof(CPointHintUi, m_vecItems) == 0x818, "m_vecItems");
static_assert(offsetof(CPointHintUi, m_listener) == 0x840, "m_listener");
static_assert(sizeof(CPointHintUi) == 0x848, "CPointHintUi size");

CPointHintUi::CPointHintUi() {}
