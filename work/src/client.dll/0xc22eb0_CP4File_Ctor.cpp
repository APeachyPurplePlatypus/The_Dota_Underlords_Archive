// src: RTTI .?AVCP4File@@ (client.dll:0xcf1128); calls CUtlString::operator= (client.dll:0xbf6550),
//      KERNEL32.dll!GetShortPathNameA, KERNEL32.dll!GetLongPathNameA.

#include <stdint.h>
#include <string.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "source2/tier1/utlstring.h"

class CP4File {
public:
    CP4File(const char* pFilename, int nFlags1, int nFlags2); // src: client.dll:0xc22eb0
    virtual ~CP4File();

    CUtlString m_sFilename; // +0x08
    int m_nFlags1;          // +0x10
    int m_nFlags2;          // +0x14
};

// client.dll:0xc22eb0 (196 B)
CP4File::CP4File(const char* pFilename, int nFlags1, int nFlags2)
    : m_nFlags1(nFlags1)
    , m_nFlags2(nFlags2) {
    char szShortPath[MAX_PATH] = {};
    DWORD nShortLen = GetShortPathNameA(pFilename, szShortPath, MAX_PATH);
    if (nShortLen > 0 && nShortLen <= MAX_PATH) {
        char szLongPath[MAX_PATH] = {};
        DWORD nLongLen = GetLongPathNameA(szShortPath, szLongPath, MAX_PATH);
        if (nLongLen > 0 && nLongLen <= MAX_PATH) {
            m_sFilename = szLongPath;
            return;
        }
    }
    m_sFilename = pFilename;
}
