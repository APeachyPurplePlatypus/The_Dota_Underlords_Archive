// CBaseFilter::InputTestActivator, server.dll:0x837ac0 (139 B).
// src: data description of CBaseFilter, input "TestActivator" (server.dll:0x6c8c7); public Source SDK 2013 game/server/filters.cpp
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include "source2/server_filter_multiple.h"
#include "source2/entity_io.h"

void CBaseFilter::InputTestActivator(inputdata_t& inputdata) {
    if (PassesFilter(static_cast<CBaseEntity*>(inputdata.pCaller), static_cast<CBaseEntity*>(inputdata.pActivator)))
        m_OnPass.FireOutput(inputdata.pActivator, this);
    else
        m_OnFail.FireOutput(inputdata.pActivator, this);
}
