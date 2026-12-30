// src: guess - client.dll:0x10a8888 has the CMsgGameModeSettings vftable.
// The exit thunk at 0xc71120 passes it to ~CMsgGameModeSettings (0x43e6f0).
#include "dac_gcmessages_common.pb.h"

CMsgGameModeSettings g_GameModeSettings;
