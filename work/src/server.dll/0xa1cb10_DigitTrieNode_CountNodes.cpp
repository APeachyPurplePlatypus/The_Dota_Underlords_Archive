// src: server.dll:0xa1cb10; called for each of the ten children of a node by 0xa1fb2f; the copy 0xa1cb60 allocates 0x78 bytes
// guess: all names
#include <stdint.h>

struct DigitTrieNode_t {
    int CountNodes() const; // src: server.dll:0xa1cb10

    int32_t m_nUnk00;               // +0x00 not read yet
    void* m_pUnk08;                 // +0x08 not read yet
    void* m_pUnk10;                 // +0x10 not read yet
    DigitTrieNode_t* m_pChildren[10]; // +0x18
    void* m_pUnk68;                 // +0x68 not read yet
    void* m_pUnk70;                 // +0x70 not read yet
};
static_assert(sizeof(DigitTrieNode_t) == 0x78, "DigitTrieNode_t size");

// server.dll:0xa1cb10
int DigitTrieNode_t::CountNodes() const {
    int nNodes = 0;
    for (int i = 0; i < 10; ++i)
        nNodes += m_pChildren[i] ? m_pChildren[i]->CountNodes() : 0;
    return nNodes + 1;
}
