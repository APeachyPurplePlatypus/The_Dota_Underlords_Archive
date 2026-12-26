// src: host.dll:0x287970, 0x287e90, 0x288ea0 (DetectKV3TextHeader, CKV3TextParserV2::Parse, CKV3TextParserV2::ParseValue, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Source 2 Tier1 KeyValues3 v2 text header detector and parser entry methods.

#include "kv3_textparser_common.h"

bool DetectKV3TextHeader(const char* pData, int nSize, CKV3FormatInfo* pOutFormat) {
    if (!pData) {
        return false;
    }
    bool bHasUtf8Bom = (nSize > 3 && (uint8_t)pData[0] == 0xEF && (uint8_t)pData[1] == 0xBB && (uint8_t)pData[2] == 0xBF);
    if (bHasUtf8Bom) {
        pData += 3;
        nSize -= 3;
    }
    if (nSize <= 0) {
        return false;
    }
    CUtlBuffer buf(pData, nSize + 1, 9);
    if (nSize > 2 && (uint8_t)pData[0] == 0xFF && (uint8_t)pData[1] == 0xFE) {
        int nUtf8Len = V_UTF16ToUTF8((const uint16_t*)(pData + 2), nullptr, 0, 4);
        char* pUtf8 = (char*)operator new((size_t)nUtf8Len);
        V_UTF16ToUTF8((const uint16_t*)(pData + 2), pUtf8, nUtf8Len, 4);
        buf.AssumeMemory(pUtf8, nUtf8Len, nUtf8Len, 9);
    }

    CUtlTextParser lexer(&buf, "(None)");
    lexer.SetDelimiters("{}[]=, \t\n'\":|;");
    KV3ID_t fmtId = g_KV3IDInvalid;
    CUtlString sFmtName;
    CUtlString sErr;
    bool bHeaderOk = false;
    {
        CParserToken encName;
        CParserToken encIdStr;
        CParserToken fmtName;
        CParserToken fmtIdStr;
        do {
            if (!lexer.ConsumeToken("<!--", false)) {
                sErr = "Bad header format (expected '<!--'";
                break;
            }
            if (!lexer.ConsumeToken("kv3", false)) {
                sErr = "Bad header format (expected 'kv3'";
                break;
            }
            if (!lexer.ConsumeToken("encoding", false)) {
                sErr = "Bad header format (expected 'encoding'";
                break;
            }
            if (!lexer.ConsumeToken(":", false)) {
                sErr = "Bad header format (expected ':'";
                break;
            }
            if (!lexer.ReadIdentifier(&encName)) {
                sErr = "Bad header format (expected encoding name)";
                break;
            }
            if (!lexer.ConsumeToken(":", false)) {
                sErr = "Bad header format (expected ':'";
                break;
            }
            if (!lexer.ConsumeToken("version", false)) {
                sErr = "Bad header format (expected 'version'";
                break;
            }
            if (!lexer.ConsumeToken("{", false) || !lexer.ReadToken(&encIdStr) || !lexer.ConsumeToken("}", false)) {
                sErr = "Bad header format (expected encoding uuid)";
                break;
            }
            if (!lexer.ConsumeToken("format", false)) {
                sErr = "Bad header format (expected 'format'";
                break;
            }
            if (!lexer.ConsumeToken(":", false)) {
                sErr = "Bad header format (expected ':'";
                break;
            }
            if (!lexer.ReadIdentifier(&fmtName)) {
                sErr = "Bad header format (expected format name)";
                break;
            }
            if (!lexer.ConsumeToken(":", false)) {
                sErr = "Bad header format (expected ':'";
                break;
            }
            if (!lexer.ConsumeToken("version", false)) {
                sErr = "Bad header format (expected 'version'";
                break;
            }
            if (!lexer.ConsumeToken("{", false) || !lexer.ReadToken(&fmtIdStr) || !lexer.ConsumeToken("}", false)) {
                sErr = "Bad header format (expected format uuid)";
                break;
            }
            if (!lexer.ConsumeToken("-->", false)) {
                sErr = "Bad header format (no closing marker)";
                break;
            }
            KV3ID_t encId;
            if (!Plat_UUIDFromString(&encId, encIdStr.GetString()) || !Plat_UUIDFromString(&fmtId, fmtIdStr.GetString())) {
                sErr = "Bad header format (malformed UUID)";
                break;
            }
            sFmtName = fmtName.GetString();
            if (V_stricmp_fast(encName.GetString(), g_KV3EncodingV2Text.m_pszName) != 0 || encId != g_KV3EncodingV2Text.m_ID) {
                sErr = "Bad header (unrecognized encoding specifier)";
                break;
            }
            bHeaderOk = true;
        } while (false);
    }
    if (!bHeaderOk) {
        return false;
    }
    if (pOutFormat) {
        pOutFormat->m_pszName = "";
        pOutFormat->m_ID = fmtId;
    }
    return true;
}

