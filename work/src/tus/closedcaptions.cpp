// A compiled caption file, server.dll and client.dll. AsyncCaption_t::LoadFromFile and its map are in caption_file_cache.cpp.
// src: str "AsyncCaption_t::LoadFromFile_Internal" with the file name src\\public\\closedcaptions.cpp and the lines 81, 83 and 85;
//      public Source SDK game/client/hud_closecaption.cpp (AsyncCaption_t)
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/filesystem.h"
#include "source2/hud_closecaption.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlrbtree_insert.h"

#define CLOSEDCAPTIONS_ERROR(line, ...) \
    UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\closedcaptions.cpp", line, "AsyncCaption_t::LoadFromFile_Internal", __VA_ARGS__)

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) void V_FixSlashes(char* pName, char separator);             // src: imp:tier0.dll!V_FixSlashes
extern "C" __declspec(dllimport) char* V_strlower_fast(char* pStr);                          // src: imp:tier0.dll!V_strlower_fast

// server.dll:0x98e490, client.dll:0x8b91f0 (457 B)
AsyncCaption_t& AsyncCaption_t::operator=(const AsyncCaption_t& rhs) {
    if (this == &rhs)
        return *this;

    m_CaptionDirectory = rhs.m_CaptionDirectory;
    m_Header = rhs.m_Header;
    m_DataBaseFile = rhs.m_DataBaseFile;

    for (unsigned short i = rhs.m_RequestedBlocks.FirstInorder(); i != rhs.m_RequestedBlocks.InvalidIndex(); i = rhs.m_RequestedBlocks.NextInorder(i)) {
        m_RequestedBlocks.InsertAllowDuplicates(rhs.m_RequestedBlocks.Element(i));
    }

    return *this;
}

// server.dll:0x98e8a0, client.dll:0x8b9600 (979 B)
bool AsyncCaption_t::LoadFromFile_Internal(const char* pszFullPath) {
    char szFullPath[260];
    _V_strncpy(szFullPath, pszFullPath, sizeof(szFullPath));
    V_FixSlashes(szFullPath, '\\');
    V_strlower_fast(szFullPath);

    FileHandle_t hFile = filesystem->Open(szFullPath, "rb", "GAME");
    if (hFile == FILESYSTEM_INVALID_HANDLE)
        return false;

    CUtlBuffer directoryBuffer;
    filesystem->Read(&m_Header, sizeof(m_Header), hFile);
    if (m_Header.magic != COMPILED_CAPTION_FILEID)
        CLOSEDCAPTIONS_ERROR(81, "Invalid file id for %s\n", szFullPath);
    if (m_Header.version != COMPILED_CAPTION_VERSION)
        CLOSEDCAPTIONS_ERROR(83, "Invalid file version for %s\n", szFullPath);
    if (m_Header.directorysize < 0 || m_Header.directorysize > 64 * 1024)
        CLOSEDCAPTIONS_ERROR(85, "Invalid directory size %d for %s\n", m_Header.directorysize, szFullPath);

    int nDirectoryBytes = m_Header.directorysize * sizeof(CaptionLookup_t);
    m_CaptionDirectory.EnsureCapacity(m_Header.directorysize);
    directoryBuffer.EnsureCapacity(nDirectoryBytes);
    filesystem->Read(directoryBuffer.Base(), nDirectoryBytes, hFile);
    filesystem->Close(hFile);

    m_CaptionDirectory.CopyArray(static_cast<const CaptionLookup_t*>(directoryBuffer.PeekGet()), m_Header.directorysize);
    m_CaptionDirectory.RedoSort(true);

    m_DataBaseFile = szFullPath;
    return true;
}
