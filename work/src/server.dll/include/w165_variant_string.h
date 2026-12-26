#pragma once
// src: server.dll entity I/O value text (inlined at every string-parsing input: server.dll:0x910b50, 0x88fb80, ...):
//      string_t (field type 0x1e) and C strings (0x02) directly, anything else formatted by CVariant::ToString
//      (server.dll:0xa35d0) into the shared 512-byte scratch buffer.
#include "../../../include/source2/server_entities.h"

extern char g_szVariantStringScratch[512]; // src: server.dll:0x125e370 (scratch buffer shared by variant-to-string conversions)

inline const char* VariantString(const CVariant& value) {
    if (value.m_type == 0x1e) // FIELD_STRING
        return value.m_pszString;
    if (value.m_type == 0x02) { // FIELD_CSTRING
        const char* psz = value.m_pszString;
        return psz ? psz : "";
    }
    value.ToString(g_szVariantStringScratch, sizeof(g_szVariantStringScratch));
    return g_szVariantStringScratch;
}
