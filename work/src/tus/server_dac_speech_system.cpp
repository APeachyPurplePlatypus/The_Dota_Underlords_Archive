// The game system CDAC_SpeechSystem of the server, its CDAC_Speech and the response filter
// src: see source2/server_dac_speech.h
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_dac_speech.h"

// src: server.dll:0x11f00b0, entered in the list of the automatic game systems by 0x3ceb0. guess: name. Its exit function
//      (server.dll:0xc3c590) and the implicit destructors of both classes follow from the members.
static CDAC_SpeechSystem g_DACSpeechSystem;

// server.dll:0x333740 (59 B). The client's twin (client.dll:0x6cd2f0) also tests the respeak delay.
bool CDAC_Speech::IsValidResponse(ResponseType_t type, const char* pszValue) {
    ConceptHistory_t* pHistory = FindHistory(m_nCurrentConcept, pszValue, m_nCurrentHistoryKey);
    if (pHistory && pHistory->m_response.GetResponsePtr()[0] && pHistory->m_response.GetSpeakOnce())
        return false;
    return true;
}
