// src: disasm server.dll:0xb05870 / client.dll:0xa39ea0 (71 B x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/shared_misc_helpers_g13.h"

int32_t GetChoreoTimePropertyIndex(const char* pszPropertyName) { // src: server.dll:0xb05870, client.dll:0xa39ea0 (71 B)
    if (V_stricmp_fast(pszPropertyName, "playback_time") == 0) {
        return 0;
    }
    return (V_stricmp_fast(pszPropertyName, "shifted_time") == 0) ? 1 : -1;
}
