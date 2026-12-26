// src: server.dll:0x8925d0 (227 B, DoInsertUnconstructed), 0x892940 (388 B, BumpEntry): the index table inside the name table of
//      CMarkupManager, a CUtlStableHashtable of the public SDK (tier1/utlhashtable.h) with 16-bit indices. Key and value types
//      come from the shipped type name of its list (AllocInternal, 0x891b70).
#include <new>
#include <string.h>

#include "../../include/source2/tier1/utlstablehashtable.h"

class CMarkupManager {
public:
    struct MarkupGroup_t;
};

typedef CUtlStableHashtable<const char*, CMarkupManager::MarkupGroup_t*> MarkupGroupTable_t;

template int MarkupGroupTable_t::Hashtable_t::DoInsertUnconstructed(unsigned int, bool);
template void MarkupGroupTable_t::Hashtable_t::BumpEntry(unsigned int);
