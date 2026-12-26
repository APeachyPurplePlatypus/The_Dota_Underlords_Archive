// src: str "prop_debug", "Toggle prop debug mode. If on, props will show colorcoded bounding boxes." (command registration
//      server.dll:0x61f8d); public Source SDK game/server/props.cpp CC_Prop_Debug
#include "source2/server_entity_iteration.h"
#include "source2/client_command_args.h"
#include "source2/entity_debug_game_system.h"

// server.dll:0x708e60
void CC_Prop_Debug(const CCommandContext& context, const CCommand& args) {
    for (CBaseEntity* pEntity = NextEnt(nullptr); pEntity != nullptr; pEntity = NextEnt(pEntity)) {
        CBaseProp* pProp = dynamic_cast<CBaseProp*>(pEntity);
        if (pProp)
            g_pEntityDebugGameSystem->ToggleDebugOverlayBits(pProp, OVERLAY_PROP_DEBUG);
    }
}
