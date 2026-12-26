// FUN_0035d0 (server.dll): file-scope dynamic initializer. Constructs one static
// registration object whose name is the string below, then tail-calls atexit with
// that object's destructor.
// src: str "dac_ability_refcount_modifiers"
//
//   constructor  FUN_00bdaf10  (this, name, data, flags = 0x4000)
//   destructor   FUN_00c39510  (registered through atexit, FUN_00c01700)

// Placeholder class: the constructor and destructor are the only recovered facts.
#include "source2/concommand_base.h"

// .rdata object passed as the data argument (type not recovered).
extern const char g_dac_ability_refcount_modifiers_data[];

static ConVar g_dac_ability_refcount_modifiers("dac_ability_refcount_modifiers", g_dac_ability_refcount_modifiers_data, 0x4000);
