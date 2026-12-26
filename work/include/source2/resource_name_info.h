#pragma once
// src: public Source 2 SDK (resourcefile/resourcetype.h): what ResourceBindingBase_t::m_Name points to. The name is
//      null-checked on use (server.dll:0x3b6b30), as CUtlSymbolLarge::String does.

#include "tier1_containers.h"

struct ResourceNameInfo_t {
    CUtlSymbolLarge m_ResourceNameSymbol; // +0x00
};
