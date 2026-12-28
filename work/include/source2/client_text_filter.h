#pragma once
// Text of players on its way to a panel. guess: names and roles. The text filter is off in this build; what is left of it is the
// static with its result.
// src: client.dll:0x1190f64 (guard 0x1190f60), expanded in 0xe6620 and 0x1582e0
#include "tier1/utlstring.h"

inline bool IsTextFilterEnabled() { return false; }

inline CUtlString FilterText(const char* pszText) {
    static bool s_bFilterText = IsTextFilterEnabled();
    return CUtlString(pszText);
}
