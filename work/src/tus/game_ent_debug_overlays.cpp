// src: verified against server.dll:0x3ef600, 0x3ef760, 0x3efe60, 0x3eff00, 0x3effa0,
//                       0x3f0040, 0x3f00e0, 0x3f0180, 0x3f0220 (9 roots, 36 .pdata rows, 1,372 B) via /GL + /LTCG.
// Canonical recipe: 14.29.30037 --profile valve -- /GL /fp:fast /Iwork/include.

#include "include/game_ent_debug_overlays.h"

static inline CBaseEntity* LookupExtendedOverlayHost() {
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

// 1. ToggleEntMessages (server.dll:0x3ef600, 4ch 151 B)
void CEntityDebugOverlayExtendedCommands::ToggleEntMessages(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayMessageBit, 0.0f);
        return;
    }
    SetDebugBits(LookupExtendedOverlayHost(), pszTarget, kOverlayMessageBit, 0.0f);
}

// 2. ToggleEntMessagesRadius (server.dll:0x3ef760, 4ch 156 B)
void CEntityDebugOverlayExtendedCommands::ToggleEntMessagesRadius(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayMessageBit, 256.0f);
        return;
    }
    SetDebugBits(LookupExtendedOverlayHost(), pszTarget, kOverlayMessageBit, 256.0f);
}

// 3. ToggleEntBones (server.dll:0x3efe60, 4ch 151 B)
void CEntityDebugOverlayExtendedCommands::ToggleEntBones(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayBoneBit, 0.0f);
        return;
    }
    SetDebugBits(LookupExtendedOverlayHost(), pszTarget, kOverlayBoneBit, 0.0f);
}

// 4. ToggleEntHitboxes (server.dll:0x3eff00, 4ch 155 B)
void CEntityDebugOverlayExtendedCommands::ToggleEntHitboxes(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayHitboxBit, 0.0f);
        return;
    }
    SetDebugBits(LookupExtendedOverlayHost(), pszTarget, kOverlayHitboxBit, 0.0f);
}

// 5. ToggleEntName (server.dll:0x3effa0, 4ch 151 B)
void CEntityDebugOverlayExtendedCommands::ToggleEntName(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayNameBit, 0.0f);
        return;
    }
    SetDebugBits(LookupExtendedOverlayHost(), pszTarget, kOverlayNameBit, 0.0f);
}

// 6. ToggleEntPivot (server.dll:0x3f0040, 4ch 151 B)
void CEntityDebugOverlayExtendedCommands::ToggleEntPivot(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayPivotBit, 0.0f);
        return;
    }
    SetDebugBits(LookupExtendedOverlayHost(), pszTarget, kOverlayPivotBit, 0.0f);
}

// 7. ToggleEntSkeleton (server.dll:0x3f00e0, 4ch 151 B)
void CEntityDebugOverlayExtendedCommands::ToggleEntSkeleton(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlaySkeletonBit, 0.0f);
        return;
    }
    SetDebugBits(LookupExtendedOverlayHost(), pszTarget, kOverlaySkeletonBit, 0.0f);
}

// 8. ToggleEntAttachments (server.dll:0x3f0180, 4ch 155 B)
void CEntityDebugOverlayExtendedCommands::ToggleEntAttachments(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayAttachmentBit, 0.0f);
        return;
    }
    SetDebugBits(LookupExtendedOverlayHost(), pszTarget, kOverlayAttachmentBit, 0.0f);
}

// 9. ToggleEntViewOffset (server.dll:0x3f0220, 4ch 151 B)
void CEntityDebugOverlayExtendedCommands::ToggleEntViewOffset(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszTarget = args.Arg(1);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        SetDebugBits(nullptr, pszTarget, kOverlayViewOffsetBit, 0.0f);
        return;
    }
    SetDebugBits(LookupExtendedOverlayHost(), pszTarget, kOverlayViewOffsetBit, 0.0f);
}
