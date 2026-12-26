// src: str "ParseAvailableFromOperations", "DACPuzzleDef::ParseAndBindAvailableContent", "m_vecAvailableUnits.IsEmpty()";
//      RTTI .?AUDACUnitDef@@. The puzzle parser (host.dll:0x1bb4c0 units / 0x1bba40 synergies) builds a local
//      std::unordered_set of definition pointers from its "+"/"-" set operations (keys are the 8-byte pointers returned by the
//      name lookup host.dll:0x1bc7c0 and copied straight into a CUtlVector of results). Both parsers call the ICF-folded
//      out-of-line STL members reconstructed here as explicit instantiations of MSVC 14.29 <unordered_set>:
//        host.dll:0x1bd1c0 std::_Hash<...>::emplace<const DACUnitDef* const&> (785 B, 4 chunks)
//        host.dll:0x1bd4e0 std::_Hash<...>::_Forced_rehash (492 B, 6 chunks; called from emplace)
//      Key constness (const DACUnitDef* vs DACUnitDef*) is not observable in the binary; const chosen.
//      The set constructor is instantiated because the parser constructs the set (its _Hash_vec::_Assign_grow call,
//      host.dll:0x1bc310, is a second caller and keeps _Assign_grow out of line in _Forced_rehash).
// Engine area recipe: 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast; tier0 operator new (sized delete stays the CRT's).
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/tier0_memalloc.h"
#include <unordered_set>

struct DACUnitDef; // src: RTTI .?AUDACUnitDef@@

template std::unordered_set<const DACUnitDef*>::unordered_set();
template std::pair<std::unordered_set<const DACUnitDef*>::iterator, bool>
std::_Hash<std::_Uset_traits<const DACUnitDef*,
    std::_Uhash_compare<const DACUnitDef*, std::hash<const DACUnitDef*>, std::equal_to<const DACUnitDef*>>,
    std::allocator<const DACUnitDef*>, false>>::emplace<const DACUnitDef* const&>(const DACUnitDef* const&);
