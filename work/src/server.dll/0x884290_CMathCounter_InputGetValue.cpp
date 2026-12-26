// src: RTTI CMathCounter; datadesc (server.dll:0x882e10: "InputGetValue" / "GetValue" -> 0x884290);
//      schema CMathCounter (m_OutValue +0x450, m_OnGetValue +0x478).
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w176_math_counter.h"

// server.dll:0x884290 (186 B)
void CMathCounter::InputGetValue(inputdata_t& inputdata) {
    float flOutValue = m_OutValue.Get();
    m_OnGetValue.Set(flOutValue, static_cast<CEntityInstance*>(inputdata.pActivator), static_cast<CEntityInstance*>(inputdata.pCaller));
}
