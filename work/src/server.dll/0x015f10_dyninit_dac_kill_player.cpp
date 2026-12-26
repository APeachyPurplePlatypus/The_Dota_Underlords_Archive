// FUN_015f10 (server.dll): file-scope dynamic initializer. Constructs one static
// ConCommand-style registration object named "dac_kill_player" with a help string,
// zero flags and no callback, then tail-calls atexit with its destructor.
// src: str "dac_kill_player"
//
//   constructor  FUN_00bda840  (this, name, data, help, flags, callback = 0)
//   destructor   FUN_00c3a8c0  (registered through atexit, FUN_00c01700)

#include "source2/concommand_base.h"

void FUN_001a42d0(const CCommandContext& context, const CCommand& command);
extern const char g_dac_kill_player_help[];

static ConCommand g_dac_kill_player("dac_kill_player", FUN_001a42d0, g_dac_kill_player_help, 0, nullptr);
