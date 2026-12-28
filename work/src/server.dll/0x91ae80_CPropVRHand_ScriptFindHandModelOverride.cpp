// src: str "ScriptFindHandModelOverride" in the class description server.dll:0x91da10; RTTI .?AVCPropVRHand@@.
#define GAME_DLL
#include "source2/server_prop_vr_hand.h"
#include "source2/server_entity_handle_lookup.h"
#include "include/entity_script_instance.h"

// server.dll:0x91ae80 (151 B)
HSCRIPT CPropVRHand::ScriptFindHandModelOverride(const char* pModelName) {
    int nOverride = FindHandModelOverride(pModelName);
    if (!m_hAttachments.IsValidIndex(nOverride))
        return nullptr;

    CBaseEntity* pOverride = EntityInstanceFromHandle(g_pEntityList, m_hAttachments[nOverride]);
    return reinterpret_cast<HSCRIPT>(CEntityInstance_GetScriptInstanceOrNull(pOverride));
}
