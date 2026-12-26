// src: str "nav_set_place_mode" (command registration server.dll:0x8ba30); public Source SDK game/server/nav_mesh.cpp
//      CommandNavSetPlaceMode
#include "source2/server_nav_concommands.h"

using namespace ServerNavCmdDetail;

// server.dll:0x9e1a30
void CC_Nav_SetPlaceMode(const CCommandContext& context, const CCommand& args) {
    if (!IsCommandIssuedByServerAdmin())
        return;
    bool bOn = true;
    if (args.ArgC() == 2)
        bOn = V_atoi(args[1]) != 0;
    if (bOn != g_pNavMesh->m_pEditor->IsEditMode(CNavEditorContext::PLACE_PAINTING))
        g_pNavMesh->m_pEditor->CommandNavTogglePlaceMode();
}
