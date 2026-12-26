// src: RTTI (.?AVCUtlRadixTrie@@ in client.dll:0xbb99e0, 49 B)
// Reconstructed CUtlRadixTrie handle factory (guess name).

#include <stddef.h>
#include <stdint.h>

struct RadixTrieNode_t {
    uint64_t m_OpaqueNodeWords[8]; // stride 0x40 (sar 6) // RULE-EXCEPTION: filler-member, opaque radix trie node layout (only stride 0x40 used)
};
static_assert(sizeof(RadixTrieNode_t) == 0x40, "RadixTrieNode_t size");

class CUtlRadixTrie;

struct RadixTrieHandle_t {
    CUtlRadixTrie* m_pTrie; // +0x00
    int32_t m_nIndex;       // +0x08
    RadixTrieHandle_t(CUtlRadixTrie* pTrie, const RadixTrieNode_t* pNode);
};

class CUtlRadixTrie {
public:
    virtual void v00();
    virtual RadixTrieNode_t* GetNodeBase(); // slot 1 (+0x08)

    // src: guess - builds {this, node - base} handle (client.dll:0xbb99e0)
    RadixTrieHandle_t MakeHandle(const RadixTrieNode_t* pNode);
};

inline RadixTrieHandle_t::RadixTrieHandle_t(CUtlRadixTrie* pTrie, const RadixTrieNode_t* pNode)
    : m_pTrie(pTrie), m_nIndex(static_cast<int32_t>(pNode - pTrie->GetNodeBase())) {}

RadixTrieHandle_t CUtlRadixTrie::MakeHandle(const RadixTrieNode_t* pNode) {
    return RadixTrieHandle_t(this, pNode);
}
