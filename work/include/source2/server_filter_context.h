#pragma once
// src: RTTI .?AVCFilterContext@@; public Source SDK game/server/filters.cpp.
#include "source2/server_filter_multiple.h"

class CFilterContext : public CBaseFilter {
public:
    bool PassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity) override; // server.dll:0x838a60 (251 B, slot 210)

    CUtlSymbolLarge m_iFilterContext; // +0x498
};
