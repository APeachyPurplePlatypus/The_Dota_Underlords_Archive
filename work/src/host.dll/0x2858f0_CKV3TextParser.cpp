// src: host.dll:0x2858f0, 0x285f90, 0x286580, 0x286800, 0x286ee0, 0x287100, 0x2872b0, 0x2873a0, 0x2873e0 (CKV3TextParser & LoadKV3FromTextString, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 KeyValues3 v1 text parser methods and LoadKV3FromTextString entry point.

#include "kv3_textparser_common.h"

CKV3TextParser::~CKV3TextParser() {}

void CKV3TextParser::SetError(const char* pszText) {
    m_bSuccess = false;
    if (m_pError) {
        m_pError->Append(pszText);
        m_pError->Append("\n");
    }
}

void CKV3TextParser::Error(const char* pszMsg) {
    CParserToken tok;
    if (m_Lexer.PeekTokenText(0, &tok)) {
        SetError(CFmtStrN256("Line %d at \"%s\": %s", m_Lexer.GetCurrentLine(), tok.GetString(), pszMsg).Access());
    } else {
        SetError(CFmtStrN256("Line %d: %s", m_Lexer.GetCurrentLine(), pszMsg).Access());
    }
}

bool CKV3TextParser::ParseHeader() {
    if (!m_Lexer.ConsumeToken("<!--", false) || !m_Lexer.ConsumeToken("schema", false)) {
        return false;
    }

    CParserToken encName;
    CParserToken encIdStr;
    if (!m_Lexer.ReadIdentifier(&encName) ||
        !m_Lexer.ConsumeToken("{", false) ||
        !m_Lexer.ReadToken(&encIdStr) ||
        !m_Lexer.ConsumeToken("}", false)) {
        return false;
    }

    CParserToken fmtName;
    CParserToken fmtIdStr;
    if (!m_Lexer.ReadIdentifier(&fmtName) ||
        !m_Lexer.ConsumeToken("{", false) ||
        !m_Lexer.ReadToken(&fmtIdStr) ||
        !m_Lexer.ConsumeToken("}", false)) {
        return false;
    }

    KV3ID_t encId;
    if (!Plat_UUIDFromString(&encId, encIdStr.GetString())) {
        return false;
    }
    KV3ID_t fmtId;
    if (!Plat_UUIDFromString(&fmtId, fmtIdStr.GetString())) {
        return false;
    }
    if (!m_Lexer.ConsumeToken("-->", false)) {
        return false;
    }

    if (V_stricmp_fast(fmtName.GetString(), "generic") == 0) {
        if (fmtId != g_KV3FormatGeneric) {
            return false;
        }
    }

    if (encId == g_KV3EncodingText) {
        m_bIsV2 = false;
        return true;
    }
    if (encId == g_KV3EncodingTextV2) {
        m_bIsV2 = true;
        return true;
    }
    return false;
}

bool LoadKV3FromTextString(KeyValues3* pRoot, CUtlString* pError, const CUtlString* pText, const CKV3FormatInfo* pDstFmt, const char* pszDebugName) {
    if (!pText || !pText->m_pString) {
        if (pError) {
            *pError = "No Buffer";
        }
        return false;
    }

    int nLen = (int)strlen(pText->m_pString);
    CUtlBuffer buf(pText->m_pString, nLen + 1, 9);
    CKV3TextParser parser(pRoot, pError, &buf, pszDebugName);
    if (!parser.Parse()) {
        return false;
    }
    return ConvertKV3Format(pRoot, &g_KV3DefaultFormat, pDstFmt, pError);
}

bool CKV3TextParser::FinalizeBlocks() {
    int nCount = m_vecBackRefs.m_Size;
    for (int i = 0; i < nCount; ++i) {
        CKV3BackRef& ref = m_vecBackRefs[i];
        bool bResolved = false;
        for (int j = 0; j < m_vecBlocks.m_Size; ++j) {
            CKV3ParsedBlock& block = m_vecBlocks[j];
            if (block.m_sName.IsEqual_FastCaseInsensitive(ref.m_sName.Get())) {
                if (block.m_bResolved) {
                    Error(CFmtStrN256("Cycle or diamond double-reference to '%s'", ref.m_sName.Get()).Access());
                    return false;
                }
                block.m_bResolved = true;
                if (block.m_pValue) {
                    ref.m_pTarget->MoveFrom(block.m_pValue);
                    bResolved = true;
                }
                break;
            }
        }
        if (!bResolved) {
            if (!g_bAllowUnresolvedBackRefs) {
                Error(CFmtStrN256("Unresolved object reference '%s'", ref.m_sName.Get()).Access());
                return false;
            }
            ref.m_pTarget->SetString(ref.m_sName.Get());
        }
    }

    KeyValues3* pUnnamed = m_pRoot->FindOrCreateMember(CKV3MemberName(g_pszUnnamedRootMember), false);
    if (pUnnamed) {
        m_pRoot->RemoveMember(pUnnamed);
    }
    return true;
}

