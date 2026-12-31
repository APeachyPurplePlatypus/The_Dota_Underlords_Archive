#include "source2/tier1/utlbuffer.h"

// src: client.dll:0x5b7630 out-of-line CUtlBuffer::PutTabs copy; the header's inline
// PutTabs would be expanded under /Ob3, the shipped code calls the out-of-line copy.
void CUtlBufferPutTabsOutofLine(CUtlBuffer* pBuf);

// src: client.dll:0x5b9620 out-of-line CUtlBuffer::PutTypeBin<char> copy.
void CUtlBufferPutTypeBinCharOutofLine(CUtlBuffer* pBuf, char value);

void CUtlBuffer::PutString(const char* pString) {
    if (!IsText()) {
        if (pString) {
            // Not text? append a null at the end.
            int nLen = (int)strlen(pString) + 1;
            Put(pString, nLen * sizeof(char));
            return;
        } else {
            CUtlBufferPutTypeBinCharOutofLine(this, 0);
        }
    } else if (pString) {
        int nTabCount = (m_nFlags & AUTO_TABS_DISABLED) ? 0 : m_nTab;
        if (nTabCount > 0) {
            if (WasLastCharacterCR() || TellPut() == 0) {
                CUtlBufferPutTabsOutofLine(this);
            }

            const char* pEndl = strchr(pString, '\n');
            while (pEndl) {
                size_t nSize = (size_t)pEndl - (size_t)pString + sizeof(char);
                Put(pString, (int)nSize);
                pString = pEndl + 1;
                if (*pString) {
                    CUtlBufferPutTabsOutofLine(this);
                    pEndl = strchr(pString, '\n');
                } else {
                    pEndl = NULL;
                }
            }
        }
        int nLen = (int)strlen(pString);
        if (nLen) {
            Put(pString, nLen * sizeof(char));
        }
    }
}
