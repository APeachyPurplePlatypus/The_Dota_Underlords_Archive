// src: RTTI (.?AVCBaseMultiplayerPlayer@@ in server.dll, vtable slot 573 = server.dll:0x813bf0, 65 B);
//      tail-forwards to the expresser's SpeakConceptInternal (server.dll:0x7b02f0) with GetExpresser().
// Converted from the equal-size draft 0x813bf0_CBaseMultiplayerPlayer_ExpresserTail.cpp: the draft's
// 3-argument free-function tail call allocated sub rsp,0x20, while the real 5-argument signature
// (two stack arguments) allocates sub rsp,0x30 as shipped.

#include "../../include/source2/server_multiplayer_player.h"

// server.dll:0x813bf0 (65 B)
bool CBaseMultiplayerPlayer::SpeakConceptInternal(CMultiplayerConcept concept, const char* pszModifiers, void* pOutResponse, void* pFilter, void* pRecipient)
{
    return GetExpresser()->SpeakConceptInternal(concept, pszModifiers, pOutResponse, pFilter, pRecipient);
}
