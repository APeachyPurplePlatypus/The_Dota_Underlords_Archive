// src: guess - CTextTable::WriteTitle (server.dll:0xb50420 / client.dll:0xa9fcc0)
//   528 B x 2 = 1,056 B; builds centered title line with '=' padding in CFmtStr1024
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "source2/tier1/fmtstr.h"

struct ColWidthList {
    int m_Size;
    int* m_pMemory;
};

struct ITextTableOutput {
    virtual void Slot0() = 0;
    virtual void Write(const char* pszText) = 0;
};

class CTextTable : public ITextTableOutput {
public:
    void WriteTitle(const char* const* ppTitle, const ColWidthList* pColWidths);
};

static inline void AppendChar(CFmtStr1024& str, char ch)
{
    if (str.m_nLength < 1023) {
        str.m_szBuf[str.m_nLength] = ch;
        str.m_nLength++;
        str.m_szBuf[str.m_nLength] = '\0';
    }
}

void CTextTable::WriteTitle(const char* const* ppTitle, const ColWidthList* pColWidths)
{
    const char* pszTitle = *ppTitle;
    if (!pszTitle || !pszTitle[0]) {
        return;
    }
    int nCols = pColWidths->m_Size;
    if (nCols == 0) {
        return;
    }
    int nTotalWidth = nCols - 1;
    const int* pWidths = pColWidths->m_pMemory;
    const int* pEnd = pWidths + nCols;
    while (pWidths != pEnd) {
        nTotalWidth += *pWidths++;
    }
    uint32_t nTitleLen = static_cast<uint32_t>(strlen(pszTitle));
    uint32_t nWidth = static_cast<uint32_t>(nTotalWidth);
    nWidth = (nTitleLen > nWidth) ? nTitleLen : nWidth;
    uint32_t nPad = nWidth - nTitleLen;
    uint32_t nLeft = (nPad + 1) >> 1;
    uint32_t nRight = nPad - nLeft;
    CFmtStr1024 buf;
    for (uint32_t i = 0; i < nLeft; ++i) {
        AppendChar(buf, '=');
    }
    buf.Append(pszTitle);
    for (uint32_t i = 0; i < nRight; ++i) {
        AppendChar(buf, '=');
    }
    AppendChar(buf, '\n');
    Write(buf.Get());
}
