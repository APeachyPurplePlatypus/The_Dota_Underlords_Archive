#pragma once
// src: RTTI/disasm (server.dll:0x3ef600, 0x3ef760, 0x3efe60, 0x3eff00, 0x3effa0, 0x3f0040, 0x3f00e0, 0x3f0180, 0x3f0220);
//      verified against server.dll (9 roots, 36 .pdata rows, 1,372 B) via /GL + /LTCG.
// Standalone Source 2 server entity debug overlay ConCommand handlers header
// (lives under work/src/tus/include/; reads frozen server_entities.h, entity_common.h,
//  client_command_args.h 100% read-only; zero frozen-header edits, zero shadow structs,
//  zero pad virtuals, zero disguised filler arrays).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_command_args.h"
#include "source2/entity_common.h"
#include "source2/server_entities.h"

extern void SetDebugBits(CBaseEntity* pPlayer, const char* pszTarget, uint64_t nOverlayBits, float flRadius); // src: server.dll:0x3ee510

struct CEntityDebugOverlayExtendedCommands {
    static constexpr uint64_t kOverlayMessageBit = 0x0000000000000001ull;
    static constexpr uint64_t kOverlayNameBit = 0x0000000000000008ull;
    static constexpr uint64_t kOverlayPivotBit = 0x0000000000000800ull;
    static constexpr uint64_t kOverlaySkeletonBit = 0x0000000000004000ull;
    static constexpr uint64_t kOverlayViewOffsetBit = 0x0000000000020000ull;
    static constexpr uint64_t kOverlayBoneBit = 0x0000000000040000ull;
    static constexpr uint64_t kOverlayHitboxBit = 0x0000000800000000ull;
    static constexpr uint64_t kOverlayAttachmentBit = 0x0000001000000000ull;

    static void ToggleEntMessages(const CCommandContext& ctx, const CCommand& args);       // server.dll:0x3ef600 (4ch, 151 B)
    static void ToggleEntMessagesRadius(const CCommandContext& ctx, const CCommand& args); // server.dll:0x3ef760 (4ch, 156 B)
    static void ToggleEntBones(const CCommandContext& ctx, const CCommand& args);          // server.dll:0x3efe60 (4ch, 151 B)
    static void ToggleEntHitboxes(const CCommandContext& ctx, const CCommand& args);       // server.dll:0x3eff00 (4ch, 155 B)
    static void ToggleEntName(const CCommandContext& ctx, const CCommand& args);           // server.dll:0x3effa0 (4ch, 151 B)
    static void ToggleEntPivot(const CCommandContext& ctx, const CCommand& args);          // server.dll:0x3f0040 (4ch, 151 B)
    static void ToggleEntSkeleton(const CCommandContext& ctx, const CCommand& args);       // server.dll:0x3f00e0 (4ch, 151 B)
    static void ToggleEntAttachments(const CCommandContext& ctx, const CCommand& args);    // server.dll:0x3f0180 (4ch, 155 B)
    static void ToggleEntViewOffset(const CCommandContext& ctx, const CCommand& args);     // server.dll:0x3f0220 (4ch, 151 B)
};
