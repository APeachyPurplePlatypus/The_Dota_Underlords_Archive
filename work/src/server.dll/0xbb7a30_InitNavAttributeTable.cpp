// src: server.dll:0xbb7a30 (2,189 B, 3 chunks); str "CROUCH", "JUMP", "PRECISE", "NO_JUMP",
//      "AVOID", "STAIRS", "NO_MERGE", "OBSTACLE_TOP", "CLIFF";
//      companion to FindNavAttributeByName (0xbb8460) and NavAttributeAutocomplete (0xbb84f0).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include.

#include "source2/navlib_ext.h"

// src: server.dll:0xbb7a30 (2,189 B, 3 chunks); guess: name
void InitNavAttributeTable() {
    if (g_NavAttributes.Count() != 0) {
        return;
    }

    g_NavAttributes.AddToTail({ "CROUCH", 0x1 });
    g_NavAttributes.AddToTail({ "JUMP", 0x2 });
    g_NavAttributes.AddToTail({ "PRECISE", 0x4 });
    g_NavAttributes.AddToTail({ "NO_JUMP", 0x8 });
    g_NavAttributes.AddToTail({ "AVOID", 0x80 });
    g_NavAttributes.AddToTail({ "STAIRS", 0x1000 });
    g_NavAttributes.AddToTail({ "NO_MERGE", 0x2000 });
    g_NavAttributes.AddToTail({ "OBSTACLE_TOP", 0x4000 });
    g_NavAttributes.AddToTail({ "CLIFF", 0x8000 });
}