bool CKV3TextParser::ParseLiteral(KeyValues3* pTarget) {
    CParserToken tok;
    if (!m_Lexer.ReadToken(&tok)) {
        Error("Expected token");
        return false;
    }
    if (!pTarget) {
        return true;
    }
    if (tok.IsBool()) {
        if (tok.IsEqual("true", false)) {
            if (pTarget->m_nTypeEx != 2) {
                pTarget->ChangeType(2);
            }
            pTarget->m_bValue = true;
            return true;
        }
        if (tok.IsEqual("false", false)) {
            pTarget->SetBool(false);
            return true;
        }
        Error("Failed to assign bool literal value");
        return true;
    }
    if (tok.IsIdentifier(true, true)) {
        pTarget->SetString(tok.GetString());
        return true;
    }
    if (tok.IsInteger()) {
        int nVal = V_atoi(tok.GetString());
        if (pTarget->m_nTypeEx != 3) {
            pTarget->ChangeType(3);
        }
        pTarget->m_nInt64 = (int64_t)nVal;
        return true;
    }
    if (tok.IsFloat()) {
        double flVal = V_atofloat64(tok.GetString());
        if (pTarget->m_nTypeEx != 5) {
            pTarget->ChangeType(5);
        }
        pTarget->m_flDouble = flVal;
        return true;
    }
    if (tok.IsQuotedString()) {
        CBufferString str;
        tok.UnescapeString(&str);
        pTarget->SetString(str.Get());
        tok.ReleaseString();
        return true;
    }
    SetError(CFmtStrN256("Line %d: Invalid literal value \"%s\"", tok.GetLine(), tok.GetString()).Access());
    return false;
}

bool CKV3TextParser::ParseRef(KeyValues3* pTarget) {
    CParserToken tok;
    if (m_Lexer.ConsumeToken("NULL", false)) {
        if (g_bAllowUnresolvedBackRefs) {
            pTarget->SetString("");
            return true;
        }
        if (pTarget->m_nTypeEx != 1) {
            pTarget->ChangeType(1);
            return true;
        }
        return true;
    }
    if (m_Lexer.ReadIdentifier(&tok)) {
        if (g_bAllowUnresolvedBackRefs) {
            pTarget->SetString(tok.GetString());
            return true;
        }
        if (pTarget->m_nTypeEx != 1) {
            pTarget->ChangeType(1);
        }
        int idx = m_vecBackRefs.AddToTail();
        CKV3BackRef& ref = m_vecBackRefs[idx];
        ref.m_sName = tok.GetString();
        ref.m_pTarget = pTarget;
        return true;
    }
    Error("Expected '&' and instance name or 'NULL'");
    return false;
}

bool CKV3TextParser::ParseMemberValue(KeyValues3* pTarget) {
    if (pTarget->HasMetaData()) {
        pTarget->SetSourceFileAndLine(m_Lexer.m_sDebugName.Get(), m_Lexer.GetCurrentLine());
    }
    if (m_Lexer.PeekToken(0, "[", false) || m_Lexer.PeekToken(0, "(", false)) {
        return ParseArray(pTarget);
    }
    if (m_Lexer.ConsumeToken("&", false) || m_Lexer.PeekToken(0, "NULL", false)) {
        return ParseRef(pTarget);
    }
    if (m_Lexer.PeekIsIdentifier(0) && (m_Lexer.PeekToken(1, "{", false) || m_Lexer.PeekToken(2, "{", false))) {
        return ParseValue(pTarget, nullptr);
    }
    if (m_Lexer.PeekToken(0, "{", false)) {
        return ParseValue(pTarget, nullptr);
    }
    return ParseLiteral(pTarget);
}
