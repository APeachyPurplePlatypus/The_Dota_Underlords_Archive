#pragma once
// src: IUIPanelClient slot 69 overrides (client.dll:0xb0b6c0, 0xba4620, 0xb7efc0, 0xb69e40): each one allocates 0x10 bytes,
//      two CUtlString, and adds the pointer to the CUtlVector argument.
// guess: names, after the public panorama interface (GetDebugPropertyInfo, DebugPropertyOutput_t).
#include "../tier1/utlstring.h"
#include "../tier1/utlvector.h"

namespace panorama {

struct DebugPropertyOutput_t {
    DebugPropertyOutput_t() {}
    DebugPropertyOutput_t(const char* pchName, const char* pchValue) : m_strName(pchName), m_strValue(pchValue) {}

    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    CUtlString m_strName;  // +0x00
    CUtlString m_strValue; // +0x08
};
static_assert(sizeof(DebugPropertyOutput_t) == 0x10, "DebugPropertyOutput_t size");

} // namespace panorama
