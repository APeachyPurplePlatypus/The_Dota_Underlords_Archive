// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      host.dll:0x29e2d0..0x29e46f (KeyValues::LoadFromFile, 415B x3, 4 chunks across host, server, client)
// Reconstructed Source 2 Translation Unit: tier1/keyvalues.cpp file loader.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_keyvalues_ops.h"

static unsigned GetOptimalReadSizeHelper(IKVFullFileSystem* pFullFS, void* f, unsigned logicalSize) {
    unsigned align;
    if (pFullFS->GetOptimalIOConstraints(f, &align, nullptr, nullptr)) {
        return (logicalSize - 1u + align) & (0u - align);
    }
    return logicalSize;
}

bool CKeyValuesOps::LoadFromFile(IKVBaseFileSystem* pFileSystem, const char* pszResourceName, const char* pszPathID,
                                 void* pfnEvalSymbolProc, CKeyValuesOps* pParent) { // src: host.dll:0x29e2d0 (415B x3, 4 chunks)
    void* f = pFileSystem->Open(pszResourceName, "rb", pszPathID);
    if (!f) {
        return false;
    }

    int64_t fileSize = pFileSystem->Size(f);
    if (fileSize > 1000000000) {
        pFileSystem->Close(f);
        return false;
    }

    unsigned bufSize = GetOptimalReadSizeHelper(static_cast<IKVFullFileSystem*>(pFileSystem), f, static_cast<unsigned>(fileSize) + 2u);
    char* buffer = static_cast<char*>(static_cast<IKVFullFileSystem*>(pFileSystem)->AllocOptimalReadBuffer(f, bufSize, 0));
    bool bRetOK = (static_cast<IKVFullFileSystem*>(pFileSystem)->ReadEx(buffer, static_cast<int>(bufSize), static_cast<int>(fileSize), f) != 0);
    pFileSystem->Close(f);

    if (bRetOK) {
        buffer[fileSize] = '\0';
        buffer[fileSize + 1] = '\0';
        bRetOK = LoadFromBuffer(pszResourceName, buffer, pFileSystem, pszPathID, pfnEvalSymbolProc, nullptr, pParent);
    }

    static_cast<IKVFullFileSystem*>(pFileSystem)->FreeOptimalReadBuffer(buffer);
    return bRetOK;
}
