// src: RTTI (.?AVCBaseMultiplayerPlayer@@ in server.dll, vtable slot 573 = server.dll:0x813bf0, 65 B);
//      tail-forwards to the expresser's SpeakConceptInternal (server.dll:0x7b02f0) with GetExpresser().
#include "../../include/source2/server_multiplayer_player.h"

// server.dll:0x813bf0 (65 B)
bool CBaseMultiplayerPlayer::SpeakConceptInternal(CMultiplayerConcept concept, const char* pszModifiers, char* responseName, size_t responseNameSize, IRecipientFilter* filter)
{
    return GetExpresser()->SpeakConceptInternal(concept, pszModifiers, responseName, responseNameSize, filter);
}
