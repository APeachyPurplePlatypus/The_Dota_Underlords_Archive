// src: server.dll:0xb652a0 / client.dll:0xab1e00 (326 B x2 = 652 B);
//      called by tier1 string-token table builder (server.dll:0xb64e24 / client.dll:0xab1984).
// Canonical recipe: tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

// guess: type and member names; 0x10-byte {token, string} entry filled in server.dll:0xb64e9a..0xb64e9e
struct StringTokenTableEntry_t {
    uint32_t m_nHashCode;  // +0x00
    const char* m_pszName; // +0x08 (natural 8-byte alignment)

    StringTokenTableEntry_t() : m_nHashCode(0), m_pszName(nullptr) {}
};
static_assert(offsetof(StringTokenTableEntry_t, m_pszName) == 0x08, "StringTokenTableEntry_t::m_pszName");
static_assert(sizeof(StringTokenTableEntry_t) == 0x10, "StringTokenTableEntry_t size");

template int CUtlVector<StringTokenTableEntry_t>::InsertMultipleBefore(int, int);
