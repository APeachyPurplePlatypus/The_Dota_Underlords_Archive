#pragma once
// Text files of the game in the Steam cloud. src: str "ReadSteamRemoteStorageFile( bufOut, \"%s\" ) -> %f seconds\n" and
// "WriteSteamRemoteStorageFileAsync( \"%s\" ) -> at %.3f\n" (client.dll:0x830430)
#include "steam_remote_storage.h"
#include "tier1/keyvalues.h"
#include "tier1/utlbuffer.h"

extern "C" __declspec(dllimport) double Plat_FloatTime();
extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

extern void WriteSteamRemoteStorageFileAsync(const char* pszFileName, CUtlBuffer& buf); // src: client.dll:0x830430

// Expanded in client.dll 0x10cb60, 0x10cd40, 0x244290, 0x6ba8d0 and 0x8ab7a0. guess: order of the parameters after bufOut
inline bool ReadSteamRemoteStorageFile(CUtlBuffer& bufOut, const char* pszFileName) {
    bufOut.Purge();
    ISteamRemoteStorage* pRemoteStorage = SteamRemoteStorage();
    if (!pRemoteStorage)
        return false;
    double flStartTime = Plat_FloatTime();
    if (!pRemoteStorage->FileExists(pszFileName))
        return false;
    int nFileSize = pRemoteStorage->GetFileSize(pszFileName);
    if (nFileSize <= 0)
        return false;
    bufOut.SeekPut(CUtlBuffer::SEEK_HEAD, nFileSize);
    int nBytesRead = pRemoteStorage->FileRead(pszFileName, bufOut.Base(), nFileSize);
    Msg("ReadSteamRemoteStorageFile( bufOut, \"%s\" ) -> %f seconds\n", pszFileName, Plat_FloatTime() - flStartTime);
    return nBytesRead == nFileSize;
}

// guess: name. The same steps stand in client.dll 0x2445e0, 0x2448e0, 0x6bbf60, 0x7fa130 and 0x8aceb0.
inline void SaveKeyValuesToSteamRemoteStorage(const char* pszFileName, KeyValues* pKeyValues) {
    CUtlBuffer bufText(0, 0, CUtlBuffer::TEXT_BUFFER);
    pKeyValues->RecursiveSaveToFile(bufText, 0);
    WriteSteamRemoteStorageFileAsync(pszFileName, bufText);
}
