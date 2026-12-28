// Source 2 navlib place directory save and nav file writability check.
// src: RTTI (.?AVCNavMesh@@ in server.dll);
//      server.dll:0xbbf110 (PlaceDirectory::Save, 459 B, 5 chunks),
//      server.dll:0xbc5080 (CNavMesh::IsNavFileWritable, 509 B, 5 chunks).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#include <string.h>

#include "source2/navlib_poly_geometry.h"
#include "source2/navlib_volumes.h"
#include "source2/tier1/utlbuffer.h"

// src: server.dll:0xbbf110 (459 B, 5 chunks); SDK name PlaceDirectory::Save
void PlaceDirectory::Save(const NavPlaceNames_t* pPlaces, CUtlBuffer& fileBuffer) const {
    fileBuffer.PutUnsignedShort(static_cast<uint16_t>(m_directory.Count()));
    for (int i = 0; i < m_directory.Count(); ++i) {
        int nPlace = m_directory[i];
        const char* pszName = (static_cast<uint32_t>(nPlace) >= 1 && static_cast<uint32_t>(nPlace) <= pPlaces->m_nCount)
                                  ? pPlaces->m_ppNames[nPlace - 1]
                                  : nullptr;
        uint16_t nLen = static_cast<uint16_t>(strlen(pszName) + 1);
        fileBuffer.PutUnsignedShort(nLen);
        fileBuffer.Put(pszName, nLen);
    }
    uint8_t uHasUnnamed = static_cast<uint8_t>(m_hasUnnamedAreas);
    if (!fileBuffer.IsText()) {
        fileBuffer.PutTypeBin(uHasUnnamed);
    } else {
        fileBuffer.PutUnsignedShort(uHasUnnamed);
    }
}

// src: server.dll:0xbc5080 (509 B, 5 chunks); SDK name CNavMesh::IsNavFileWritable
bool CNavMesh::IsNavFileWritable(const char* pszMapName) const {
    if (m_bNavFileWritable) {
        return true;
    }

    char* pszFilename = const_cast<char*>(GetFilename(pszMapName));
    if (!pszFilename) {
        Warning("Couldn't test if nav file was writable, file name pointer is null!");
        return false;
    }

    for (char* p = pszFilename; *p != '\0'; ++p) {
        if (*p == '/') {
            *p = '\\';
        }
    }

    int nLen = static_cast<int>(strlen(pszFilename));
    if (nLen < 5) {
        Warning("Couldn't test if nav file was writable, file name too short!");
        return false;
    }

    char szTxtFilename[260];
    strcpy(szTxtFilename, pszFilename);
    const char* pSrc = "_nav.txt";
    char* pDst = szTxtFilename + nLen - 4;
    char ch;
    do {
        ch = *pSrc;
        *pDst = ch;
        ++pSrc;
        ++pDst;
    } while (ch != '\0');

    if (g_pFullFileSystem->FileExists(pszFilename) && !g_pFullFileSystem->IsFileWritable(pszFilename)) {
        Warning("*******************************************\n");
        Warning("*******************************************\n");
        Warning("** ERROR: .NAV FILE NOT WRITABLE!!!      **\n");
        Warning("** YOU MUST CHECK IT OUT FROM PERFORCE!  **\n");
        Warning("*******************************************\n");
        Warning("*******************************************\n");
        return false;
    }

    if (g_pFullFileSystem->FileExists(szTxtFilename) && !g_pFullFileSystem->IsFileWritable(szTxtFilename)) {
        Warning("*******************************************\n");
        Warning("*******************************************\n");
        Warning("** ERROR: _NAV.TXT FILE NOT WRITABLE!!!  **\n");
        Warning("** YOU MUST CHECK IT OUT FROM PERFORCE!  **\n");
        Warning("*******************************************\n");
        Warning("*******************************************\n");
        return false;
    }

    m_bNavFileWritable = true;
    return true;
}
