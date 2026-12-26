// src: public/tier1/utltextparser.h, tier1/utltextparser.cpp
//      host.dll:0x2a57f0 (330B x3; str "true" @ 0x33aaf8, "false" @ 0x33ab00)
// Reconstructed Source 2 Translation Unit: tier1/utltextparser.cpp (identifier validation)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include <stddef.h>
#include <stdint.h>

class CUtlTextParserToken {
public:
    const char* m_pTokenBuf;    // +0x00
    uint64_t m_nReserved;       // +0x08
    const char* m_pCurStart;    // +0x10
    const char* m_pCurEnd;      // +0x18

    static int AsciiToLower(char c) {
        if (c >= 'A' && c <= 'Z') {
            return c + 32;
        }
        return c;
    }

    bool EqualsIgnoreCase(const char* pLiteral) const {
        const char* p = m_pCurStart;
        const char* pEnd = m_pCurEnd;
        while (p != pEnd) {
            char cLit = *pLiteral;
            if (!cLit) {
                return false;
            }
            if (AsciiToLower(*p) != AsciiToLower(cLit)) {
                return false;
            }
            ++pLiteral;
            ++p;
        }
        return *pLiteral == '\0';
    }

    bool IsValidIdentifier(bool bAllowBoolLiterals, bool bAllowQualified) const; // src: host.dll:0x2a57f0 (330B x3)
};

bool CUtlTextParserToken::IsValidIdentifier(bool bAllowBoolLiterals, bool bAllowQualified) const { // src: host.dll:0x2a57f0 (330B x3)
    const char* pStart = m_pCurStart;
    if (!pStart) {
        return false;
    }
    const char* pEnd = m_pCurEnd;
    if (!pEnd || pStart == pEnd) {
        return false;
    }
    for (const char* p = pStart; p != pEnd; ++p) {
        unsigned char ch = static_cast<unsigned char>(*p);
        if (bAllowQualified) {
            if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || ch == '_' || ch == ':' || ch == '.') {
                continue;
            }
        } else {
            if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || ch == '_') {
                continue;
            }
        }
        if (p == pStart || ch < '0' || ch > '9') {
            return false;
        }
    }
    if (!bAllowBoolLiterals) {
        if (EqualsIgnoreCase("true") || EqualsIgnoreCase("false")) {
            return false;
        }
    }
    return true;
}
