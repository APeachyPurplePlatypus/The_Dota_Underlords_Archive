// src: str "(None)", ";:", ":", "%f %f %f %f %f %f %f"; imp:tier0.dll!V_sscanf;
//      mathlib CTransform / Vector / Quaternion (vec3_origin @ 0x12557a0, quat_identity @ 0x1134be0)
//      guess - parses colon-delimited name:transform lines into a named transform table (server.dll:0xba5590, 467 B)

#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN

#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

#include "source2/mathlib/transform_simd.h"
#include "source2/mathlib_types.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) int V_sscanf(const char* buffer, const char* format, ...); // src: imp:tier0.dll!V_sscanf

extern const Vector vec3_origin;      // src: server.dll:0x12557a0
extern const Quaternion quat_identity; // src: server.dll:0x1134be0

// src: guess - parsed token object used by CUtlTextParser (ctor server.dll:0xbfa430, dtor 0xbfa650, GetString 0xbfa730)
class CTextParserToken {
public:
    CTextParserToken();  // src: server.dll:0xbfa430
    ~CTextParserToken(); // src: server.dll:0xbfa650

    const char* GetString() const; // src: server.dll:0xbfa730

    CUtlString m_strValue; // +0x00
    int32_t m_nLine;       // +0x08
    int32_t m_nColumn;     // +0x0c
    int32_t m_nTokenType;  // +0x10
    int32_t m_nFlags;      // +0x14
    const char* m_pszFile; // +0x18
    int64_t m_nOffset;     // +0x20
};
static_assert(sizeof(CTextParserToken) == 0x28, "CTextParserToken size");

// src: guess - text lexer/parser used in modellib/resource parsing (ctor server.dll:0xbfa570, dtor 0x766110)
class CUtlTextParser {
public:
    CUtlTextParser();  // src: server.dll:0xbfa570
    ~CUtlTextParser(); // src: server.dll:0x766110

    void InitFromString(const char* pszText, const char* pszFilename); // src: server.dll:0xbfab70
    void SetCaseSensitive(bool bCaseSensitive);                        // src: server.dll:0xbfc170
    void SetBreakChars(const char* pszBreakChars);                     // src: server.dll:0xbfc160
    bool ReadToken(CTextParserToken& token);                           // src: server.dll:0xbfa870
    bool ExpectToken(const char* pszExpected, bool bCaseSensitive);    // src: server.dll:0xbfa9d0

    uint8_t m_aCharClassTable[256];                     // +0x000
    CUtlBuffer* m_pInputBuffer;                         // +0x100
    CUtlVectorFixedGrowable<CTextParserToken, 8> m_vecLookahead; // +0x108
    int32_t m_nCursorPos;                               // +0x260
    const char* m_pLineStart;                           // +0x268
    const char* m_pBufferCur;                           // +0x270
    const char* m_pBufferEnd;                           // +0x278
    int32_t m_nLastToken;                               // +0x280
    int32_t m_nTokenDepth;                              // +0x284
    int32_t m_nLineNumber;                              // +0x288
    CUtlString m_strFilename;                           // +0x290
    int32_t m_nParseFlags;                              // +0x298
    void* m_pErrorContext;                              // +0x2a0
    void* m_pUserData;                                  // +0x2a8
    bool m_bSkipWhitespace;                             // +0x2b0
    bool m_bSkipNewlines;                               // +0x2b1
    bool m_bSkipComments;                               // +0x2b2
    bool m_bCaseSensitive;                              // +0x2b3
    CUtlBuffer m_OwnedBuffer;                           // +0x2b8
};
static_assert(offsetof(CUtlTextParser, m_OwnedBuffer) == 0x2b8, "m_OwnedBuffer");
static_assert(sizeof(CUtlTextParser) == 0x2f8, "CUtlTextParser size");

static inline CTransform MakeTransform(const Vector& vPos, const Quaternion& qRot) {
    CTransform result;
    result.m_vPosition.m_Value = _mm_setr_ps(vPos.x, vPos.y, vPos.z, 0.0f);
    result.m_orientation.m_Value = _mm_setr_ps(qRot.x, qRot.y, qRot.z, qRot.w);
    return result;
}

class CNamedTransformTable {
public:
    void SetNamedTransform(const char* pszName, const CTransform& transform); // src: server.dll:0xba5260
    void ParseFromString(const char* pszText);                                // server.dll:0xba5590
};

// server.dll:0xba5590 (467 B)
void CNamedTransformTable::ParseFromString(const char* pszText) {
    CUtlTextParser parser;
    parser.InitFromString(pszText, "(None)");
    parser.SetCaseSensitive(false);
    parser.SetBreakChars(";:");

    CTextParserToken tokName;
    while (parser.ReadToken(tokName)) {
        if (tokName.GetString()[0] == ';') {
            continue;
        }
        const char* pszName = tokName.GetString();
        if (!parser.ExpectToken(":", false)) {
            break;
        }
        CTextParserToken tokValue;
        parser.ReadToken(tokValue);

        Vector vPos;
        vPos = vec3_origin;
        Quaternion qRot = quat_identity;
        const char* pszVal = tokValue.GetString();
        if (V_sscanf(pszVal, "%f %f %f %f %f %f %f",
                     &vPos.x, &vPos.y, &vPos.z,
                     &qRot.x, &qRot.y, &qRot.z, &qRot.w) == 7) {
            SetNamedTransform(pszName, MakeTransform(vPos, qRot));
        }
    }
}
