// src: disasm server.dll:0x20f080 (397 B, LoadKV3FloatVector);
//      declared in work/include/source2/dac_kv3_special_loaders.h;
//      reuses tier1/kv3.h, tier1/tier1_kv3_float_ops.h, and tier1/utlvector.h.
#include <stdint.h>
#include "source2/dac_kv3_special_loaders.h"
#include "source2/tier1/tier1_kv3_float_ops.h"

template <>
int CUtlVector<float>::AddMultipleToTail(int num);

static float ReadKV3ScalarFloat(const KeyValues3* pKV) {
    uint8_t nType = pKV->GetType();
    if (nType == 2) {
        return static_cast<float>(pKV->m_bValue);
    }
    if (nType == 3) {
        return static_cast<float>(pKV->m_nInt64);
    }
    if (nType == 4) {
        return static_cast<float>(pKV->m_nValue);
    }
    if (nType == 5) {
        return static_cast<float>(pKV->m_flDouble);
    }
    if (nType == 6) {
        return static_cast<float>(V_atofloat64(pKV->GetString("")));
    }
    return 0.0f;
}

void LoadKV3FloatVector(CUtlVector<float>& out, const KeyValues3* pKV) {
    if (!pKV) {
        out.RemoveAll();
        return;
    }
    if (pKV->GetType() == 8) {
        out.SetCountNonDestructively(pKV->GetArrayElementCount());
        static_cast<const KeyValues3FloatExt*>(pKV)->ReadFloatArray(
            pKV->GetArrayElementCount(), out.Base());
        return;
    }
    out.SetCountNonDestructively(1);
    out[0] = ReadKV3ScalarFloat(pKV);
}
