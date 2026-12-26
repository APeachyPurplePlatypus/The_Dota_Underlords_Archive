// src: str "nav_select_with_attribute", "%d areas added to selection\n"; public Source SDK 2013 game/server/nav_edit.cpp (the command of that name)
#include "source2/navlib_ext.h"
#include "source2/navlib_volumes.h"
#include "source2/client_command_args.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

// server.dll:0x9e22f0 (281 B)
void CC_Nav_SelectWithAttribute(const CCommandContext& context, const CCommand& args) {
    CNavMesh* mesh = g_pTheNavMesh;
    mesh->m_selectedSet.m_areas.RemoveAll();

    if (args.ArgC() != 2) {
        Msg("Usage: %s <attribute>\n", args[0]);
        return;
    }

    int count = 0;
    NavAttributeMask_t attribute = FindNavAttributeByName(args[1]);
    if (attribute.m_nMask) {
        for (int i = 0; i < mesh->m_areas.Count(); ++i) {
            CNavArea* area = mesh->m_areas[i];
            if (area->HasAttributes(attribute.m_nMask)) {
                g_pTheNavMesh->m_selectedSet.Add(area);
                ++count;
            }
        }
    } else {
        Msg("Unknown attribute '%s'", args[1]);
    }

    Msg("%d areas added to selection\n", count);
}
