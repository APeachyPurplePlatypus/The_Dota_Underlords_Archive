#pragma once
// src: RTTI (.?AVCPickledRadixTrie@@ in client.dll);
//      verified against client.dll:0xbc1520 (CPickledRadixTrie::MakeIterator, 68 B, exact-refs).
// Source 2 client pickled radix trie node and iterator declarations.

#include <stdint.h>

#include "tier1/utlsortvector.h"
#include "tier1/utlstring.h"
#include "tier1/utlstringbuilder.h"
#include "tier1/utlvector.h"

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

// src: RTTI (.?AVCPickledRadixTrie@@), client.dll:0xbc08d0 (~CPickledRadixTrie),
//      0xbc0b80 (CreateTextInputSuggest constructs CPickledRadixTrie at +0x08, sizeof == 0x58),
//      0xbc1520 (MakeIterator, vtable slot 1 at +0x08).
class CPickledRadixTrie {
public:
    CPickledRadixTrie()
        : m_pNodeData(0), m_pStringData(0), m_nNodeCount(0), m_nStringSize(0) {}
    virtual ~CPickledRadixTrie();                                // slot 0 (+0x00)
    virtual const PickledRadixNode_t* GetNodeBase() const;       // slot 1 (+0x08)

    PickledRadixIterator_t MakeIterator(const PickledRadixNode_t* pNode) const;

    uint64_t m_pNodeData;           // +0x08 (guess: member name; freed by ~CPickledRadixTrie 0xbc08d0)
    uint64_t m_pStringData;         // +0x10 (guess: member name; freed by ~CPickledRadixTrie 0xbc08d0)
    CUtlVector<void*> m_vecNodes;   // +0x18..+0x2f (guess: member name)
    CUtlVector<void*> m_vecStrings; // +0x30..+0x47 (guess: member name)
    uint64_t m_nNodeCount;          // +0x48 (guess: member name)
    uint64_t m_nStringSize;         // +0x50 (guess: member name)
};
static_assert(sizeof(CPickledRadixTrie) == 0x58, "CPickledRadixTrie size");

// src: RTTI (.?AV?$CRadixTrieBase@UCPickledRadixTrieNode@@VCPickledRadixTrieNodeRef@@@@)
//      and client.dll:0xbc1034 (`[rbp+2] & 0x1ff` 9-bit score bitfield).
#pragma pack(push, 1)
struct CPickledRadixTrieNode {
    uint16_t m_nEdgeOffset;
    uint32_t m_nScore : 9;
    uint32_t m_nChildData : 23; // guess: packed child index / flags
};
#pragma pack(pop)
static_assert(sizeof(CPickledRadixTrieNode) == 6, "CPickledRadixTrieNode size");

// src: RTTI (.?AVCPickledRadixTrieNodeRef@@)
class CPickledRadixTrieNodeRef {
public:
    const CPickledRadixTrie* m_pTrie;
    int32_t m_nNodeIndex;
};
static_assert(sizeof(CPickledRadixTrieNodeRef) == 16, "CPickledRadixTrieNodeRef size");

// src: client.dll:0xbc0c30 (CRadixTrieBase::FindBestMatchingParentNode, 620 B, exact-refs);
//      RTTI (.?AV?$CRadixTrieBase@UCPickledRadixTrieNode@@VCPickledRadixTrieNodeRef@@@@,
//            .?AV?$CRadixTrieBase@VCUtlRadixTrieNode@@VCUtlRadixTrieNodeRef@@@@).
template <class TNode, class TRef>
class CRadixTrieBase {
public:
    struct MatchResult_t {
        TRef m_NodeRef;
        uint32_t m_nMatchedChars;
        bool m_bPartialMatch;
    };

    virtual ~CRadixTrieBase() {}
    virtual const TNode* GetNodeBase() const = 0;
    virtual const TNode* GetChild(const TNode* pNode, int nChild) const = 0;
    virtual int GetChildCount(const TNode* pNode) const = 0;
    virtual const char* GetEdgeText(const TNode* pNode) const = 0;
    virtual TRef MakeIterator(const TNode* pNode) const = 0;

    MatchResult_t FindBestMatchingParentNode(const char* pszInput) const;
};

// src: str "CUtlSortVector<struct UtlRadixTrieCandidate_t,class CUtlSortVectorUtlRadixTrieCandidateLess,...>"
//      in client.dll:0xbc1570; layout verified in client.dll:0xbc0620 / 0xbc0fc0.
struct UtlRadixTrieCandidate_t {
    char m_szCandidate[256];
    float m_flScore;
};
static_assert(sizeof(UtlRadixTrieCandidate_t) == 0x104, "UtlRadixTrieCandidate_t size");

class CUtlSortVectorUtlRadixTrieCandidateLess {
public:
    bool Less(const UtlRadixTrieCandidate_t& lhs, const UtlRadixTrieCandidate_t& rhs, void* pCtx) {
        return lhs.m_flScore > rhs.m_flScore;
    }
};

