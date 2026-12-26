#pragma once
// src: public/tier1/utlrbtree.h & public/tier1/strtools.h;
//      imp:tier0.dll!V_stricmp_fast;
//      host.dll:0x1e3e60, server.dll:0x209ba0, client.dll:0x2f70e0 (50B, 3-DLL shared, exact-refs).

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "utlsymbol.h"

bool CaseInsensitiveStringLessFunc(const char* const& lhs, const char* const& rhs);
