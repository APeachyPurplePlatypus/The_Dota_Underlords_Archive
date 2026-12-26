// src: RTTI (.?AVCRecordingList@@ in client.dll:0x7c2fe0)
// Reconstructed CRecordingList::Remove.

#include "../../include/source2/client_recording_list.h"

void CRecordingList::Remove(int32_t nId) {
    int32_t nIndex = 0;
    while (nIndex < m_nCount) {
        if (m_pElements[nIndex] == nId) {
            if (nIndex != -1) {
                int32_t nMove = m_nCount - nIndex - 1;
                if (nMove > 0) {
                    memcpy(&m_pElements[nIndex], &m_pElements[nIndex + 1], static_cast<size_t>(nMove) * sizeof(int32_t));
                }
                --m_nCount;
            }
            return;
        }
        ++nIndex;
    }
}
