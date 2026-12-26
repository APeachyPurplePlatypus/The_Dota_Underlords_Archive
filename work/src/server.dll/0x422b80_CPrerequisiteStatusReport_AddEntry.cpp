// src: guess - appends an indented status entry to a prerequisite status report vector
// (called by server.dll:0x421970 IPrerequisite vfunc 5 with "prerequisite", "'%s'" and
//  server.dll:0x422d24 manifest status dump with "manifest", "%d/%d: '%s' %s")
#include <stdarg.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"

#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

struct PrerequisiteStatusEntry_t {
    int m_nIndent = 0;
    CUtlString m_sName;
    CUtlString m_sValue;
};
static_assert(sizeof(PrerequisiteStatusEntry_t) == 0x18, "PrerequisiteStatusEntry_t size");

class CPrerequisiteStatusReport {
public:
    void AddEntry(int nIndent, const char* pszName, const char* pszValueFormat, ...);

    CUtlVector<PrerequisiteStatusEntry_t> m_vecEntries;
    int m_nMaxNameLength;
};
static_assert(offsetof(CPrerequisiteStatusReport, m_nMaxNameLength) == 0x18, "m_nMaxNameLength");

void CPrerequisiteStatusReport::AddEntry(int nIndent, const char* pszName, const char* pszValueFormat, ...) {
    int nIndex = m_vecEntries.AddToTail();
    PrerequisiteStatusEntry_t& entry = m_vecEntries[nIndex];
    entry.m_nIndent = nIndent;
    entry.m_sName = pszName;
    m_nMaxNameLength = MAX(m_nMaxNameLength, entry.m_sName.Length());

    va_list args;
    va_start(args, pszValueFormat);
    entry.m_sValue.FormatV(pszValueFormat, args);
    va_end(args);
}
