// src: disasm client.dll:0x6b8c00, server.dll:0x0c7260 (211 B, twin); the callers pass the object they load, which is not read
// guess: name (converts a KeyValues3 scalar value to float based on its type tag)

#include <stdint.h>

#include "source2/tier1/kv3.h"

// client.dll:0x6b8c00 (211 B), server.dll:0x0c7260 (211 B)
void ConvertKV3ToFloat(void* pLoader, float* pOut, const KeyValues3* pVal) {
    uint8_t nType = pVal->GetType();
    if (nType == 2) {
        *pOut = static_cast<float>(pVal->m_bValue);
    } else if (nType == 3) {
        *pOut = static_cast<float>(pVal->m_nInt64);
    } else if (nType == 4) {
        *pOut = static_cast<float>(pVal->m_nValue);
    } else if (nType == 5) {
        *pOut = static_cast<float>(pVal->m_flDouble);
    } else if (nType == 6) {
        *pOut = static_cast<float>(V_atofloat64(pVal->GetString("")));
    } else {
        *pOut = 0.0f;
    }
}
