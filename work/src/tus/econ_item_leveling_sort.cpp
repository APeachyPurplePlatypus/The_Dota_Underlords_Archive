// src: MSVC STL <algorithm> std::sort over the level list of the item schema:
//   server.dll:0x9d5fb0 / client.dll:0x92ea40  std::_Make_heap_unchecked (412 B)
//   server.dll:0x9d6150 / client.dll:0x92ebe0  std::_Partition_by_median_guess_unchecked (653 B)
//   server.dll:0x9d6ea0 / client.dll:0x92fe70  std::_Pop_heap_unchecked (401 B)
// _Sort_unchecked itself (server.dll:0x9d4660, 520 B) is not matched: here the partition is expanded in it.
// The only user is the schema section reader server.dll:0x9b5e50 (str "levels", "icon_path", "name_modifier"), which
// collects {level number, two strings} elements and sorts them by the level number. That reader is not reconstructed
// yet, so std::sort is instantiated explicitly, as in 0xb54940_panorama_MovieRepresentation_std_sort.cpp; no caller
// is invented.
#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#include <algorithm>
#include <stdint.h>

#include "source2/tier1/utlsymbollarge.h"

// guess: names; +0x00 is the V_atoi value of the key name, the strings are "icon_path" and "name_modifier" interned in
// the econ symbol table
struct EconEventLevel_t {
    bool operator<(const EconEventLevel_t& rhs) const { return m_unLevel < rhs.m_unLevel; }

    uint32_t m_unLevel;              // +0x00
    CUtlSymbolLarge m_sIconPath;     // +0x08
    CUtlSymbolLarge m_sNameModifier; // +0x10
};
static_assert(sizeof(EconEventLevel_t) == 0x18, "EconEventLevel_t size");

template void std::sort<EconEventLevel_t*>(EconEventLevel_t*, EconEventLevel_t*);
