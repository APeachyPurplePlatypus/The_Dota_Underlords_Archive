#pragma once
// src: host.dll:0x1c1d60 (CInitializeUtils::InitDefaultMember, 25B),
//      host.dll:0x1c1d80 (CInitializeUtils::ResolveMember, 51B),
//      host.dll:0x1c3800..0x1c38f3 (CDACGameManager::AddChangeHandler, 243B, 5 chunks),
//      host.dll:0x1c3900..0x1c39c0 (CDACGameManager::RemoveUnderlordBuild, 192B, 3 chunks),
//      host.dll:0x1e57c0..0x1e58be (CDebugDrawQueueMgr::AddCallback, 254B, 5 chunks)
// Reconstructed Source 2 header: host_game_ops.h (standalone host game utilities header).

#include <stddef.h>
#include <stdint.h>

#include "dac_game_manager.h"
#include "tier1/utlvector.h"

struct InitUtilsKey_t {
    uint32_t m_nHash;      // +0x00
    uint32_t m_nPad04;     // +0x04
    const char* m_pszName; // +0x08
};
static_assert(sizeof(InitUtilsKey_t) == 0x10, "InitUtilsKey_t size");

void* LookupKV3MemberHost(void* pTable, const InitUtilsKey_t* pKey, bool bCreate); // src: host.dll:0x280ef0

class CInitializeUtils {
public:
    CInitializeUtils(const char* pszTableName, void* pKV, uint64_t nInvalidID)
        : m_pResolvedMember(nullptr), m_nID(nInvalidID) {
        m_pReserved08 = const_cast<char*>(pszTableName);
        m_pKV3Table = pKV;
    }

    virtual const char* Slot0();
    virtual const char* Slot1();
    virtual void* GetDefaultMember() { return m_pReserved08; } // +0x10 (slot 2), src: host.dll:0x1c1dc0 (5B)
    virtual void SetID(uint64_t nID) { m_nID = nID; }          // +0x18 (slot 3), src: host.dll:0x1c1dd0 (5B)

    void* m_pReserved08;     // +0x08
    void* m_pKV3Table;       // +0x10
    void* m_pResolvedMember; // +0x18
    uint64_t m_nID;          // +0x20

    void InitDefaultMember();                      // src: host.dll:0x1c1d60 (25B)
    void ResolveMember(const InitUtilsKey_t& key); // src: host.dll:0x1c1d80 (51B)
};
static_assert(offsetof(CInitializeUtils, m_pKV3Table) == 0x10, "CInitializeUtils::m_pKV3Table");
static_assert(offsetof(CInitializeUtils, m_pResolvedMember) == 0x18, "CInitializeUtils::m_pResolvedMember");
static_assert(offsetof(CInitializeUtils, m_nID) == 0x20, "CInitializeUtils::m_nID");

struct DebugDrawCallbackEntry_t {
    void* m_pObject;   // +0x00
    void* m_pCallback; // +0x08

    DebugDrawCallbackEntry_t() : m_pObject(nullptr), m_pCallback(nullptr) {}
    DebugDrawCallbackEntry_t(const DebugDrawCallbackEntry_t& other) : m_pObject(nullptr), m_pCallback(nullptr) {
        m_pCallback = other.m_pCallback;
        m_pObject = other.m_pObject;
    }
};
static_assert(sizeof(DebugDrawCallbackEntry_t) == 0x10, "DebugDrawCallbackEntry_t size");

class CDebugDrawQueueMgr {
public:
    uint8_t m_OpaqueHead[0x28]; // RULE-EXCEPTION: filler-member, opaque prefix before m_vecCallbacks at +0x28
    CUtlVector<DebugDrawCallbackEntry_t> m_vecCallbacks; // +0x28..+0x40

    void AddCallback(const DebugDrawCallbackEntry_t& cb); // src: host.dll:0x1e57c0 (254B, 5 chunks)
};
static_assert(offsetof(CDebugDrawQueueMgr, m_vecCallbacks) == 0x28, "CDebugDrawQueueMgr::m_vecCallbacks");

struct DACBuildRBTreeNode_t {
    uint16_t m_Left;   // +0x00
    uint16_t m_Right;  // +0x02
    uint16_t m_Parent; // +0x04
    uint16_t m_Tag;    // +0x06
    void* m_Data;      // +0x08
};
static_assert(sizeof(DACBuildRBTreeNode_t) == 0x10, "DACBuildRBTreeNode_t size");

