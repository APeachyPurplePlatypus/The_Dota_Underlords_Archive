#pragma once
// src: host.dll:0x2876e0 (LoadKV3FromTextStringSimple, 33B x3 across host, server, client)
// Reconstructed Source 2 header: tier1/tier1_kv3_helpers.h (standalone tier1 header).

#include <stddef.h>
#include <stdint.h>

bool LoadKV3FromTextStringFull(void* pOutKV3, void* pErrorOut, const char* pszText,
                               const char* pszFilename, const char* pszFormatName,
                               void* pReserved); // src: host.dll:0x287710

bool LoadKV3FromTextStringSimple(void* pOutKV3, void* pErrorOut, const char* pszText,
                                 const char* pszFormatName,
                                 const char* pszFilename); // src: host.dll:0x2876e0 (33B x3)
