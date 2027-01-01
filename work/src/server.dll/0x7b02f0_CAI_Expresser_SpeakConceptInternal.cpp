#include "source2/server_multiplayer_player.h"
#include "source2/entity_handle_parts.h"

// src: guess - server.dll:0x7b02f0 selects and dispatches a response for the speaker.
bool CAI_Expresser::SpeakConceptInternal(CMultiplayerConcept& concept, const char* modifiers,
                                         char* responseName, size_t responseNameSize, IRecipientFilter* filter) {
    CEntityHandle speaker;
    SetHandlePartsFromEntity(speaker, GetOuter());
    concept.m_nHandle = speaker.m_Index;

    SpeechResponseQuery query(*this, concept, modifiers);
    if (!FindResponse(query.response, concept, query.criteria))
        return false;

    bool spoken = SpeakDispatchResponse(concept, query.response, query.criteria, filter);
    if (responseName)
        query.response.GetResponse(responseName, responseNameSize);
    return spoken;
}
