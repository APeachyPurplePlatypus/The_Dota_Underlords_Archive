// src: host.dll:0x2888a0 (CKV3TextParserV2::ParseLiteral; str "Expected token", "null", "Line %d: Invalid value \"%s\"")
// Reconstructed Source 2 Translation Unit: kv3lib/kv3_textparser_v2.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3_textparser.h"

bool CKV3TextParserV2::ParseLiteral(KeyValues3* pTarget) { // src: host.dll:0x2888a0 (572B x3)
    CParserToken tok;
    if (!m_Lexer.ReadToken(&tok)) {
        Error("Expected token");
        return false;
    }
    if (!pTarget) {
        return true;
    }
    double flSpecial = 0.0;
    if (tok.IsBool()) {
        pTarget->SetBoolFromString(tok.GetString());
    } else if (tok.IsInteger()) {
        pTarget->SetIntFromString(tok.GetString());
    } else if (tok.IsFloat()) {
        pTarget->SetDoubleFromString(tok.GetString());
    } else if (tok.IsQuotedString()) {
        CBufferStringFixed<128> str;
        tok.UnescapeString(&str);
        pTarget->SetString(str.Get());
        if (tok.IsMultiLineString()) {
            pTarget->SetFlag(4, true);
        }
    } else if (tok.IsEqual("null", false)) {
        if (pTarget->m_nTypeEx != 1) {
            pTarget->ChangeType(1);
        }
    } else if (tok.TryParseSpecialDouble(&flSpecial)) {
        pTarget->SetDoubleInline(flSpecial);
    } else {
        SetError(CFmtStrN256("Line %d: Invalid value \"%s\"", tok.GetLine(), tok.GetString()).Access());
        return false;
    }
    return true;
}