typedef bool (*FnDACBuildLess_t)(void* const&, void* const&);

class CDACBuildRBTree {
public:
    FnDACBuildLess_t m_LessFunc;         // +0x00
    DACBuildRBTreeNode_t* m_pMemory;     // +0x08
    int32_t m_nAllocationCount;          // +0x10
    int32_t m_nGrowSize;                 // +0x14
    uint16_t m_Root;                     // +0x18
    uint16_t m_NumElements;              // +0x1a
    uint16_t m_FirstFree;                // +0x1c
    uint16_t m_LastAlloc;                // +0x1e
    DACBuildRBTreeNode_t* m_pElements;   // +0x20

    void Unlink(uint16_t elem); // src: host.dll:0x1dc540
    uint16_t NewNode(void* const* pVal); // src: host.dll:0x1dc6a0
    void InsertRebalance(uint16_t elem); // src: host.dll:0x1dc790

    static uint16_t InvalidIndex() { return 0xFFFFu; }
    uint16_t LeftChild(uint16_t i) const { return (i != InvalidIndex()) ? m_pMemory[i].m_Left : InvalidIndex(); }
    uint16_t RightChild(uint16_t i) const { return (i != InvalidIndex()) ? m_pMemory[i].m_Right : InvalidIndex(); }
    uint16_t Parent(uint16_t i) const { return (i != InvalidIndex()) ? m_pMemory[i].m_Parent : InvalidIndex(); }
    bool IsRightChild(uint16_t i) const { return RightChild(Parent(i)) == i; }
    bool IsValidIndex(uint16_t i) const {
        if (static_cast<int64_t>(i) >= m_nAllocationCount)
            return false;
        if (i > m_LastAlloc)
            return false;
        return m_pMemory[i].m_Left != i;
    }
    uint16_t FirstInorder() const {
        uint16_t i = m_Root;
        while (LeftChild(i) != InvalidIndex())
            i = LeftChild(i);
        return i;
    }
    uint16_t NextInorder(uint16_t i) const {
        if (!IsValidIndex(i))
            return InvalidIndex();
        if (RightChild(i) != InvalidIndex()) {
            i = RightChild(i);
            while (LeftChild(i) != InvalidIndex())
                i = LeftChild(i);
            return i;
        }
        uint16_t parent = Parent(i);
        while (IsRightChild(i)) {
            i = parent;
            if (i == InvalidIndex())
                break;
            parent = Parent(i);
        }
        return parent;
    }
    void*& Element(uint16_t i) { return m_pMemory[i].m_Data; }

    void LinkToParent(uint16_t i, uint16_t parent, bool isLeft) {
        DACBuildRBTreeNode_t& elem = m_pMemory[i];
        elem.m_Parent = parent;
        elem.m_Left = elem.m_Right = InvalidIndex();
        elem.m_Tag = 0;
        if (parent != InvalidIndex()) {
            if (isLeft) {
                m_pMemory[parent].m_Left = i;
            } else {
                m_pMemory[parent].m_Right = i;
            }
        } else {
            m_Root = i;
        }
    }

    void Insert(void* const& insert) {
        uint16_t parent = InvalidIndex();
        bool leftchild = false;
        uint16_t current = m_Root;
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(insert, m_pMemory[current].m_Data)) {
                leftchild = true;
                current = LeftChild(current);
            } else {
                leftchild = false;
                current = RightChild(current);
            }
        }
        uint16_t newNode = NewNode(&insert);
        LinkToParent(newNode, parent, leftchild);
        InsertRebalance(newNode);
        ++m_NumElements;
    }

    uint16_t Find(void* const& search) const {
        uint16_t current = m_Root;
        while (current != InvalidIndex()) {
            if (m_LessFunc(search, m_pMemory[current].m_Data)) {
                current = LeftChild(current);
            } else if (m_LessFunc(m_pMemory[current].m_Data, search)) {
                current = RightChild(current);
            } else {
                break;
            }
        }
        return current;
    }

    void RemoveAt(uint16_t i) {
        if (i != InvalidIndex()) {
            Unlink(i);
            m_pMemory[i].m_Left = i;
            m_pMemory[i].m_Right = m_FirstFree;
            m_FirstFree = i;
            --m_NumElements;
        }
    }

    void Remove(void* const& search) {
        uint16_t i = Find(search);
        if (i != InvalidIndex()) {
            RemoveAt(i);
        }
    }
};
static_assert(offsetof(CDACBuildRBTree, m_Root) == 0x18, "CDACBuildRBTree::m_Root");
static_assert(offsetof(CDACBuildRBTree, m_NumElements) == 0x1a, "CDACBuildRBTree::m_NumElements");
static_assert(offsetof(CDACBuildRBTree, m_FirstFree) == 0x1c, "CDACBuildRBTree::m_FirstFree");

