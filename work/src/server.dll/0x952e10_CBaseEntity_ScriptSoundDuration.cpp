// src: script binding strings "ScriptSoundDuration", "GetSoundDuration", "Returns float duration of the sound. Takes soundname
//      and optional actormodelname." (server.dll:0x42dea4).
#include "source2/server_entities.h"
#include "source2/interfaces/ihostutils.h"
#include "source2/server_sound_op_system.h"

// server.dll:0x952e10 (85 B)
float CBaseEntity::ScriptSoundDuration(const char* pszSoundName, const char* pszActorModel) {
    return g_pServerSoundOpSystem->GetSoundDuration(pszSoundName, g_pHostUtils->GetActorGenderString(pszActorModel));
}
