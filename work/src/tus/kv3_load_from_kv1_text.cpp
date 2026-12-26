// server.dll:0xb653f0 (370 B), 0xb65570 (435 B), 0xb65db0 (861 B), 0xb64fe0 (702 B)
// src: public Source 2 SDK tier1/keyvalues3.h LoadKV3FromKV1Text_Translated (the parameters in their order; the last one of the SDK is
//      not there in this build); strings of the reader "_root_keyname", "Bad keyname",
//      "Expected value.", "Expected value after =", "Bad value". The UTF-16 part is that of the other text loaders
//      (server.dll:0xb63b90, host.dll:0x287970).
//      guess: name, members and size of the reader class, which has no RTTI
#include "source2/tier1/kv3_json_parser.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/splitstring.h"
#include "source2/tier1/utlvector.h"

#include <errno.h>
#include <limits.h>

extern "C" __declspec(dllimport) void V_SetErrno(int nError); // src: imp:tier0.dll!V_SetErrno
extern "C" __declspec(dllimport) int V_GetErrno();            // src: imp:tier0.dll!V_GetErrno
extern "C" __declspec(dllimport) int V_UTF16ToUTF8(const uint16_t* pUTF16, char* pUTF8, int cubDestSizeInBytes, int ePolicy); // src: imp:tier0.dll!V_UTF16ToUTF8

enum KV1TextEscapeBehavior_t : int { // public SDK names
    KV1TEXT_ESC_BEHAVIOR_UNK1 = 0,
    KV1TEXT_ESC_BEHAVIOR_UNK2 = 1,
};
struct KV1ToKV3Translation_t;       // public SDK name

// Reads KeyValues text into a KeyValues3 tree (constructor server.dll:0xb64c70)
class CKV1TextReader {
public:
    CKV1TextReader(KeyValues3* pKV, CUtlStringKV3* pError, CUtlBuffer& buf, const char* pszName, KV1TextEscapeBehavior_t eEscapes,
                   const KV1ToKV3Translation_t* pTranslations, int nTranslations); // src: server.dll:0xb64c70
    ~CKV1TextReader();                                                              // src: server.dll:0xb64fe0
    bool Read();                                                                    // src: server.dll:0xb65570

private:
    void Error(const char* pszMsg);                       // src: server.dll:0xb66110
    // The translation whose name pattern fits the names on the stack, or null
    const KV1ToKV3Translation_t* FindTranslation() const;                          // src: server.dll:0xb66220 guess: name
    bool ReadValue(KeyValues3* pTarget, const KV1ToKV3Translation_t* pTranslation); // src: server.dll:0xb65db0 guess: name
    bool ReadTable(KeyValues3* pTarget, const KV1ToKV3Translation_t* pTranslation); // src: server.dll:0xb65730 guess: name

    // The name path of one translation, split at '/'
    struct NamePattern_t {
        CUtlVectorFixedGrowable<CKV3MemberName, 8> m_Names; // +0x00
        CSplitString m_Parts;                               // +0x98 owns the text of the names
    };
    static_assert(sizeof(NamePattern_t) == 0xb8, "NamePattern_t size");

    bool m_bSuccess;                                           // +0x000
    CUtlTextParserV1 m_Lexer;                                  // +0x008
    KeyValues3* m_pKV;                                         // +0x300
    CUtlStringKV3* m_pError;                                   // +0x308
    CUtlBuffer* m_pBuffer;                                     // +0x310
    KV1TextEscapeBehavior_t m_eEscapes;                        // +0x318
    CUtlVectorFixedGrowable<CKV3MemberName, 8> m_NameStack;    // +0x320
    const KV1ToKV3Translation_t* m_pTranslations;              // +0x3b8
    int m_nTranslations;                                       // +0x3c0
    CUtlVectorFixedGrowable<NamePattern_t*, 8> m_NamePatterns; // +0x3c8 one for each translation
};
static_assert(sizeof(CKV1TextReader) == 0x420, "CKV1TextReader size");

bool LoadKV3FromKV1Text_Translated(KeyValues3* pKV, CUtlStringKV3* pError, const char* pszInput, KV1TextEscapeBehavior_t eEscapes,
                                   const KV1ToKV3Translation_t* pTranslations, int nTranslations, const char* pszName) {
    int nLen = static_cast<int>(strlen(pszInput));
    CUtlBuffer buf(pszInput, nLen + 1, CUtlBuffer::TEXT_BUFFER | CUtlBuffer::READ_ONLY);
    if (HasUTF16ByteOrderMark(pszInput, nLen)) {
        const uint16_t* pUTF16 = reinterpret_cast<const uint16_t*>(pszInput + 2);
        int nUTF8Size = V_UTF16ToUTF8(pUTF16, nullptr, 0, 4);
        char* pUTF8 = new char[nUTF8Size];
        V_UTF16ToUTF8(pUTF16, pUTF8, nUTF8Size, 4);
        buf.AssumeMemory(pUTF8, nUTF8Size, nUTF8Size, CUtlBuffer::TEXT_BUFFER | CUtlBuffer::READ_ONLY);
    }
    CKV1TextReader reader(pKV, pError, buf, pszName, eEscapes, pTranslations, nTranslations);
    return reader.Read();
}

