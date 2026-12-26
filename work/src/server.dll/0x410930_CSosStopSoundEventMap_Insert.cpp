// src: RTTI (.?AVCSosEventInfo_t@@); called by StopSoundEvent (server.dll:0x3f5a40) with the stop info of a sound.
#include "source2/color.h"
#include "source2/mathlib/vector.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/server_sound_event_params.h"

// server.dll:0x410930 (243 B)
CSosEventInfo_t*& CSosStopSoundEventMap::Insert(uint32_t nId, CSosEventInfo_t* pInfo)
{
    SosEventEntry_t entry = { nId, pInfo };
    int i = m_Entries.AddToTail(entry);
    return m_Entries[i].m_pInfo;
}
