// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      host.dll:0x29d470..0x29d5ff (KeyValues::LoadFromBuffer, 399B x3, 5 chunks);
//      3-DLL shared across host, server, client.
// Reconstructed Source 2 Translation Unit: tier1/keyvalues.cpp buffer loader.
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/tier1/tier1_keyvalues_ops.h"

bool CKeyValuesOps::LoadFromBuffer(const char* pszResourceName, const char* pBuffer, void* pFileSystem,
                                   const char* pszPathID, void* pfnEvalSymbolProc, void* pErrorSpew,
                                   CKeyValuesOps* pParent) { // src: host.dll:0x29d470 (399B x3, 5 chunks)
    if (!pBuffer) {
        return true;
    }

    int nLen = static_cast<int>(strlen(pBuffer));
    if (nLen > 3 &&
        static_cast<unsigned char>(pBuffer[0]) == 0xEF &&
        static_cast<unsigned char>(pBuffer[1]) == 0xBB &&
        static_cast<unsigned char>(pBuffer[2]) == 0xBF) {
        pBuffer += 3;
        nLen -= 3;
    }

    CUtlBuffer buf(pBuffer, nLen, 9);

    if (nLen > 2 &&
        static_cast<unsigned char>(pBuffer[0]) == 0xFF &&
        static_cast<unsigned char>(pBuffer[1]) == 0xFE) {
        const wchar_t* pUtf16 = reinterpret_cast<const wchar_t*>(pBuffer + 2);
        int nUtf8Size = V_UTF16ToUTF8(pUtf16, nullptr, 0, 4);
        char* pUtf8 = static_cast<char*>(g_pMemAlloc->Alloc(nUtf8Size));
        V_UTF16ToUTF8(pUtf16, pUtf8, nUtf8Size, 4);
        buf.AssumeMemory(pUtf8, nUtf8Size, nUtf8Size, 9);
    }

    return LoadFromBufferUtl(pszResourceName, buf, pFileSystem, pszPathID, pfnEvalSymbolProc, pErrorSpew, pParent);
}
