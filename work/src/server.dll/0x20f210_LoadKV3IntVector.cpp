// src: disasm server.dll:0x20f210 (299 B, LoadKV3IntVector);
//      declared in work/include/source2/dac_kv3_special_loaders.h;
//      reuses tier1/kv3.h and tier1/utlvector.h.
#include <stdint.h>
#include "source2/dac_kv3_special_loaders.h"

template <>
int CUtlVector<int32_t>::InsertMultipleBefore(int elem, int num);

struct KeyValues3IntExt : public KeyValues3 {
    void ReadIntArray(int nCount, int32_t* pOut) const; // src: server.dll:0xb5f450
};

static int32_t ReadKV3ScalarInt(const KeyValues3* pKV) {
    uint8_t nType = pKV->GetType();
    if (nType == 2) {
        return static_cast<int32_t>(pKV->m_bValue);
    }
    if (nType == 3) {
        return static_cast<int32_t>(pKV->m_nInt64);
    }
    if (nType == 4) {
        return static_cast<int32_t>(pKV->m_nValue);
    }
    if (nType == 5) {
        return static_cast<int32_t>(pKV->m_flDouble);
    }
    if (nType == 6) {
        return static_cast<int32_t>(V_atofloat64(pKV->GetString("")));
    }
    return 0;
}

void LoadKV3IntVector(CUtlVector<int32_t>& out, const KeyValues3* pKV) {
    if (!pKV) {
        out.RemoveAll();
        return;
    }
    if (pKV->GetType() == 8) {
        out.SetCountNonDestructively(pKV->GetArrayElementCount());
        static_cast<const KeyValues3IntExt*>(pKV)->ReadIntArray(
            pKV->GetArrayElementCount(), out.Base());
        return;
    }
    out.SetCountNonDestructively(1);
    out[0] = ReadKV3ScalarInt(pKV);
}
