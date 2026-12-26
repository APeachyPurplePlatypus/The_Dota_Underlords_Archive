// src: disasm client.dll:0x64660, server.dll:0x94080 (both only in the initialiser table of their module, client.dll:0xc8a2c0, server.dll:0xc4d090)
// Static initialisation of mathlib with the default settings; the program's own MathLib_Init call may still follow.
#include "source2/tier1/tier1_mathlib_init.h"

// guess: names
static struct CMathLibStaticInit {
    CMathLibStaticInit() {
        if (!s_bMathLibInitialized) { // client.dll:0x111d038, server.dll:0x1255728
            MathLib_Init();
            s_bAllowReinit = true; // client.dll:0x111d039, server.dll:0x1255729
        }
    }
} s_MathLibStaticInit;
