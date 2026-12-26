// Per-instance registration objects of module server.dll (convar): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>.

#include "source2/concommand_base.h"

// src: str "sv_unlockedchapters" (dyninit rva 0x6f500)
static ConVar g_sv_unlockedchapters("sv_unlockedchapters", "1", 0x80);
