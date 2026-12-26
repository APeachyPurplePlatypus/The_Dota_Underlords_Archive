// Atexit destructors (.text$yd) of the global CUtlDict objects of server.dll / client.dll: CUtlDict::RemoveAll, then
// ~CUtlRBTree (Purge and the memory).
// RemoveAll is defined here because its last statement is the second caller of CUtlRBTree::Purge that keeps Purge out of line
// (shipped: server.dll:0x297ee0 frees every key through IMemAlloc::Free, then jumps to the tree's Purge 0x1f9ec0).
// The RemoveAll bodies themselves (server.dll:0x297ee0, 0x868370, 0xa583b0, client.dll:0x6b0b70, 0xbb92e0) do not match yet: Purge
// of tier1/utlrbtree.h compiles to 200 B against 187 B (0x1f9ec0, PARKED.md) and is expanded in them.
// Recipe: tier1 container, 14.29.30148 valve /Ob3 /fp:fast.
#include "../../include/source2/tier1/utldict.h"

template <class T, class I>
void CUtlDict<T, I>::RemoveAll() {
    I index = m_Elements.FirstInorder();
    while (index != m_Elements.InvalidIndex()) {
        g_pMemAlloc->Free((void*)m_Elements.Key(index));
        index = m_Elements.NextInorder(index);
    }
    m_Elements.Purge();
}

CUtlDict<void*, int> g_dictGlobalEntities;   // src: server.dll:0x11f6998, destructor 0xc3f9a0; "global entity found %s, wrong class" (0x734140) (name guess)
CUtlDict<void*, int> g_dictClientUnreferenced; // src: client.dll:0x10b9c40, destructor 0xc7db40 (name guess)

// src: str CUtlMap<const char*, BasicGameStatsRecord_t, unsigned short>: 0x38-byte nodes
struct BasicGameStatsRecord_t {
    int32_t m_nCount;         // guess: names, only the size 0x28 is known
    int32_t m_nSeconds;
    int32_t m_nSteam;
    int32_t m_nHDR;
    int32_t m_nCaptions;
    int32_t m_nCommentary;
    int32_t m_nSkill[3];
    int32_t m_nDeaths;
};
CUtlDict<BasicGameStatsRecord_t, unsigned short> g_dictGameStats; // src: server.dll:0x11f8d38, destructor 0xc43440 (name guess)

CUtlDict<void*, unsigned short> g_dictFileOpenDialogEntries; // src: client.dll:0x104dd70, destructor 0xc872d0; beside "FileOpenDialogEntry" (name guess)
