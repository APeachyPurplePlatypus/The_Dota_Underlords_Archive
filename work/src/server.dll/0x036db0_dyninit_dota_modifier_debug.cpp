// FUN_036db0 (server.dll): file-scope dynamic initializer. Constructs one static

// then tail-calls atexit with its destructor.
// src: str "dota_modifier_debug"
#include "source2/concommand_base.h"

extern const char g_dota_modifier_debug_data[];
static ConVar g_dota_modifier_debug("dota_modifier_debug", g_dota_modifier_debug_data, 0x6000);
