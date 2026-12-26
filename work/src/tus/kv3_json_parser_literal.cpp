// server.dll:0xb640a0, client.dll:0xab07f0 (616 B)
// src: str "Expected token", "Failed to assign bool literal value", "Line %d: Invalid value \"%s\""; the same function for the text format
//      is CKV3TextParserV2::ParseLiteral (tus/kv3_textparser_v2.cpp)
#include "source2/tier1/kv3_json_parser.h"
#include "source2/kv3_and_script_ops_g16.h"

extern "C" __declspec(dllimport) double V_atofloat64(const char* pszValue); // src: imp:tier0.dll!V_atofloat64

// server.dll:0xc74f0
void KeyValues3ScalarOps::SetBool(bool bVal) {
    if (m_nTypeEx != 2)
        ChangeType(2);
    m_bValue = bVal;
}

bool CKV3JSONParser::ParseLiteral(KeyValues3* pTarget) {
    CParserToken token;
    if (!m_Lexer.ReadToken(&token)) {
        Error("Expected token");
        return false;
    }
    if (!pTarget)
        return true;
    if (token.IsBool()) {
        if (token.IsEqual("true", false))
            static_cast<KeyValues3ScalarOps*>(pTarget)->SetBool(true);
        else if (token.IsEqual("false", false))
            static_cast<KeyValues3ScalarOps*>(pTarget)->SetBool(false);
        else
            Error("Failed to assign bool literal value");
    } else if (token.IsInteger()) {
        pTarget->SetIntFromString(token.GetString());
    } else if (token.IsFloat()) {
        pTarget->SetDoubleInline(V_atofloat64(token.GetString()));
    } else if (token.IsQuotedString()) {
        CBufferStringFixed<1024> sValue;
        if (!UnescapeString(&token, &sValue))
            return false;
        pTarget->SetString(sValue.Get());
    } else if (token.IsEqual("null", false)) {
        pTarget->SetToNull();
    } else {
        SetError(CFmtStrN256("Line %d: Invalid value \"%s\"", token.GetLine(), token.GetString()).Access());
        return false;
    }
    return true;
}