// src: guess - node metadata names and types inferred; client.dll:0xbc0620 constructs
//      UtlRadixNode_t at [rbp-0x39] with m_nParent (+0x00), CUtlStringBuilder m_sEdge (+0x08),
//      CUtlString m_sWord (+0x20, calls CUtlString::Purge), CUtlVector<int> m_Children (+0x28).
//      0xbb9ed0 destroys nodes in 64-byte steps.
struct UtlRadixNode_t {
    int m_nParent;
    float m_flScore;
    CUtlStringBuilder m_sEdge;
    CUtlString m_sWord;
    CUtlVector<int> m_Children;

    UtlRadixNode_t() : m_nParent(0) {}
};
static_assert(sizeof(UtlRadixNode_t) == 64, "UtlRadixNode_t size");

static_assert(offsetof(UtlRadixNode_t, m_sEdge) == 8, "edge text");
static_assert(offsetof(UtlRadixNode_t, m_sWord) == 0x20, "word text");
static_assert(offsetof(UtlRadixNode_t, m_Children) == 0x28, "child indices");

class CUtlRadixTrie;
struct UtlRadixIterator_t {
    const CUtlRadixTrie* m_pTrie;
    int32_t m_nNodeIndex;
};

// src: RTTI (.?AVCUtlRadixTrie@@, base .?AV?$CRadixTrieBase@VCUtlRadixTrieNode@@VCUtlRadixTrieNodeRef@@@@);
//      constructor and member layout verified against client.dll:0xbc0620 (`tenfoot_text_hotspots`).
class CUtlRadixTrie : public CRadixTrieBase<UtlRadixNode_t, UtlRadixIterator_t> {
public:
    CUtlRadixTrie() : m_nWordCount(0), m_bModified(false) {
        m_Nodes.AddToTail(UtlRadixNode_t());
    }

    virtual const UtlRadixNode_t* GetNodeBase() const;
    virtual const UtlRadixNode_t* GetChild(const UtlRadixNode_t*, int) const;
    virtual int GetChildCount(const UtlRadixNode_t*) const;
    virtual const char* GetEdgeText(const UtlRadixNode_t*) const;
    virtual UtlRadixIterator_t MakeIterator(const UtlRadixNode_t* pNode) const;

    CUtlVector<UtlRadixNode_t> m_Nodes; // +0x08
    int m_nWordCount;                   // +0x20 (guess: member name)
    bool m_bModified;                   // +0x24 (guess: member name)
};
static_assert(offsetof(CUtlRadixTrie, m_Nodes) == 0x08, "CUtlRadixTrie::m_Nodes");
static_assert(offsetof(CUtlRadixTrie, m_nWordCount) == 0x20, "CUtlRadixTrie::m_nWordCount");
static_assert(offsetof(CUtlRadixTrie, m_bModified) == 0x24, "CUtlRadixTrie::m_bModified");

namespace panorama {

// src: RTTI (.?AVITextInputSuggest@panorama@@, vtable .?AVCTextInputSuggestRadixTrie@panorama@@ at client.dll:0xcde4b8);
//      slots verified against client.dll:0xbc0b80 (slot 0 BInit, slot 1 dtor), 0xbc1670 (slot 2), 0xbc0620 / 0xbc1920 (slot 3).
class ITextInputSuggest {
public:
    virtual bool BInit(int eLanguage) = 0;
    virtual ~ITextInputSuggest() {}
    virtual void GetSuggestions(const char* pszInput, CUtlVector<CUtlString>* pOut) = 0;
    virtual void GetCompletions(
        const char* pszInput,
        CUtlSortVector<UtlRadixTrieCandidate_t, CUtlSortVectorUtlRadixTrieCandidateLess>* pOut,
        int nMaxCandidates) = 0;
};

// src: RTTI (.?AV?$CTextInputSuggestRadixTree@VCPickledRadixTrie@@@panorama@@)
template <class TTrie>
class CTextInputSuggestRadixTree : public ITextInputSuggest {
public:
    virtual bool BInit(int eLanguage);
    virtual ~CTextInputSuggestRadixTree();
    virtual void GetSuggestions(const char* pszInput, CUtlVector<CUtlString>* pOut);
    virtual void GetCompletions(
        const char* pszInput,
        CUtlSortVector<UtlRadixTrieCandidate_t, CUtlSortVectorUtlRadixTrieCandidateLess>* pOut,
        int nMaxCandidates);

    TTrie m_Trie;
};

// src: RTTI (.?AVCTextInputSuggestRadixTrie@panorama@@), client.dll:0xbc0b80 (sizeof == 0x60)
class CTextInputSuggestRadixTrie : public CTextInputSuggestRadixTree<CPickledRadixTrie> {
public:
    virtual bool BInit(int eLanguage);
};
static_assert(sizeof(CTextInputSuggestRadixTrie) == 0x60, "CTextInputSuggestRadixTrie size");

ITextInputSuggest* CreateTextInputSuggest(int eLanguage); // src: client.dll:0xbc0b80 (174 B)

} // namespace panorama
