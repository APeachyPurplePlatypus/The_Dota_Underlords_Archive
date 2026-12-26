#pragma once
// src: host.dll:0x1b0f70, 0x1b1020; server.dll:0xc71b0; client.dll:0x6b8d30
// Source 2 KeyValues3 scalar float accessor and float-vector reader (reuses frozen kv3.h read-only).

#include "kv3.h"

struct KeyValues3FloatExt : public KeyValues3 {
    void ReadFloatArray(int nCount, float* pOut) const;
};

struct CUtlVectorFloatExt : public CUtlVectorKV3<float> {
    void SetCount(int nCount);
};

float KV3_GetFloat(const KeyValues3* pKV);
void KV3_ReadFloatVector(CUtlVectorFloatExt* pOut, const KeyValues3FloatExt* pKV);
