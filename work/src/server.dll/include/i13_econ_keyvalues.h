#pragma once
// KeyValues for the econ tool readers (worker i13, 2026-11-28).
// Now a forwarder: the canonical KeyValues in work/include/source2/tier1/keyvalues.h (i8) carries every member these
// readers use (FindKey by CKeyValuesSymbol 0xbe03f0, FindKey(const char*, bool) 0xbe03b0, GetFirstSubKey/GetNextKey,
// GetName, GetInt, inline GetBool, GetString(const char*...) 0xbe0c60, inline GetString(CKeyValuesSymbol, default),
// Internal_GetString 0xbe1200, FOR_EACH_SUBKEY). Kept as a file so the recorded sources stay byte-for-byte unchanged:
// work/src/server.dll/0x9c1c60_IEconTool_BInitFromKV.cpp, work/src/server.dll/0x99d010_CEconTool_Socket_BInitFromKV.cpp.
#include "source2/tier1/keyvalues.h"
