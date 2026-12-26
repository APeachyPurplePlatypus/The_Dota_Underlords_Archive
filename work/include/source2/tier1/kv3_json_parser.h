#pragma once
// The JSON reader of kv3lib. Its first members are those of CKV3TextParserV2 (tier1/kv3_textparser.h), and it calls the two error
// functions of that class.
// src: str "{}[]:,", "Expected '['", "Expected ',' or '%s'", "Line %d: Invalid value \"%s\""; server.dll:0xb63b90 (construction and use);
//      public Source 2 SDK tier1/keyvalues3.h (LoadKV3FromJSON). guess: names of the class and its methods, after CKV3TextParserV2
#include "tier1_kv3_textparser.h"

// Methods of KeyValues3 that tier1/kv3.h does not declare
struct KeyValues3MetaOps : public KeyValues3 {
    bool HasMetaData() const;                                   // src: server.dll:0xb5f860 guess: name; true if the cluster of the value keeps meta data
    void SetSourceLocation(const char* pszFilename, int nLine); // src: server.dll:0xb611d0
    KeyValues3* SetMemberNull(const CKV3MemberNameChecked& name); // src: server.dll:0xb62b20
};

class CKV3JSONParser {
public:
    CKV3JSONParser(KeyValues3* pRoot, CUtlStringKV3* pError, CUtlBuffer* pBuffer, const char* pszName) : m_Lexer(pBuffer, pszName) {
        m_Lexer.SetDelimiters("{}[]:,");
        m_pRoot = pRoot;
        m_pBuffer = pBuffer;
        m_pError = static_cast<CUtlStringAppendKV3*>(pError);
        m_bSuccess = true;
    }

    bool Parse() {
        m_Lexer.Reset();
        if (!ParseValue(m_pRoot))
            m_bSuccess = false;
        if (!m_bSuccess)
            m_pRoot->SetToNull();
        return m_bSuccess;
    }

    bool ParseValue(KeyValues3* pTarget);   // src: server.dll:0xb64700
    bool ParseArray(KeyValues3* pTarget);   // src: server.dll:0xb63ea0
    bool ParseObject(KeyValues3* pTarget);  // src: server.dll:0xb64310
    bool ParseLiteral(KeyValues3* pTarget); // src: server.dll:0xb640a0
    bool UnescapeString(CParserToken* pToken, CBufferString* pOut); // src: server.dll:0xb64910
    void Error(const char* pszMsg);         // src: server.dll:0xb647e0
    void SetError(const char* pszText);     // src: server.dll:0xb648d0

private:
    bool m_bSuccess;               // +0x000
    CUtlTextParserV1 m_Lexer;      // +0x008
    KeyValues3* m_pRoot;           // +0x300
    CUtlStringAppendKV3* m_pError; // +0x308
    CUtlBuffer* m_pBuffer;         // +0x310
};
static_assert(sizeof(CKV3JSONParser) == 0x318, "CKV3JSONParser size");

bool HasUTF16ByteOrderMark(const char* pText, int nLen); // src: server.dll:0xb662e0 guess: name
