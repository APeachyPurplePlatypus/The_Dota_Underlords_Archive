#pragma once
// src: RTTI (.?AVCSkeletonAnimationHistoryContext@@ in client.dll)
//      disasm (client.dll:0x0b9680, 0x323c80, 0x763380, 0x322330)
// Client CUtlVector copy-assignment, tagged-string copy, history append, and recursive ancestor collection
// (reads frozen tier1/utlvector.h 100% read-only; 0 filler arrays, 0 pad virtuals, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1_containers.h"

struct ClientOwnedUtlString_t : public CUtlString {
    ClientOwnedUtlString_t& operator=(const ClientOwnedUtlString_t& rhs); // src: client.dll:0xbf6490
};
static_assert(sizeof(ClientOwnedUtlString_t) == 0x08, "ClientOwnedUtlString_t size");

struct ClientTaggedStringEntry_t {
    int32_t m_nTypeId;
    int32_t m_nSubId;
    int32_t m_nFlags;
    ClientOwnedUtlString_t m_Name;
};
static_assert(offsetof(ClientTaggedStringEntry_t, m_Name) == 0x10,
              "ClientTaggedStringEntry_t::m_Name offset");
static_assert(sizeof(ClientTaggedStringEntry_t) == 0x18, "ClientTaggedStringEntry_t size");

class CClientInt32VectorOps : public CUtlVector<int32_t> {
public:
    void InsertRangeAt(int32_t nElem, int32_t nNum); // src: client.dll:0x0c39c0
    CClientInt32VectorOps& CopyAssign(const CClientInt32VectorOps& other); // src: client.dll:0x0b9680 (ch=3, 116 B)
};

class CClientTaggedStringVector : public CUtlVector<ClientTaggedStringEntry_t> {
public:
    void InsertEntriesAt(int32_t nElem, int32_t nNum); // src: client.dll:0x325020
    void CopyFromOther(const CClientTaggedStringVector& other); // src: client.dll:0x323c80 (ch=5, 231 B)
};

class CClientSkelAnimHistoryList {
public:
    virtual ~CClientSkelAnimHistoryList();
    void AddHistoryRecord(void* pRecord); // src: client.dll:0x763380 (ch=5, 228 B)

    CUtlVector<void*> m_HistoryEntries;
};
static_assert(offsetof(CClientSkelAnimHistoryList, m_HistoryEntries) == 0x08,
              "CClientSkelAnimHistoryList::m_HistoryEntries offset");

class CClientHierarchyChainNode {
public:
    virtual ~CClientHierarchyChainNode();
    void CollectAncestorChain(CUtlVector<CClientHierarchyChainNode*>& outChain); // src: client.dll:0x322330 (ch=4, 242 B)

    void* m_pNodeOwner;
    void* m_pFirstChild;
    CClientHierarchyChainNode* m_pParentNode;
};
static_assert(offsetof(CClientHierarchyChainNode, m_pParentNode) == 0x18,
              "CClientHierarchyChainNode::m_pParentNode offset");
