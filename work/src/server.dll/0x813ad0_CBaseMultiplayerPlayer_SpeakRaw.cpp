#include "source2/entity_spawner.h"
#include "source2/server_multiplayer_player.h"

// src: guess - server.dll:0x813ad0, CBaseMultiplayerPlayer dispatches a speech concept.
// The shared CFlexExpresserCore view describes the same slot 2 and response helpers.
bool SpeakMultiplayerConcept(CBaseMultiplayerPlayer* player, CFlexConcept concept,
                             const char* modifiers, char* chosenResponse,
                             size_t bufferSize, void* filter)
{
    auto* expresser = reinterpret_cast<CFlexExpresserCore*>(player->GetExpresser());
    concept.m_nHandle = static_cast<int32_t>(GetEntityRefEHandle(player).m_Index);
    expresser->SetModifiers(modifiers, &concept, nullptr);

    CFlexAIResponse response;
    if (!expresser->FindResponseRaw(&response, &concept, modifiers))
        return false;

    bool spoke = expresser->SpeakDispatchResponse(&concept, &response, modifiers, filter);
    if (chosenResponse)
        response.GetResponse(chosenResponse, bufferSize);

    return spoke;
}
