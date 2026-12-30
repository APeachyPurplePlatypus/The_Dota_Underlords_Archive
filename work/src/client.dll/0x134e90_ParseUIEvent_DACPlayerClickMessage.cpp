// src: str - "DACPlayerClickMessage" registers this parser at client.dll 0xed00.
// src: RTTI - 0x36e290 constructs the default CMsgServerToClientClickMsg
// at 0x1134eb8 via 0x3c4780 (vftable 0xdc17e8).
#include "source2/panorama/panorama_types.h"
#include "dac_gamemessages.pb.h"

panorama::IUIEvent* ParseUIEvent_DACPlayerClickMessage(
    panorama::IUIPanel*, const char*, const char**)
{
    // Panorama has no string conversion for the protobuf event argument.
    CMsgServerToClientClickMsg message;
    return nullptr;
}
