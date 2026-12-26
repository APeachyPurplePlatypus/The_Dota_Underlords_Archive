// server.dll:0xbff250 (355 B): the absolute path of a file
// src: public Source SDK 2013 tier2/fileutils.cpp GenerateFullPath, here with a CBufferString for the result
#include "source2/interfaces/ifilesystem.h"
#include "source2/tier0/bufferstring_growable.h"

extern "C" __declspec(dllimport) bool V_IsAbsolutePath(const char* pStr); // src: imp:tier0.dll!V_IsAbsolutePath

static const char CORRECT_PATH_SEPARATOR = '\\'; // SDK name

bool GenerateFullPath(const char* pFileName, const char* pPathID, CBufferString& buf) {
    if (V_IsAbsolutePath(pFileName)) {
        buf.Set(pFileName);
        buf.FixSlashes(CORRECT_PATH_SEPARATOR);
        return buf.RemoveDotSlashes(CORRECT_PATH_SEPARATOR) != nullptr;
    }

    const char* pFullPath = g_pFullFileSystem->RelativePathToFullPath(pFileName, pPathID, buf);
    if (pFullPath && V_IsAbsolutePath(pFullPath))
        return true;

    CBufferStringGrowable<200> directory;
    if (!g_pFullFileSystem->GetCurrentDirectory(directory))
        return false;

    buf.ComposeFileName(directory.Get(), pFileName, CORRECT_PATH_SEPARATOR);
    return buf.RemoveDotSlashes(CORRECT_PATH_SEPARATOR) != nullptr;
}
