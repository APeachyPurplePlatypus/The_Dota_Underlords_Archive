// client.dll: file-scope dynamic initializers of the two inherited panorama style properties
// ("color", "line-height"); each constructs one static panorama::CStylePropertyFactory with
// bInherited = true (the non-inherited siblings pass false).
// src: str "color" (client.dll:0x06d050), str "line-height" (client.dll:0x06d1d0)
// The callbacks are unnamed .text functions (FUN_<rva>). The default and destroy slots hold one
// address folded by the linker (0x074100), so the second slot is a separate function FUN_074100_b.

#include "include/w221_style_property_factory.h"

void FUN_074100();   // src: FUN_074100
void FUN_074100_b(); // src: FUN_074100 (identical code folded)
void FUN_356ca0();   // src: FUN_356ca0
void FUN_b51be0();   // src: FUN_b51be0
void FUN_b4ff60();   // src: FUN_b4ff60
void FUN_b51d10();   // src: FUN_b51d10
void FUN_b50190();   // src: FUN_b50190

// src: str "color" (dyninit client.dll:0x06d050, object client.dll:0x11229b8)
static panorama::CStylePropertyFactory g_StylePropertyFactory_color(
    "color", (void*)FUN_b51be0, (void*)FUN_b4ff60, (void*)FUN_356ca0, (void*)FUN_074100, (void*)FUN_074100_b, true);

// src: str "line-height" (dyninit client.dll:0x06d1d0, object client.dll:0x1122710)
static panorama::CStylePropertyFactory g_StylePropertyFactory_line_height(
    "line-height", (void*)FUN_b51d10, (void*)FUN_b50190, (void*)FUN_356ca0, (void*)FUN_074100, (void*)FUN_074100_b, true);