bool CKV3TextParserV2::Parse(bool bSkipHeader) {
    m_Lexer.Reset();
    if (!bSkipHeader) {
        CUtlString sErr;
        bool bHeaderOk = false;
        {
            CParserToken encName;
            CParserToken encIdStr;
            CParserToken fmtName;
            CParserToken fmtIdStr;
            do {
                if (!m_Lexer.ConsumeToken("<!--", false)) {
                    sErr = "Bad header format (expected '<!--'";
                    break;
                }
                if (!m_Lexer.ConsumeToken("kv3", false)) {
                    sErr = "Bad header format (expected 'kv3'";
                    break;
                }
                if (!m_Lexer.ConsumeToken("encoding", false)) {
                    sErr = "Bad header format (expected 'encoding'";
                    break;
                }
                if (!m_Lexer.ConsumeToken(":", false)) {
                    sErr = "Bad header format (expected ':'";
                    break;
                }
                if (!m_Lexer.ReadIdentifier(&encName)) {
                    sErr = "Bad header format (expected encoding name)";
                    break;
                }
                if (!m_Lexer.ConsumeToken(":", false)) {
                    sErr = "Bad header format (expected ':'";
                    break;
                }
                if (!m_Lexer.ConsumeToken("version", false)) {
                    sErr = "Bad header format (expected 'version'";
                    break;
                }
                if (!m_Lexer.ConsumeToken("{", false) || !m_Lexer.ReadToken(&encIdStr) || !m_Lexer.ConsumeToken("}", false)) {
                    sErr = "Bad header format (expected encoding uuid)";
                    break;
                }
                if (!m_Lexer.ConsumeToken("format", false)) {
                    sErr = "Bad header format (expected 'format'";
                    break;
                }
                if (!m_Lexer.ConsumeToken(":", false)) {
                    sErr = "Bad header format (expected ':'";
                    break;
                }
                if (!m_Lexer.ReadIdentifier(&fmtName)) {
                    sErr = "Bad header format (expected format name)";
                    break;
                }
                if (!m_Lexer.ConsumeToken(":", false)) {
                    sErr = "Bad header format (expected ':'";
                    break;
                }
                if (!m_Lexer.ConsumeToken("version", false)) {
                    sErr = "Bad header format (expected 'version'";
                    break;
                }
                if (!m_Lexer.ConsumeToken("{", false) || !m_Lexer.ReadToken(&fmtIdStr) || !m_Lexer.ConsumeToken("}", false)) {
                    sErr = "Bad header format (expected format uuid)";
                    break;
                }
                if (!m_Lexer.ConsumeToken("-->", false)) {
                    sErr = "Bad header format (no closing marker)";
                    break;
                }
                KV3ID_t encId;
                if (!Plat_UUIDFromString(&encId, encIdStr.GetString()) || !Plat_UUIDFromString(&m_FormatID, fmtIdStr.GetString())) {
                    sErr = "Bad header format (malformed UUID)";
                    break;
                }
                m_sFormatName = fmtName.GetString();
                if (V_stricmp_fast(encName.GetString(), g_KV3EncodingV2Text.m_pszName) != 0 || encId != g_KV3EncodingV2Text.m_ID) {
                    sErr = "Bad header (unrecognized encoding specifier)";
                    break;
                }
                bHeaderOk = true;
            } while (false);
        }

        if (!bHeaderOk) {
            Error(sErr.Get());
            return false;
        }
    }
    if (!ParseValue(m_pRoot)) {
        return false;
    }
    return m_bSuccess;
}

bool CKV3TextParserV2::ParseValue(KeyValues3* pTarget) {
    if (pTarget->HasMetaData()) {
        pTarget->SetSourceFileAndLine(m_Lexer.m_sDebugName.Get(), m_Lexer.GetCurrentLine());
    }

    while (m_Lexer.PeekIsIdentifier(0) && (m_Lexer.PeekToken(1, "|", false) || m_Lexer.PeekToken(1, ":", false))) {
        CParserToken flagTok;
        m_Lexer.ReadIdentifier(&flagTok);
        m_Lexer.ReadToken(nullptr);
        uint16_t nFlag = LookupKV3FlagByName(flagTok.GetString());
        if (!nFlag) {
            Error(CFmtStrN256("Unrecognized flag name '%s'", flagTok.GetString()).Access());
            Error("Expected '['");
            return false;
        }
        pTarget->SetFlag(nFlag, true);
    }

    if (m_Lexer.PeekToken(0, "[", false)) {
        return ParseArray(pTarget);
    }
    if (m_Lexer.PeekToken(0, "#", false) && m_Lexer.PeekToken(1, "[", false)) {
        return ParseBinaryBlob(pTarget);
    }
    if (m_Lexer.PeekToken(0, "{", false)) {
        return ParseTable(pTarget);
    }
    return ParseLiteral(pTarget);
}
