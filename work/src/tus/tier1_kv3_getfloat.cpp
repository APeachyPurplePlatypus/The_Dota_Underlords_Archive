// src: host.dll:0x1b0f70, server.dll:0xc71b0, client.dll:0x6b8d30
// Reconstructed Source 2 Translation Unit: KeyValues3 scalar float accessor (3-DLL shared).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`).

#include "source2/tier1/tier1_kv3_float_ops.h"

float KV3_GetFloat(const KeyValues3* pKV) {
    uint8_t t = pKV->GetType();
    if (t == 2) return static_cast<float>(pKV->m_bValue);
    if (t == 3) return static_cast<float>(pKV->m_nInt64);
    if (t == 4) return static_cast<float>(pKV->m_nValue);
    if (t == 5) return static_cast<float>(pKV->m_flDouble);
    if (t == 6) return static_cast<float>(V_atofloat64(pKV->GetStringWithDefault("")));
    return 0.0f;
}
