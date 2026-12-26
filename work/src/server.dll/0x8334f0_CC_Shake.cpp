// src: str "shake", "Shake the screen." (command registration server.dll:0x6c490); public Source SDK game/server/util.cpp CC_Shake
#include "source2/client_command_args.h"
#include "source2/server_entity_index_lookup.h"

// src: public Source SDK shake.h ShakeCommand_t
enum ShakeCommand_t { SHAKE_START = 0 };
void UTIL_ScreenShake(const Vector& center, float amplitude, float frequency, float duration, float radius, ShakeCommand_t eCommand,
                      bool bAirShake); // src: server.dll:0x9894a0 (public SDK name and parameters)

// server.dll:0x8334f0
void CC_Shake(const CCommandContext& context, const CCommand& args) {
    CBasePlayer* pPlayer = UTIL_GetCommandClient();
    if (pPlayer)
        UTIL_ScreenShake(pPlayer->WorldSpaceCenter(), 25.0f, 150.0f, 1.0f, 750.0f, SHAKE_START, false);
}
