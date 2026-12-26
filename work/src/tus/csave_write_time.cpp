// src: RTTI (.?AVCSave@@ in client.dll & server.dll);
//      reads frozen source2/csave_writer.h & source2/entity2saverestore.h via source2/csave_time_ops.h.
// Source 2 CSave::WriteTime (client.dll:0x6fb430, 287 B, chained: 0x6fb430 + 0x6fb461 + 0x6fb53d).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include <float.h>
#include <math.h>

#include "source2/csave_time_ops.h"

#define SAVE_ZERO_TIME    (FLT_MAX * -0.5)
#define SAVE_INVALID_TIME (FLT_MAX * -1.0)

// client.dll:0x6fb430 (287 B, chained)
void CSaveTimeOps::WriteTime(const char* pname, const float* data, int32_t count) {
    float tmp;
    WriteHeader(pname, static_cast<int32_t>(sizeof(float)) * count);
    for (int32_t i = 0; i < count; ++i) {
        if (data[i] == 0.0) {
            tmp = SAVE_ZERO_TIME;
        } else if (data[i] == SAVE_INVALID_TIME || data[i] == FLT_MAX) {
            tmp = data[i];
        } else {
            const CGameSaveRestoreInfo* pGameInfo = static_cast<const CGameSaveRestoreInfo*>(m_pSymbolTable);
            tmp = data[i] - pGameInfo->m_flTime;
            if (fabsf(tmp) < 0.001) {
                tmp = 0.001;
            }
        }
        WriteByteData(&tmp, sizeof(float));
    }
}
