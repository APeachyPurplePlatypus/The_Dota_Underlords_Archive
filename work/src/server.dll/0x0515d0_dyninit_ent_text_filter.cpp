// FUN_0515d0 (server.dll): file-scope dynamic initializer. Constructs one static
// ConVar-style registration object named "ent_text_filter" with a help string and
// 64-bit flags 0x4000, then tail-calls atexit with its destructor.
// src: str "ent_text_filter"
//
//   constructor  FUN_00bda840  (this, name, data, help, flags, callback = 0)
//   destructor   FUN_00c3cab0  (registered through atexit, FUN_00c01700)

#include "source2/concommand_base.h"

void FUN_003a8ec0(const CCommandContext& context, const CCommand& command);
extern const char g_ent_text_filter_help[];

static ConCommand g_ent_text_filter("ent_text_filter", FUN_003a8ec0, g_ent_text_filter_help, 0x4000, nullptr);