// The definition tables, one handle per scripts/*.vdacdefs file. src: CDACGameManager::Init (host.dll:0x1c2100) fills them.
// guess: names of the key classes, of the template parameters and of CDACResourceBinding.
struct DACPuzzleDef;
class DACAbilityID_t;
class DACNoID_t;
class DACPuzzleID_t;
class DACSynergyID_t;
class DACWaveID_t;
class DACUnitID_t;
class DACStreetfightID_t;
class DACUnderlordBuildID_t;
class DACBotID_t;
class DACBotDifficultyID_t;
class DACBotPersonalityID_t;
template <class T, class TKey>
class CDACBalanceCollection; // dac_balance_collection.h
template <class T>
class CWeakHandle; // resource_strong_handle.h

template <class T, class TKey>
struct CDACResourceBinding {
    CDACBalanceCollection<T, TKey>* m_pData;
};

// Cached active-definition pointer table (13 pointers = 0x68 B); dtor host.dll:0x1bdf70; guess: name
struct DACGameDefsCache_t {
    CUtlVector<const DAC_AbilityData_t*>* m_pAbilities;
    CUtlVector<const DACItemDef*>* m_pItems;
    CUtlVector<const DAC_ModifierData_t*>* m_pModifiers;
    CUtlVector<const DACPuzzleDef*>* m_pPuzzles;
    CUtlVector<const DAC_SynergyData_t*>* m_pSynergies;
    CUtlVector<const DACTutorialDef_State*>* m_pTutorialStates;
    CUtlVector<const DAC_WaveData_t*>* m_pWaves;
    CUtlVector<const DACUnitDef*>* m_pUnits;
    CUtlVector<const CDACStreetfightDef*>* m_pStreetfights;
    CUtlVector<const UnderlordBuild_t*>* m_pUnderlordBuilds;
    CUtlVector<const DAC_BotData_t*>* m_pBots;
    CUtlVector<const DAC_BotDifficulty_t*>* m_pBotDifficulties;
    CUtlVector<const DAC_BotPersonality_t*>* m_pBotPersonalities;

    DACGameDefsCache_t()
        : m_pAbilities(nullptr), m_pItems(nullptr), m_pModifiers(nullptr), m_pPuzzles(nullptr),
          m_pSynergies(nullptr), m_pTutorialStates(nullptr), m_pWaves(nullptr), m_pUnits(nullptr),
          m_pStreetfights(nullptr), m_pUnderlordBuilds(nullptr), m_pBots(nullptr),
          m_pBotDifficulties(nullptr), m_pBotPersonalities(nullptr) {}
    ~DACGameDefsCache_t(); // src: host.dll:0x1bdf70
};
static_assert(sizeof(DACGameDefsCache_t) == 0x68, "DACGameDefsCache_t size");

// Handler notified when a definition set becomes active (stored in CDACGameManager::m_BuildTree); guess: name
struct IDACDefChangeHandler {
    virtual void OnDefinitionSetActivated(const int32_t& eDefSet) = 0;
};

