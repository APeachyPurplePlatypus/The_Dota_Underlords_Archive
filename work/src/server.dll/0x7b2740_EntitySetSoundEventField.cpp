// src: str "CSoundOpGameSystem::SetSoundEventParam: Failed soundevent param message to: %s\n"
#include "source2/color.h"
#include "source2/mathlib/vector.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/server_broadcast_recipient_filter.h"
#include "source2/server_sound_event_params.h"

class CBaseEntity;

// server.dll:0x7b2740 (367 B): sends the value to every client. guess: name. The body does not read the entity.
void EntitySetSoundEventField(CBaseEntity* /*pEntity*/, SndOpEventGuid_t guid, const char* pszName, const SoundEventFieldValue_t& value, int nIndex)
{
    CServerSoundOpGameSystem* pSystem = g_pSoundOpGameSystem;
    CReliableBroadcastRecipientFilter filter;
    pSystem->SetSoundEventParam(filter, guid, pszName, value, nIndex, false);
}
