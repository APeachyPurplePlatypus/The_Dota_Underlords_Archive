// src: verified against server.dll:0x3efc80, 0x3efd20, 0x3efdc0 (4ch 151 B x3) via /GL + /LTCG.
// Canonical recipe: 14.29.30037 --profile valve -- /GL /fp:fast /Iwork/include.

#include "source2/game_ent_debug_cmds_p27.h"

static inline CBaseEntity* LookupListenServerEntity() {
    CEntityIdentity* pChunk = g_pEntitySystem->m_EntityList.m_pIdentityChunks[0];
    if (pChunk) {
        CEntityIdentity* pId = pChunk + 1;
        if (pId && (pId->m_EHandle & CBaseHandle::ENT_ENTRY_MASK) == 1u) {
            CBaseEntity* pEnt = pId->m_pInstance;
            if (pEnt) {
                return pEnt->IsPlayer() ? pEnt : nullptr;
            }
        }
    }
    return nullptr;
}

// 1. CEntityDebugOverlayCommands::ToggleEntText (server.dll:0x3efc80, 4ch 151 B)
void CEntityDebugOverlayCommands::ToggleEntText(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayTextBit, 0.0f);
        return;
    }
    SetDebugBits(LookupListenServerEntity(), pszTarget, kOverlayTextBit, 0.0f);
}

// 2. CEntityDebugOverlayCommands::ToggleEntBBox (server.dll:0x3efd20, 4ch 151 B)
void CEntityDebugOverlayCommands::ToggleEntBBox(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayBBoxBit, 0.0f);
        return;
    }
    SetDebugBits(LookupListenServerEntity(), pszTarget, kOverlayBBoxBit, 0.0f);
}

// 3. CEntityDebugOverlayCommands::ToggleEntAbsBox (server.dll:0x3efdc0, 4ch 151 B)
void CEntityDebugOverlayCommands::ToggleEntAbsBox(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayAbsBoxBit, 0.0f);
        return;
    }
    SetDebugBits(LookupListenServerEntity(), pszTarget, kOverlayAbsBoxBit, 0.0f);
}
