// src: host.dll:0x285a80 (CUtlTextParser::~CUtlTextParser), 0x287710 (LoadKV3FromTextString)
//      str "No Buffer", "{}[]=, \t\n'\":|;", imp:tier0.dll!V_UTF16ToUTF8 (3-DLL shared across host.dll, server.dll, client.dll)
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_textparser_loader.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3_textparser.h"

void* operator new[](size_t nSize);

extern "C" {
__declspec(dllimport) int V_UTF16ToUTF8(const uint16_t* pUTF16, char* pUTF8, int cubDestSizeInBytes, int ePolicy); // src: imp:tier0.dll!V_UTF16ToUTF8
}

CUtlTextParser::~CUtlTextParser() { // src: host.dll:0x285a80 (522B x3, 5-chunk)
}

bool LoadKV3FromTextString( // src: host.dll:0x287710 (600B x3, 5-chunk)
    KeyValues3* pKV,
    CUtlStringKV3* pError,
    const char* pszText,
    const char* pszName,
    const CKV3FormatInfo& dstFmt,
    const CKV3FormatInfo* pSrcFmt) {
    if (!pszText) {
        if (pError) {
            *pError = "No Buffer";
        }
        return false;
    }
    int nLen = static_cast<int>(strlen(pszText));
    bool bHasUTF8BOM = (nLen > 3 && static_cast<uint8_t>(pszText[0]) == 0xEF &&
                        static_cast<uint8_t>(pszText[1]) == 0xBB &&
                        static_cast<uint8_t>(pszText[2]) == 0xBF);
    if (bHasUTF8BOM) {
        pszText += 3;
        nLen -= 3;
    }
    CUtlBuffer buf(pszText, nLen + 1, 9);
    if (nLen > 2 && static_cast<uint8_t>(pszText[0]) == 0xFF && static_cast<uint8_t>(pszText[1]) == 0xFE) {
        int nUtf8Len = V_UTF16ToUTF8(reinterpret_cast<const uint16_t*>(pszText + 2), nullptr, 0, 4);
        char* pUtf8 = new char[nUtf8Len];
        V_UTF16ToUTF8(reinterpret_cast<const uint16_t*>(pszText + 2), pUtf8, nUtf8Len, 4);
        buf.AssumeMemory(pUtf8, nUtf8Len, nUtf8Len, 9);
    }
    CKV3TextParserV2 parser(&buf, pszName);
    parser.m_pRoot = pKV;
    parser.m_pError = pError;
    parser.m_pBuffer = &buf;
    parser.m_bSuccess = true;
    if (!parser.Parse(pSrcFmt != nullptr)) {
        return false;
    }
    CKV3FormatInfo srcFmt;
    srcFmt.m_pszName = parser.m_sFormatName.Get();
    srcFmt.m_ID = parser.m_FormatID;
    return ConvertKV3Format(pKV, pSrcFmt ? *pSrcFmt : srcFmt, dstFmt, pError);
}
