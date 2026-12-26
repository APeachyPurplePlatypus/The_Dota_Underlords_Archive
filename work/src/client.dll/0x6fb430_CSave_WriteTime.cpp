// src: RTTI .?AVCSave@@ (ISave vtable client.dll:0xe51780 slots 56 and 57); Source SDK saverestore.cpp CSave::WriteTime
#include <float.h>
#include <math.h>

#include "source2/csave_block_ops.h"

#define ZERO_TIME ((FLT_MAX*-0.5))  // src: Source SDK saverestore.cpp
#define INVALID_TIME (FLT_MAX*-1.0) // src: Source SDK saverestore.cpp

void CSave::WriteTimeData(const float* data, int count) {
    int i;
    float tmp;

    for (i = 0; i < count; i++) {
        if (data[i] == 0.0) {
            tmp = ZERO_TIME;
        } else if (data[i] == INVALID_TIME || data[i] == FLT_MAX) {
            tmp = data[i];
        } else {
            tmp = data[i] - GetGameSaveRestoreInfoData()->m_flTime;
            if (fabsf(tmp) < 0.001)
                tmp = 0.001;
        }
        WriteByteData(&tmp, sizeof(float));
    }
}

void CSave::WriteTime(const char* pname, const float* data, int count) {
    int i;
    float tmp;

    WriteHeader(pname, sizeof(float) * count);
    for (i = 0; i < count; i++) {
        if (data[i] == 0.0) {
            tmp = ZERO_TIME;
        } else if (data[i] == INVALID_TIME || data[i] == FLT_MAX) {
            tmp = data[i];
        } else {
            tmp = data[i] - GetGameSaveRestoreInfoData()->m_flTime;
            if (fabsf(tmp) < 0.001)
                tmp = 0.001;
        }
        WriteByteData(&tmp, sizeof(float));
    }
}
