// Per-instance registration objects of module server.dll (cmd5): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

void FUN_0080e620(const CCommandContext& context, const CCommand& command);
void FUN_0082f270();

// src: str "commentary_finishnode" (dyninit rva 0x69650)
static ConCommand g_commentary_finishnode("commentary_finishnode", FUN_0080e620, nullptr, 0x0, nullptr);
// src: str "creditsdone" (dyninit rva 0x6c360)
static ConCommand g_creditsdone("creditsdone", FUN_0082f270, nullptr, 0x0, nullptr);
