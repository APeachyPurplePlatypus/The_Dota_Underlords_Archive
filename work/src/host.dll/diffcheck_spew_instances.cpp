// Per-instance registration objects of module host.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "diffcheck_spew_diff_only" (dyninit rva 0x19a0)
static ConVar g_diffcheck_spew_diff_only("diffcheck_spew_diff_only", "0", 0x0, "Show diff only.");
// src: str "diffcheck_spew_diff_filter" (dyninit rva 0x19e0)
static ConVar g_diffcheck_spew_diff_filter("diffcheck_spew_diff_filter", "", 0x0, "Show diff with matching filter substring only.");
// src: str "diffcheck" (dyninit rva 0x1a20)
static ConVar g_diffcheck("diffcheck", "1", 0x0, "Activate diffcheck system.");
