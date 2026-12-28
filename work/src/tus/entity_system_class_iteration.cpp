// The walk over the entity classes an entity system knows, in the order of their names.
// src: CEntitySystem::m_entClassesByCPPClassname (+0xc78), whose map type is proven by the insertion of RegisterEntityClass
//      (server.dll:0xb2c360 -> 0xb29a40). guess: both function names.
#include "source2/entity_common.h"
#include "source2/tier1/utlmap.h"

typedef CUtlMap<const char*, CEntityClass*, unsigned short> EntityClassMap_t;
static_assert(sizeof(EntityClassMap_t) == sizeof(CUtlRBTreeRaw), "the header keeps a layout stand-in for the class maps");

static inline const EntityClassMap_t& AsClassMap(const CUtlRBTreeRaw& classes) {
    return reinterpret_cast<const EntityClassMap_t&>(classes);
}

// server.dll:0xb298e0, client.dll:0xa57510 (96 B)
CEntityClass* CEntitySystem::FirstEntityClass(int* pIterator) const {
    const EntityClassMap_t& classes = AsClassMap(m_entClassesByCPPClassname);
    unsigned short index = classes.FirstInorder();
    if (index != classes.InvalidIndex()) {
        *pIterator = index;
        return classes.Element(index);
    }
    return nullptr;
}

// server.dll:0xb297d0, client.dll:0xa57400 (260 B)
CEntityClass* CEntitySystem::NextEntityClass(int* pIterator) const {
    const EntityClassMap_t& classes = AsClassMap(m_entClassesByCPPClassname);
    unsigned short index = classes.NextInorder(static_cast<unsigned short>(*pIterator));
    if (index != classes.InvalidIndex()) {
        *pIterator = index;
        return classes.Element(index);
    }
    return nullptr;
}
