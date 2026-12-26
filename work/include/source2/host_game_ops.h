#pragma once
// src: host.dll:0x1c1d60 (CInitializeUtils::InitDefaultMember, 25B),
//      host.dll:0x1c1d80 (CInitializeUtils::ResolveMember, 51B),
//      host.dll:0x1c3800..0x1c38f3 (CDACGameManager::AddChangeHandler, 243B, 5 chunks),
//      host.dll:0x1c3900..0x1c39c0 (CDACGameManager::RemoveUnderlordBuild, 192B, 3 chunks),
//      host.dll:0x1e57c0..0x1e58be (CDebugDrawQueueMgr::AddCallback, 254B, 5 chunks)
// Reconstructed Source 2 header: host_game_ops.h (standalone host game utilities header).

#include <stddef.h>
#include <stdint.h>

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

class CDACGameManager {
public:
    uint8_t m_OpaqueHead[0x28]; // RULE-EXCEPTION: filler-member, opaque prefix before m_BuildTree at +0x28
    CDACBuildRBTree m_BuildTree; // +0x28

    void AddChangeHandler(void* pHandler);   // src: host.dll:0x1c3800 (243B, 5 chunks)
    void RemoveUnderlordBuild(void* pBuild); // src: host.dll:0x1c3900 (192B, 3 chunks)
};
static_assert(offsetof(CDACGameManager, m_BuildTree) == 0x28, "CDACGameManager::m_BuildTree");
