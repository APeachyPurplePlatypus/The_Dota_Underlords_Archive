// src: host.dll:0x1b1020
// Reconstructed Source 2 Translation Unit: KeyValues3 float-vector reader.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1/tier1_kv3_float_ops.h"

static inline float KV3_GetFloatScalar(const KeyValues3* pKV) {
    uint8_t t = pKV->GetType();
    if (t == 2) return static_cast<float>(pKV->m_bValue);
    if (t == 3) return static_cast<float>(pKV->m_nInt64);
    if (t == 4) return static_cast<float>(pKV->m_nValue);
    if (t == 5) return static_cast<float>(pKV->m_flDouble);
    if (t == 6) return static_cast<float>(V_atofloat64(pKV->GetStringWithDefault("")));
    return 0.0f;
}

void KV3_ReadFloatVector(CUtlVectorFloatExt* pOut, const KeyValues3FloatExt* pKV) {
    if (!pKV) {
        pOut->m_Size = 0;
        return;
    }
    if (pKV->GetType() == 8) {
        pOut->SetCount(pKV->GetArrayElementCount());
        pKV->ReadFloatArray(pKV->GetArrayElementCount(), pOut->m_Memory.m_pMemory);
        return;
    }
    pOut->SetCount(1);
    pOut->m_Memory.m_pMemory[0] = KV3_GetFloatScalar(pKV);
}
