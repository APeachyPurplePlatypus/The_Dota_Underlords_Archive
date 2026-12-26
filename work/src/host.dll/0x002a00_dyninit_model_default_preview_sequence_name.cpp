// FUN_002a00 (host.dll): file-scope dynamic initializer. Constructs one static
// object whose registration name is the string below (flags = 0x80), then
// tail-calls atexit with that object's destructor.
// src: str "model_default_preview_sequence_name"
//
//   constructor  FUN_002a2740  (this, name, data, flags)
//   destructor   FUN_002cc2e0  (registered through atexit, FUN_002a85b4)

// Placeholder class: the constructor and destructor are the only recovered facts.
#include "source2/concommand_base.h"

// .rdata object at 0x30c068, passed as the data argument (type not recovered).
extern const char g_model_default_preview_sequence_name_data[];

static ConVar g_model_default_preview_sequence_name("model_default_preview_sequence_name", g_model_default_preview_sequence_name_data, 0x80);
