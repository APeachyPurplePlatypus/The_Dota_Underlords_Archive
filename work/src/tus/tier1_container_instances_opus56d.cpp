// Out-of-line members of tier1 containers. Except for the decal dictionary the element types are not known: only their sizes and
// destructors show in the code (guess: their key and element types).
// src: client.dll:0x851f50, 0x662710, 0x610030, 0x2eac80; server.dll:0x826580, 0x1f5840, 0x71faa0
#include "../../include/source2/decal_emitter_system.h"
#include "../../include/source2/tier1/utldict.h"
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/tier1/utlvector.h"

// src: public SDK tier1/utldict.h (the keys are allocated by the dictionary)
template <class T, class I>
void CUtlDict<T, I>::RemoveAll() {
    for (I i = m_Elements.FirstInorder(); i != m_Elements.InvalidIndex(); i = m_Elements.NextInorder(i))
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(i)));
    m_Elements.Purge();
}

// guess: element with a string behind 16 bytes of plain data
struct NamedDictElement_t {
    uint64_t m_nValue00;
    uint64_t m_nValue08;
    CUtlString m_sName;
};

// guess: 24 bytes of plain data in front of a vector
struct VectorElement_t {
    uint64_t m_nValue00;
    uint64_t m_nValue08;
    uint64_t m_nValue10;
    CUtlVector<int> m_vecValues;
};

// guess: the same with 16 more bytes behind the vector
struct VectorElementWithTail_t {
    uint64_t m_nValue00;
    uint64_t m_nValue08;
    uint64_t m_nValue10;
    CUtlVector<int> m_vecValues;
    uint64_t m_nValue30;
    uint64_t m_nValue38;
};

// client.dll:0x851f50, server.dll:0x826580: CDecalEmitterSystem::m_Decals. The only callers are Shutdown (client.dll:0x845bd0,
// server.dll:0x817280), the destructor (client.dll:0x8452b0, server.dll:0x816a00) and the exit function of the one object.
template void CUtlDict<CDecalEmitterSystem::DecalEntry, int>::RemoveAll();

// client.dll:0x662710, server.dll:0x1f5840: the destructor of the same kind of dictionary (its tree: client.dll:0x664ff0, server.dll:0x1f9180)
template CUtlDict<CUtlVector<int>, int>::~CUtlDict();

// client.dll:0x610030, server.dll:0x71faa0: the tree of a dictionary (48-byte nodes)
template void CUtlMap<const char*, NamedDictElement_t, int>::CTree::Purge();

// client.dll:0x2eac80: 48-byte nodes, an 8-byte key and a vector, unsigned indices
template void CUtlMap<uint64_t, CUtlVector<int>, unsigned int>::CTree::Purge();

// client.dll:0x6b1060: 72-byte nodes
template void CUtlMap<uint64_t, VectorElement_t, int>::CTree::Purge();

// client.dll:0x6b0e60: 88-byte nodes
template void CUtlMap<uint64_t, VectorElementWithTail_t, int>::CTree::Purge();
