// FUN_001920 (host.dll): file-scope dynamic initializer. Constructs one static
// object whose registration name is the string below, then tail-calls atexit
// with that object's destructor.
// src: str "diffcheck_playerslot"
//
//   constructor  FUN_002a2740  (this, name, data, flags = 0)
//   destructor   FUN_002cc020  (registered through atexit, FUN_002a85b4)

// Placeholder class: the constructor and destructor are the only recovered facts.
#include "source2/concommand_base.h"

// .rdata object at 0x33e6b0, passed as the data argument (type not recovered).
extern const char g_diffcheck_playerslot_data[];

static ConVar g_diffcheck_playerslot("diffcheck_playerslot", g_diffcheck_playerslot_data, 0);
