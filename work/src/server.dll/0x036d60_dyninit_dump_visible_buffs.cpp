// FUN_036d60 (server.dll): file-scope dynamic initializer. Constructs one static
// ConCommand-style registration object named "dump_visible_buffs" with a help string
// and flags 0x4004, then tail-calls atexit with its destructor.
// src: str "dump_visible_buffs"
//
//   constructor  FUN_00bda9f0  (this, name, data, help, flags, callback = 0)
//   destructor   FUN_00c3ba30  (registered through atexit, FUN_00c01700)

#include "source2/concommand_base.h"

void FUN_002a54c0();
extern const char g_dump_visible_buffs_help[];

static ConCommand g_dump_visible_buffs("dump_visible_buffs", FUN_002a54c0, g_dump_visible_buffs_help, 0x4004, nullptr);
