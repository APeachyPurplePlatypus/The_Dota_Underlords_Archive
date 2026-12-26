#pragma once
// src: public/tier1/generichash.h; host.dll:0x2a17a0 (MurmurHash2), 0x2a1840 (MurmurHash2LowerCase)
// Reconstructed Source 2 header: tier1 generic hashing functions.

#include <stddef.h>
#include <stdint.h>

uint32_t MurmurHash2(const void* key, int len, uint32_t seed);              // src: host.dll:0x2a17a0
uint32_t MurmurHash2LowerCase(const char* pString, int len, uint32_t seed); // src: host.dll:0x2a1840
// public tier1 generichash.h name; body client.dll:0xbf8830 (hash = 0xAAAAAAAA; hash = hash * 33 + byte, no case folding;
// 25 callers, all panorama::CTextEntry::IME_* trace lines) (xp2)
uint32_t HashStringConventional(const char* pszItem);
// src: public tier1 generichash.h MurmurHash3_32 (xp5); body server.dll:0xbdf820 (c1 = 0xcc9e2d51, c2 = 0x1b873593; the
//      fourth argument masks each block with 0xdfdfdfdf when set). Called with (&key, 8, 1047, false) by the inline
//      HashItem of pointer-keyed CUtlHashMapLarge::Find (server.dll:0x1d8aeb).
uint32_t MurmurHash3_32(const void* key, size_t len, uint32_t seed, bool bCaselessStringVariant = false);
