// src: disasm server.dll / client.dll KeyValues3 scalar setters (3 pairs = 6 rows, exact-refs)
#include "source2/kv3_and_script_ops_g16.h"

void KeyValues3ScalarOps::SetInt64(int64_t nVal) {
    if (m_nTypeEx != 3) {
        ChangeType(3);
    }
    m_nInt64 = nVal;
}

void KeyValues3ScalarOps::SetBool(bool bVal) {
    if (m_nTypeEx != 2) {
        ChangeType(2);
    }
    m_bValue = bVal;
}

void KeyValues3ScalarOps::SetInt(int32_t nVal) {
    if (m_nTypeEx != 3) {
        ChangeType(3);
    }
    m_nInt64 = nVal;
}
