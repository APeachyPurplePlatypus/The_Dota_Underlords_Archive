#pragma once
// src: disasm server.dll / client.dll script variant formatting & shared init guard:
//      0xa02d0/0x82880 (122 B x2), 0x94080/0x64660 (30 B x2);
//      reuses merged script_variant_assign_g16.h & frozen tier1_containers.h read-only.
// Canonical Source 2 script variant string formatting & shared init helpers header.

#include <stddef.h>
#include <stdint.h>

#include "source2/script_variant_assign_g16.h"
#include "source2/tier1_containers.h"

struct CUtlStringFormatOwned : public CUtlString {
    void Format(const char* pszFmt, ...); // src: server.dll:0xbdcec0
};
static_assert(sizeof(CUtlStringFormatOwned) == sizeof(CUtlString), "CUtlStringFormatOwned size");

class CScriptVariantIntStringTarget {
public:
    void SetStringValue(const char* pszValue); // src: server.dll:0xa0350
    void AssignIntFormatted(const ScriptVariantHolder_t* pHolder);
};

