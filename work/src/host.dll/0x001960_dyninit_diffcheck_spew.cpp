// FUN_001960 (host.dll): file-scope dynamic initializer. Constructs one static
// registration object with a help string, then tail-calls atexit with its destructor.
// src: str "diffcheck_spew"
//
//   constructor  FUN_002a26c0  (this, name, data, flags = 0, help)
//   destructor   FUN_002cc030  (registered through atexit, FUN_002a85b4)

#include "source2/concommand_base.h"

// .rdata object at 0x33e774, shared with the sibling registration at 0x003340.
extern const char g_diffcheck_common_data[];

static ConVar g_diffcheck_spew("diffcheck_spew", g_diffcheck_common_data, 0, "Actually show diffcheck results.");
