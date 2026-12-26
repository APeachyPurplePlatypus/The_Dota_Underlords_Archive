// src: RTTI .?AVCDAC_Speech@@ (vtable client.dll:0xe43918 slot 0); shape of the public Source SDK ai_speech.cpp
//      CAI_Expresser::IsValidResponse / CanSpeakConcept (speak once, respeak delay)
#include "source2/client_entities.h"
#include "source2/dac_speech.h"

// client.dll:0x6cd2f0
bool CDAC_Speech::IsValidResponse(ResponseType_t type, const char* pszValue) {
    ConceptHistory_t* pHistory = FindHistory(m_nCurrentConcept, pszValue, m_nCurrentHistoryKey);
    if (pHistory && pHistory->m_response.GetResponsePtr()[0]) {
        if (pHistory->m_response.GetSpeakOnce())
            return false;

        float flRespeakDelay = pHistory->m_response.GetRespeakDelay();
        if (flRespeakDelay != 0.0f && ReadClientCurTime() < pHistory->m_flTimeSpoken + flRespeakDelay)
            return false;
    }
    return true;
}
