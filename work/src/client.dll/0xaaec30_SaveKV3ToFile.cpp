// src: str "Unable to write file '%s'\n" (client.dll:0xaaec30, 303 B); kv3lib SaveKV3ToFile: serializes into a
//      CUtlBuffer (text buffer for the "text" encoding) through SaveKV3, then g_pFullFileSystem->WriteFile.
//      Names SaveKV3 / SaveKV3ToFile and the (encoding, format, kv, error, filename, path) order as declared in the
//      public Source 2 SDK keyvalues3.h.
// SaveKV3 (the encoding dispatch) is written as its own function in this TU and inlined here; its standalone
//      copy is not present in the shipped module (only caller), so it is not recorded.
// Canonical recipe: area=tier1 (14.29.30037, --profile valve, /fp:fast).
#include "../../include/source2/tier1/kv3.h"
#include "../../src/client.dll/include/w249_filesystem.h"

extern const CKV3FormatInfo g_KV3Encoding_Text; // src: client.dll:0x10a88e8 (CKV3FormatInfo named "text")

bool FUN_ab3090(const CKV3FormatInfo& encoding, const CKV3FormatInfo& format, const KeyValues3* pKV, CUtlStringKV3* pError, CUtlBuffer* pOutput); // src: client.dll:0xab3090 (text writer)
bool FUN_ab9e50(const CKV3FormatInfo& encoding, const CKV3FormatInfo& format, const KeyValues3* pKV, CUtlStringKV3* pError, CUtlBuffer* pOutput); // src: client.dll:0xab9e50 (binary writer)

bool SaveKV3(const CKV3FormatInfo& encoding, const CKV3FormatInfo& format, const KeyValues3* pKV, CUtlStringKV3* pError, CUtlBuffer* pOutput) {
    if (encoding.m_ID == g_KV3Encoding_Text.m_ID) {
        return FUN_ab3090(encoding, format, pKV, pError, pOutput);
    }
    return FUN_ab9e50(encoding, format, pKV, pError, pOutput);
}

bool SaveKV3ToFile(const CKV3FormatInfo& encoding, const CKV3FormatInfo& format, const KeyValues3* pKV, CUtlStringKV3* pError,
                   const char* pszFilename, const char* pszPath) { // src: client.dll:0xaaec30
    CUtlBuffer buf(0, 0, (encoding.m_ID == g_KV3Encoding_Text.m_ID) ? CUtlBuffer::TEXT_BUFFER : 0);
    if (!SaveKV3(encoding, format, pKV, pError, &buf)) {
        return false;
    }
    if (!g_pFullFileSystem->WriteFile(pszFilename, pszPath, buf)) {
        if (pError) {
            pError->Format("Unable to write file '%s'\n", pszFilename);
        }
        return false;
    }
    return true;
}
