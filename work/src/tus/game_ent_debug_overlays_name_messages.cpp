// src: str "ent_name" (registered at server.dll:0x056580 -> 0x3ef4f0, 4ch 151 B),
//      str "ent_messages" (registered at server.dll:0x056bc0 -> 0x3f02c0, 4ch 151 B).
// Siblings of work/src/tus/game_ent_debug_overlays.cpp.

#include "include/game_ent_debug_overlays.h"

static inline CBaseEntity* LookupDebugOverlayHost() {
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

static constexpr uint64_t kOverlayEntNameBit = 0x0000000000000002ull;
static constexpr uint64_t kOverlayEntMessagesBit = 0x0000000000000010ull;

// src: str "ent_name" (server.dll:0x056580 -> 0x3ef4f0, 4ch 151 B)
void CC_Ent_Name(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayEntNameBit, 0.0f);
        return;
    }
    SetDebugBits(LookupDebugOverlayHost(), pszTarget, kOverlayEntNameBit, 0.0f);
}

// src: str "ent_messages" (server.dll:0x056bc0 -> 0x3f02c0, 4ch 151 B)
void CC_Ent_Messages(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayEntMessagesBit, 0.0f);
        return;
    }
    SetDebugBits(LookupDebugOverlayHost(), pszTarget, kOverlayEntMessagesBit, 0.0f);
}