class CDACGameManager : public IDACGameManager {
public:
    CUtlVector<void*> m_vecRegisteredSystems; // +0x08
    int32_t m_nConnectCount;                  // +0x20
    CDACBuildRBTree m_BuildTree;              // +0x28
    int32_t m_nServerDefinitionSet;           // +0x50
    int32_t m_nClientDefinitionSet;           // +0x54
    bool m_bServerActive;                     // +0x58
    bool m_bHasActiveDefinitionSet;           // +0x59 (src: host.dll:0x1c4ac2; guess: name)
    void* m_pResourceTypeManager;             // +0x60
    void* m_pCachedLists;                     // +0x68
    CDACResourceBinding<DAC_AbilityData_t, DACAbilityID_t>* m_hAbilities; // +0x70
    CDACResourceBinding<DACItemDef, DACAbilityID_t>* m_hItems; // +0x78
    CDACResourceBinding<DAC_ModifierData_t, DACNoID_t>* m_hModifiers; // +0x80
    CDACResourceBinding<DACPuzzleDef, DACPuzzleID_t>* m_hPuzzles; // +0x88
    CDACResourceBinding<DAC_SynergyData_t, DACSynergyID_t>* m_hSynergies; // +0x90
    CDACResourceBinding<DACTutorialDef_State, DACNoID_t>* m_hTutorialStates; // +0x98
    CDACResourceBinding<DAC_WaveData_t, DACWaveID_t>* m_hWaves; // +0xa0
    CDACResourceBinding<DACUnitDef, DACUnitID_t>* m_hUnits; // +0xa8
    CDACResourceBinding<CDACStreetfightDef, DACStreetfightID_t>* m_hStreetfights; // +0xb0
    CDACResourceBinding<UnderlordBuild_t, DACUnderlordBuildID_t>* m_hUnderlordBuilds; // +0xb8
    CDACResourceBinding<DAC_BotData_t, DACBotID_t>* m_hBots; // +0xc0
    CDACResourceBinding<DAC_BotDifficulty_t, DACBotDifficultyID_t>* m_hBotDifficulties; // +0xc8
    CDACResourceBinding<DAC_BotPersonality_t, DACBotPersonalityID_t>* m_hBotPersonalities; // +0xd0

    virtual const DAC_AbilityData_t* FindAbilityDefinitionByName(const char* pszName) override; // 0x1be6c0
    virtual const DACItemDef* FindItemDefinitionByName(const char* pszName) override; // 0x1bea30
    virtual const DAC_ModifierData_t* FindModifierDefinitionByName(const char* pszName) override; // 0x1bedb0
    virtual const void* FindPuzzleDefinitionByName(const char* pszName) override; // 0x1bf140
    virtual const DAC_SynergyData_t* FindSynergyDefinitionByName(const char* pszName) override; // 0x1bf4d0
    virtual const DACTutorialDef_State* FindTutorialStateByName(const char* pszName) override; // 0x1bf860
    virtual const DAC_WaveData_t* FindWaveDefinitionByName(const char* pszName) override; // 0x1bfbf0
    virtual const DACUnitDef* FindUnitDefinitionByName(const char* pszName) override; // 0x1bff80
    virtual const CDACStreetfightDef* FindStreetfightDefinitionByName(const char* pszName) override; // 0x1c0310
    virtual const UnderlordBuild_t* FindUnderlordBuildByName(const char* pszName) override; // 0x1c06a0
    virtual const DAC_BotData_t* FindBotDefinitionByName(const char* pszName) override; // 0x1c0a30
    virtual const DAC_BotDifficulty_t* FindBotDifficultyByName(const char* pszName) override; // 0x1c0dc0
    virtual const DAC_BotPersonality_t* FindBotPersonalityByName(const char* pszName) override; // 0x1c1150

    void AddChangeHandler(void* pHandler);   // src: host.dll:0x1c3800 (243B, 5 chunks)
    void RemoveUnderlordBuild(void* pBuild); // src: host.dll:0x1c3900 (192B, 3 chunks)
    void ActivateDefinitionSet(const int32_t* pDefSet, const char* pszReason); // src: host.dll:0x1c39c0; guess: name
    void HandleReload(const CWeakHandle<void>& hResource, void* pNewData);     // src: host.dll:0x1c49e0 (1,519 B)
};
static_assert(offsetof(CDACGameManager, m_BuildTree) == 0x28, "CDACGameManager::m_BuildTree");
static_assert(offsetof(CDACGameManager, m_bHasActiveDefinitionSet) == 0x59, "CDACGameManager::m_bHasActiveDefinitionSet");
static_assert(offsetof(CDACGameManager, m_hAbilities) == 0x70, "CDACGameManager::m_hAbilities");
static_assert(offsetof(CDACGameManager, m_hBotPersonalities) == 0xd0, "CDACGameManager::m_hBotPersonalities");
