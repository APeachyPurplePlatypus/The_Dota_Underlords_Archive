// CEntityKeyValues: destruction and removal of keys.
// src: server.dll:0xb367a0, 0xb38120, 0xb38220; client.dll:0xa61bf0, 0xa62800, 0xa62900

#include "../../include/source2/entity_common.h"

CEntityKeyValues::~CEntityKeyValues() { ReleaseAllComplexKeys(); }

void CEntityKeyValues::RemoveAllKeys() {
    if (m_nLockCount > 0) {
        return;
    }
    m_Keys.Purge();
    m_Values.Purge();
    ReleaseAllComplexKeys();
}

// Removed keys are replaced by the last one.
void CEntityKeyValues::RemoveKeysOfType(int nFieldType) {
    if (m_nLockCount > 0) {
        return;
    }
    for (int i = m_Keys.Count() - 1; i >= 0; --i) {
        if (m_Values[i].m_nType == nFieldType) {
            int nLast = m_Keys.Count() - 1;
            m_Keys[i] = m_Keys[nLast];
            KeyValueInfo_t* pValues = m_Values.Base();
            pValues[i] = pValues[nLast];
            m_Keys.RemoveMultipleFromTail(1);
            m_Values.RemoveMultipleFromTail(1);
        }
    }
}
