// src: host.dll:0x2876e0 (LoadKV3FromTextStringSimple, 33B x3 across host, server, client)
// Reconstructed Source 2 Translation Unit: KV3 text loader convenience wrapper.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_kv3_helpers.h"

bool LoadKV3FromTextStringSimple(void* pOutKV3, void* pErrorOut, const char* pszText,
                                 const char* pszFormatName,
                                 const char* pszFilename) { // src: host.dll:0x2876e0 (33B x3)
    return LoadKV3FromTextStringFull(pOutKV3, pErrorOut, pszText, pszFilename, pszFormatName, nullptr);
}
