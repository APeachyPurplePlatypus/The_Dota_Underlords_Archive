// FUN_001ca0 (server.dll): file-scope dynamic initializer. Constructs one static
// registration object whose name is the string below, then tail-calls atexit with
// that object's destructor.
// src: str "hint_controller_use_hand_origin"
//
//   constructor  FUN_00bdaf10  (this, name, data, flags = 0x2000)
//   destructor   FUN_00c39040  (registered through atexit, FUN_00c01700)

#include "source2/concommand_base.h"

// .rdata object passed as the data argument (type not recovered).
extern const char g_hint_controller_use_hand_origin_data[];

static ConVar g_hint_controller_use_hand_origin("hint_controller_use_hand_origin", g_hint_controller_use_hand_origin_data, 0x2000);