static void SetInt64(KeyValues3* pTarget, int64_t nValue) {
    if (pTarget->m_nTypeEx != 3)
        pTarget->ChangeType(3);
    pTarget->m_nValue = nValue;
}

static void SetUInt64(KeyValues3* pTarget, uint64_t nValue) {
    if (pTarget->m_nTypeEx != 4)
        pTarget->ChangeType(4);
    pTarget->m_nValue = nValue;
}

CKV1TextReader::~CKV1TextReader() {
    m_NamePatterns.PurgeAndDeleteElements();
}

static uint64_t ParseHexDigits(const char* pszText, int nFirst, int nEnd) {
    uint64_t nValue = 0;
    for (int i = nFirst; i < nEnd; ++i) {
        char ch = pszText[i];
        if (ch >= 'a')
            ch -= 'a' - '9' - 1;
        else if (ch >= 'A')
            ch -= 'A' - '9' - 1;
        nValue = (nValue << 4) + (ch - '0');
    }
    return nValue;
}

// Stores a number as such if the whole text is one, and everything else as a string
static void SetValueFromText(KeyValues3* pTarget, const char* pszText) {
    int nLen = static_cast<int>(strlen(pszText));
    const char* pszEnd = pszText + nLen;
    char* pszIntEnd;
    int64_t nValue = V_strtoi64(pszText, &pszIntEnd, 10);
    bool bFitsInt32 = nValue >= INT_MIN && nValue <= INT_MAX;
    V_SetErrno(0);
    char* pszFloatEnd;
    float flValue = static_cast<float>(V_strtod(pszText, &pszFloatEnd));
    bool bOutOfRange = V_GetErrno() == ERANGE;
    if (*pszText) {
        if (nLen == 18 && pszText[0] == '0' && pszText[1] == 'x') {
            SetUInt64(pTarget, ParseHexDigits(pszText, 2, 18));
            return;
        }
        if (pszFloatEnd > pszIntEnd && pszFloatEnd == pszEnd && !bOutOfRange) {
            pTarget->SetDoubleInline(flValue);
            return;
        }
        if (pszIntEnd == pszEnd && bFitsInt32) {
            SetInt64(pTarget, nValue);
            return;
        }
    }
    pTarget->SetString(pszText);
}

bool CKV1TextReader::ReadValue(KeyValues3* pTarget, const KV1ToKV3Translation_t* pTranslation) {
    KeyValues3MetaOps* pMeta = static_cast<KeyValues3MetaOps*>(pTarget);
    if (pMeta && pMeta->HasMetaData())
        pMeta->SetSourceLocation(m_Lexer.m_sDebugName.Get(), m_Lexer.GetCurrentLine());
    if (m_Lexer.PeekToken(0, "{", false))
        return ReadTable(pTarget, pTranslation);
    CParserToken token;
    if (!m_Lexer.ReadToken(&token)) {
        Error("Expected value.");
        return false;
    }
    if (token.IsEqual("=", false) && !m_Lexer.ReadToken(&token)) {
        Error("Expected value after =");
        return false;
    }
    if (token.IsQuotedString()) {
        CBufferStringFixed<128> sValue;
        if (m_eEscapes == KV1TEXT_ESC_BEHAVIOR_UNK2)
            token.CopyUnescaped(&sValue);
        else
            token.CopyWithoutEscapes(&sValue);
        if (pTarget)
            SetValueFromText(pTarget, sValue.Get());
        return true;
    }
    if (token.IsEqual("{", false) || token.IsEqual("}", false) || token.IsEqual("=", false)) {
        Error("Bad value");
        return false;
    }
    if (pTarget)
        pTarget->SetString(token.GetString());
    return true;
}

bool CKV1TextReader::Read() {
    m_Lexer.Reset();
    CBufferStringFixed<128> sRootName;
    bool bNameValid = true;
    {
        CParserToken token;
        m_Lexer.ReadToken(&token);
        if (token.IsQuotedString()) {
            if (m_eEscapes == KV1TEXT_ESC_BEHAVIOR_UNK2)
                token.CopyUnescaped(&sRootName);
            else
                token.CopyWithoutEscapes(&sRootName);
        } else if (token.IsEqual("{", false) || token.IsEqual("}", false) || token.IsEqual("=", false)) {
            Error("Bad keyname");
            bNameValid = false;
        } else {
            token.CopyTo(&sRootName);
        }
    }
    if (bNameValid) {
        if (!ReadValue(m_pKV, FindTranslation()))
            m_bSuccess = false;
        if (m_bSuccess) {
            if (sRootName.Length() && m_pKV->GetType() == 9)
                m_pKV->SetMemberString(CKV3MemberName(0xcf2509d5, "_root_keyname"), sRootName.Get());
            return true;
        }
    }
    m_pKV->SetToNull();
    return false;
}
