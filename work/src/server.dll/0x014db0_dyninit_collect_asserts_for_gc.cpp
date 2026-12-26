// FUN_014db0 (server.dll): file-scope dynamic initializer. Constructs one static
// ConVar-style registration object named "collect_asserts_for_gc" with flags 0x2002
// and a help string, then tail-calls atexit with its destructor.
// src: str "collect_asserts_for_gc"
//
//   constructor  FUN_00bdad60  (this, name, data, flags, help)
//   destructor   FUN_00c3a2c0  (registered through atexit, FUN_00c01700)
#include "source2/concommand_base.h"

extern const char g_collect_asserts_for_gc_data[];
static ConVar g_collect_asserts_for_gc("collect_asserts_for_gc", g_collect_asserts_for_gc_data, 0x2002, "Whether or not asserts should be collected for sending to the GC");
