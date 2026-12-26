// src: str "CUtlBuffer::VaPrintf" / "C:\buildworker\dac_rel_win64\build\src\tier1\utlbuffer.cpp" (line 0x60f)
//      str "CUtlBuffer::VaPrintf: String overflowed buffer [%llu]\n"
// client.dll:0xc12000 CUtlBuffer::VaPrintf (VaPrintf with CUtlBuffer::PutString inlined, 507 B, chained).
// src: mac552 __PRETTY_FUNCTION__ "void CUtlBuffer::VaPrintf(const char *, __va_list_tag *)": a member function
//      (declared in tier1/utlbuffer.h).
// FUN_005b7630 is the out-of-line PutTabs (client.dll:0x5b7630, next to CUtlBuffer::GetChar at 0x5b75f0); the header's
// inline PutTabs() would be expanded here, the shipped code calls the out-of-line copy.

#include <stdarg.h>
#include <string.h>
#include "../../include/source2/tier1/utlbuffer.h"

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int destLen, const char* pFormat, va_list params);
void FUN_005b7630(CUtlBuffer* pBuf); // src: client.dll:0x5b7630 (CUtlBuffer::PutTabs)

#define UTLBUFFER_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\"

void CUtlBuffer::VaPrintf(const char* pFmt, va_list list) {
    char temp[0x2000];
    size_t nLen = (size_t)V_vsnprintf(temp, sizeof(temp), pFmt, list);
    if (nLen < sizeof(temp) - 1) {
        const char* pString = temp;
        if (!IsText()) {
            Put(pString, (int)strlen(pString) + 1);
            return;
        }

        int nTabCount = (m_nFlags & CUtlBuffer::AUTO_TABS_DISABLED) ? 0 : m_nTab;
        if (nTabCount > 0) {
            int nIdx = m_nPut - m_nOffset;
            if ((nIdx != 0 && ((const char*)Base())[nIdx - 1] == '\n') || m_nPut == 0) {
                FUN_005b7630(this);
            }
            const char* pEndl = strchr(pString, '\n');
            while (pEndl) {
                Put(pString, (int)(pEndl - pString) + 1);
                pString = pEndl + 1;
                if (*pString) {
                    FUN_005b7630(this);
                    pEndl = strchr(pString, '\n');
                } else {
                    pEndl = nullptr;
                }
            }
        }
        int nStrLen = (int)strlen(pString);
        if (nStrLen) {
            Put(pString, nStrLen);
        }
    } else {
        UTL_ERROR(UTLBUFFER_PATH "utlbuffer.cpp", 0x60f, "CUtlBuffer::VaPrintf",
                  "CUtlBuffer::VaPrintf: String overflowed buffer [%llu]\n", (unsigned long long)sizeof(temp));
    }
}
