// src: client.dll; public SDK game/client/view.cpp (CON_COMMAND_MEMBER_F( CViewRender, "screenfademinsize", OnScreenFadeMinSize,
//      "Modify global screen fade min size in pixels" ) and the same for "screenfademaxsize"); registered by 0x39570. Area game.
#include <stdlib.h>

#include "source2/client_command_args.h"
#include "source2/client_viewrender.h"

// client.dll:0x8ab1d0
void CViewRender::OnScreenFadeMinSize(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 2) {
        return;
    }
    m_flScreenFadeMinSize = atof(args[1]) * 1000.0;
}

// client.dll:0x8ab210
void CViewRender::OnScreenFadeMaxSize(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 2) {
        return;
    }
    m_flScreenFadeMaxSize = atof(args[1]) * 1000.0;
}
