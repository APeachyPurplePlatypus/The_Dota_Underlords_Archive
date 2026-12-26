#pragma once
// src: RTTI (.?AVCPickledRadixTrie@@ in client.dll);
//      verified against client.dll:0xbc1520 (CPickledRadixTrie::MakeIterator, 68 B, exact-refs).
// Source 2 client pickled radix trie node and iterator declarations.

#include <stdint.h>

// src: client.dll:0xbc1520 (pointer difference divided by 6 via magic mul 0x2aaaaaaaaaaaaaab)
struct PickledRadixNode_t {
    uint16_t m_nFirstChild;
    uint16_t m_nNextSibling;
    uint16_t m_nData;
};
static_assert(sizeof(PickledRadixNode_t) == 6, "PickledRadixNode_t size");

class CPickledRadixTrie;

struct PickledRadixIterator_t {
    const CPickledRadixTrie* m_pTrie;
    int32_t m_nNodeIndex;
};

// src: RTTI (.?AVCPickledRadixTrie@@), client.dll:0xbc1520 (vtable slot 1 at +0x08)
class CPickledRadixTrie {
public:
    virtual ~CPickledRadixTrie() = 0;                            // slot 0 (+0x00)
    virtual const PickledRadixNode_t* GetNodeBase() const = 0;   // slot 1 (+0x08)

    PickledRadixIterator_t MakeIterator(const PickledRadixNode_t* pNode) const;
};

#include "tier1/utlvector.h"
#include "tier1/utlstringbuilder.h"

// src: guess - node metadata names and types inferred. client.dll:0xbb9a40
// reads the edge text at +8, 0xbb9a60 and 0xbb9a20 read child count and
// indices at +0x28 and +0x30. 0xbb9ed0 destroys nodes in 64-byte steps.
struct UtlRadixNode_t {
    int m_nParent;
    float m_flScore;
    CUtlStringBuilder m_sEdge;
    int m_nData;
    CUtlVector<int> m_Children;
};
static_assert(sizeof(UtlRadixNode_t) == 64, "UtlRadixNode_t size");

static_assert(offsetof(UtlRadixNode_t, m_sEdge) == 8, "edge text");
static_assert(offsetof(UtlRadixNode_t, m_Children) == 0x28, "child indices");

class CUtlRadixTrie;
struct UtlRadixIterator_t {
    const CUtlRadixTrie* m_pTrie;
    int32_t m_nNodeIndex;
};

// src: RTTI CUtlRadixTrie, slot names inferred from client.dll accessors.
class CUtlRadixTrie {
public:
    virtual ~CUtlRadixTrie();
    virtual const UtlRadixNode_t* GetNodeBase() const;
    virtual const UtlRadixNode_t* GetChild(const UtlRadixNode_t*, int) const;
    virtual int GetChildCount(const UtlRadixNode_t*) const;
    virtual const char* GetEdgeText(const UtlRadixNode_t*) const;
    virtual UtlRadixIterator_t MakeIterator(const UtlRadixNode_t* pNode) const;
};
