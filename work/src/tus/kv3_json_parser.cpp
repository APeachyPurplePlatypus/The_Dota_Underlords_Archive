// server.dll:0xb63b90, client.dll:0xab02e0 (558 B); server.dll:0xb64700, client.dll:0xab0e50 (210 B)
// src: public Source 2 SDK tier1/keyvalues3.h LoadKV3FromJSON; the caller is LoadKV3FromJSONFile (client.dll:0xab0510). The UTF-16 part is that
//      of the other text loaders (host.dll:0x287710)
#include "source2/tier1/kv3_json_parser.h"

extern "C" __declspec(dllimport) int V_UTF16ToUTF8(const uint16_t* pUTF16, char* pUTF8, int cubDestSizeInBytes, int ePolicy); // src: imp:tier0.dll!V_UTF16ToUTF8

bool CKV3JSONParser::ParseValue(KeyValues3* pTarget) {
    KeyValues3MetaOps* pMeta = static_cast<KeyValues3MetaOps*>(pTarget);
    if (pMeta->HasMetaData())
        pMeta->SetSourceLocation(m_Lexer.m_sDebugName.Get(), m_Lexer.GetCurrentLine());
    if (m_Lexer.PeekToken(0, "[", false))
        return ParseArray(pTarget);
    if (m_Lexer.PeekToken(0, "{", false))
        return ParseObject(pTarget);
    return ParseLiteral(pTarget);
}

bool LoadKV3FromJSON(KeyValues3* pKV, CUtlStringKV3* pError, const char* pszInput, const char* pszName) {
    int nLen = static_cast<int>(strlen(pszInput));
    CUtlBuffer buf(pszInput, nLen + 1, CUtlBuffer::TEXT_BUFFER | CUtlBuffer::READ_ONLY);
    if (HasUTF16ByteOrderMark(pszInput, nLen)) {
        int nUTF8Size = V_UTF16ToUTF8(reinterpret_cast<const uint16_t*>(pszInput + 2), nullptr, 0, 4);
        char* pUTF8 = new char[nUTF8Size];
        V_UTF16ToUTF8(reinterpret_cast<const uint16_t*>(pszInput + 2), pUTF8, nUTF8Size, 4);
        buf.AssumeMemory(pUTF8, nUTF8Size, nUTF8Size, CUtlBuffer::TEXT_BUFFER | CUtlBuffer::READ_ONLY);
    }
    CKV3JSONParser parser(pKV, pError, &buf, pszName);
    return parser.Parse();
}
