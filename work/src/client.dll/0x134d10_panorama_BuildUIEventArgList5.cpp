// src: str "uint32", "bool"; type names client.dll:0x10cf028 (PlayerSlot_t), 0x10cedb8 (DACStreetfightID_t), 0x10ce518
//      (UnderlordID_t), 0x10cede8 (EDACLastGameLaunchOrigin). Registered with "DACPlayerEliminated" (client.dll:0xec7a) and
//      "DACLaunchStreetfight" (0x1388a).
#include "source2/client_dac_streetfight_id.h"
#include "source2/client_player_slot.h"
#include "source2/dac_shareddefs.h"
#include "source2/panorama_event_arglist5.h"

// Only the type name is read here.
enum EDACLastGameLaunchOrigin : int32_t;

namespace panorama {

template CUtlString BuildUIEventArgList5<uint32_t, PlayerSlot_t, uint32_t, PlayerSlot_t, bool>(const char*); // client.dll:0x134d10
template CUtlString BuildUIEventArgList5<DACStreetfightID_t, UnderlordID_t, uint32_t, bool, EDACLastGameLaunchOrigin>(const char*); // client.dll:0x147ff0

} // namespace panorama
