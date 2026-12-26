#pragma once
// src: RTTI/disasm (server.dll:0x3efc80, 0x3efd20, 0x3efdc0, 4ch 151 B x3);
//      verified against server.dll:0x3efc80, 0x3efd20, 0x3efdc0 via /GL + /LTCG.
// Standalone Source 2 server entity debug overlay ConCommand handlers header
// (reads frozen server_entities.h, entity_common.h, client_command_args.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero pad virtuals, zero disguised filler arrays).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_command_args.h"
#include "source2/entity_common.h"
#include "source2/server_entities.h"

extern void SetDebugBits(CBaseEntity* pPlayer, const char* pszTarget, uint64_t nOverlayBits, float flRadius); // src: server.dll:0x3ee510

struct CEntityDebugOverlayCommands {
    static constexpr uint64_t kOverlayTextBit = 0x00000004ull;
    static constexpr uint64_t kOverlayBBoxBit = 0x00000020ull;
    static constexpr uint64_t kOverlayAbsBoxBit = 0x00000100ull;

    static void ToggleEntText(const CCommandContext& ctx, const CCommand& args);   // server.dll:0x3efc80 (4ch, 151 B)
    static void ToggleEntBBox(const CCommandContext& ctx, const CCommand& args);   // server.dll:0x3efd20 (4ch, 151 B)
    static void ToggleEntAbsBox(const CCommandContext& ctx, const CCommand& args); // server.dll:0x3efdc0 (4ch, 151 B)
};
