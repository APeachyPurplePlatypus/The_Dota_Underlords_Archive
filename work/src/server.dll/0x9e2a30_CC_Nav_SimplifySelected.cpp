// src: str "nav_simplify_selected" (command registration names it); public Source SDK game/server/nav_simplify.cpp
//      CommandNavSimplifySelected
#include "source2/server_nav_concommands.h"

using namespace ServerNavCmdDetail;

// server.dll:0x9e2a30
void CC_Nav_SimplifySelected(const CCommandContext& context, const CCommand& args) {
    if (!IsCommandIssuedByServerAdmin() || g_pNavEngineServer->IsDedicatedServer())
        return;
    int nSelectedCount = g_pNavMesh->m_nSelectedCount;
    if (nSelectedCount == 0) {
        Msg("nav_simplify_selected only works on the selected set\n");
        return;
    }
    if (g_pNavMesh->m_pGen) {
        if (CNavGeneratorAAQuad* pGenerator = dynamic_cast<CNavGeneratorAAQuad*>(g_pNavMesh->m_pGen))
            pGenerator->SimplifySelectedAreas();
    }
    Msg("%d areas simplified - %d remain\n", nSelectedCount, g_pNavMesh->m_nSelectedCount);
}
