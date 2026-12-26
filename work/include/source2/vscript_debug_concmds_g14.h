#pragma once
// src: disasm server.dll:0x40dbf0, 0x40dc80, 0x40dd10, 0x40dda0, 0x40de30, 0x40dec0 (136 B x6),
//             server.dll:0x40df50, 0x40e000, 0x40e0b0, 0x40e160 (167 B x4),
//             server.dll:0x40e800 (143 B),
//             and client.dll twins 0x2ccfc0..0x2cd530, 0x2cdc20 (11 pairs = 22 rows);
//      reads frozen source2/vscript_concmd_g13.h & source2/tier1/kv3_textparser.h read-only.
// Canonical Source 2 VScript debug console command handlers header.

#include "source2/vscript_concmd_g13.h"
#include "source2/tier1/kv3_textparser.h"

void CC_VScript_DebugAddWatch(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugRemoveWatch(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugAddWatchPattern(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugRemoveWatchPattern(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugAddTextFilter(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugRemoveTextFilter(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugAddTrace(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugRemoveTrace(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugAddTraceExpr(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_DebugRemoveTraceExpr(const CCommandContext& ctx, const CCommand& args);
void CC_VScript_Help(const CCommandContext& ctx, const CCommand& args);
