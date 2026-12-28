// src: str "nav_clear_attribute", "nav_mark_attribute", "Usage: %s <attribute>\n", "Unknown attribute '%s'";
//      public Source SDK 2013 game/server/nav_edit.cpp (CommandNavClearAttribute / CommandNavMarkAttribute)
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/server_nav_editor.h"
#include "source2/navlib_ext.h"
#include "source2/client_command_args.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

template <typename Functor> inline bool CNavEditor::ForAllSelectedAreas(Functor& func) { // public Source SDK nav_mesh.h
    if (m_pNavMesh->m_selectedSet.m_areas.Count() == 0) {
        if (m_selectedArea) {
            if (func(m_selectedArea) == false)
                return false;
        }
    } else {
        for (CNavArea* area : m_pNavMesh->m_selectedSet.m_areas) {
            if (func(area) == false)
                return false;
        }
    }
    return true;
}

// server.dll:0x9e2100 (247 B)
void CC_Nav_ClearAttribute(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() != 2) {
        Msg("Usage: %s <attribute>\n", args[0]);
        return;
    }

    NavAttributeMask_t attribute = FindNavAttributeByName(args[1]);
    if (attribute.m_nMask) {
        auto clearAttr = [attribute](CNavArea* area) {
            area->SetAttributes(area->GetAttributes() & ~attribute.m_nMask);
            return true;
        };
        CNavMesh* mesh = g_pTheNavMesh;
        static_cast<CNavEditor*>(mesh->m_pNavEditor)->ForAllSelectedAreas(clearAttr);
        mesh->m_selectedSet.m_areas.RemoveAll();
    } else {
        Msg("Unknown attribute '%s'", args[1]);
    }
}

// server.dll:0x9e2200 (233 B)
void CC_Nav_MarkAttribute(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() != 2) {
        Msg("Usage: %s <attribute>\n", args[0]);
        return;
    }

    NavAttributeMask_t attribute = FindNavAttributeByName(args[1]);
    if (attribute.m_nMask) {
        auto markAttr = [attribute](CNavArea* area) {
            area->SetAttributes(area->GetAttributes() | attribute.m_nMask);
            return true;
        };
        CNavMesh* mesh = g_pTheNavMesh;
        static_cast<CNavEditor*>(mesh->m_pNavEditor)->ForAllSelectedAreas(markAttr);
        mesh->m_selectedSet.m_areas.RemoveAll();
    } else {
        Msg("Unknown attribute '%s'", args[1]);
    }
}
