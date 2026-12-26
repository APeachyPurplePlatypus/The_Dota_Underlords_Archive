// src: RTTI CHostUtils (vtable host.dll:0x33dea0) : CGameAppSystem<IHostUtils, 0>
//   atexit destructor of the global object   host.dll:0x2cbbc0 (269 B, object 0x39a4f0)
// Recipe: area tier1 (.text$yd atexit destructor).

#include "../../include/source2/appframework/tier_app_systems.h"
#include "../../include/source2/tier1/utlmap.h"
#include "../../include/source2/tier1/utlsymbol.h"

enum gender_t : int; // src: str "CUtlRBTree<struct CUtlMap<char const *,enum gender_t,unsigned char,...>" host.dll:0x33dc70

class CFootstepSoundsTable; // src: RTTI

// src: public SDK tier1/utldict.h, whose element store is a CUtlMap keyed by the string (the tree type name above says the
//      same). Purge frees the keys and then purges the map itself: the shipped destructor host.dll:0x1e7350 calls the tree's
//      Purge (0x1e77a0) twice, once here and once from ~CUtlRBTree.
// tier1/utldict.h of this repository stores a CUtlRBTree of its own element type instead; to be merged into it.
template <class T, class I>
class CUtlDict {
public:
    typedef CUtlMap<const char*, T, I> DictElementMap_t;

    ~CUtlDict() { Purge(); }

    void Purge() {
        I index = m_Elements.FirstInorder();
        while (index != m_Elements.InvalidIndex()) {
            g_pMemAlloc->Free((void*)m_Elements.Key(index));
            index = m_Elements.NextInorder(index);
        }
        m_Elements.Purge();
    }

private:
    DictElementMap_t m_Elements;
};

// The 0x80-byte table with its allocator at +0x50 (see the class of the same name in gameeventmanager.h).
class CUtlSymbolTableLarge {
public:
    ~CUtlSymbolTableLarge(); // host.dll:0x1e7270

private:
    CUtlSymbolHashtable m_Lookup;          // +0x00
    CUtlSymbolIndexVector m_StringIndices; // +0x30
    bool m_bInsensitive;                   // +0x48, guess
    CUtlSymbolStringPool m_StringPool;     // +0x50
};
static_assert(sizeof(CUtlSymbolTableLarge) == 0x80, "CUtlSymbolTableLarge size");

// The interface has no destructor of its own: the shipped atexit destructor stores no interface vtable.
class IHostUtils : public IAppSystem {};

class CHostUtils : public CGameAppSystem<IHostUtils> {
private:
    CUtlDict<gender_t, unsigned char> m_ActorGenders;      // +0x28, destructor host.dll:0x1e7350; guess: name
    CUtlSymbolTableLarge m_GenderSymbols;                  // +0x50, guess: name
    CUtlSymbolTable m_SurfaceNames;                        // +0xd0, FindFootstepEntry host.dll:0x1e6d40 adds the surface name
    CUtlVector<CFootstepSoundsTable*> m_vecFootstepTables; // +0x150, indexed by the symbol (0x1e6d40)
    int m_nLastChangeCounter;                              // +0x168 (as in host_systems.h)
};
static_assert(sizeof(CHostUtils) == 0x170, "CHostUtils size");

static CHostUtils g_HostUtils; // guess: name
