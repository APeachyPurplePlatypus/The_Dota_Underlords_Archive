// CScriptKeyValues::GetValue & CScriptPrecacheContext::GetValue.
// src: str "CScriptKeyValues", "CScriptPrecacheContext", "GetValue", "Reads a spawn key";
//      imp:vstdlib.dll!RegisterStringToken; server.dll:0xb3d650 / client.dll:0xa6edc0 (294 B)
//      and server.dll:0xb3d780 / client.dll:0xa6eef0 (297 B).

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/fieldtype.h"
#include "../../include/source2/tier1/utlleanvector.h"

extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nToken, const char* pszString, bool bCaseSensitive, bool bStore);

extern bool g_bRegisterStringTokens; // src: server.dll:0x125b31c, client.dll:0x112d9a8
uint32_t MurmurHash2LowerCase(const char* pString, uint32_t nSeed); // src: server.dll:0xbdf690, client.dll:0xbf8b40

enum EScriptKVFieldType : int16_t {
    SCRIPT_KV_FIELD_INT64 = 26,
};

// src: public Source 2 SDK public/variant.h (CVariantBase<CVariantDefaultAllocator> with AssignTo/CopyTo)
struct CScriptKVVariant {
    union {
        float m_flValue;
        double m_dValue;
        int32_t m_nValue;
        uint32_t m_uValue;
        int64_t m_nValue64;
        uint64_t m_u64;
        const char* m_pszString;
        void* m_pData;
    };
    int16_t m_type;   // +0x08
    uint16_t m_flags; // +0x0a

    CScriptKVVariant() {}
    explicit CScriptKVVariant(double flVal) : m_dValue(flVal), m_type(FIELD_FLOAT64), m_flags(0) {}
    CScriptKVVariant(const CScriptKVVariant& src) : m_type(0), m_flags(0) {
        src.CopyTo(this);
    }

    bool AssignTo(double* pOut) const;       // src: server.dll:0xb30d90, client.dll:0xa5e6a0
    void CopyTo(CScriptKVVariant* pDest) const; // src: server.dll:0x0a3130, client.dll:0x255250
};
static_assert(sizeof(CScriptKVVariant) == 0x10, "CScriptKVVariant size mismatch");

// src: CEntityKeyValues::KeyValueInfo_t (entity_common.h, sizeof 0x18)
struct CScriptKVEntry {
    CScriptKVVariant m_Value; // +0x00
    const char* m_pszKeyName; // +0x10
};
static_assert(sizeof(CScriptKVEntry) == 0x18, "CScriptKVEntry size mismatch");

extern const CScriptKVVariant g_EmptyScriptKVVariant; // src: server.dll:0x12be988, client.dll:0x1190d60

// src: public Source 2 SDK tier1/utlstringtoken.h
struct CScriptKVStringToken {
    uint32_t m_nHashCode;

    explicit CScriptKVStringToken(const char* pszName) {
        m_nHashCode = 0;
        if (pszName && pszName[0]) {
            uint32_t nHash = MurmurHash2LowerCase(pszName, 0x31415926u);
            m_nHashCode = nHash;
            if (g_bRegisterStringTokens) {
                RegisterStringToken(nHash, pszName, false, true);
            }
        }
    }

    bool operator==(const CScriptKVStringToken& other) const {
        return m_nHashCode == other.m_nHashCode;
    }
};
static_assert(sizeof(CScriptKVStringToken) == 0x04, "CScriptKVStringToken size mismatch");

// src: CEntityKeyValues (entity_common.h: m_Keys at +0x00, m_Values at +0x28)
class CScriptEntityKeyValues {
public:
    CUtlLeanVectorFixedGrowable<CScriptKVStringToken, 9, short> m_Keys; // +0x00
    CUtlLeanVector<CScriptKVEntry, short> m_Values;                     // +0x28
};
static_assert(offsetof(CScriptEntityKeyValues, m_Values) == 0x28, "CScriptEntityKeyValues::m_Values offset");

// src: str "CScriptKeyValues"
class CScriptKeyValues {
public:
    CScriptEntityKeyValues* m_pKeyValues; // +0x00

    CScriptKVVariant GetValue(const char* pszKey);
};

// src: str "CScriptKeyValues", "GetValue"; server.dll:0xb3d650 / client.dll:0xa6edc0
CScriptKVVariant CScriptKeyValues::GetValue(const char* pszKey) {
    CScriptKVStringToken token(pszKey);
    CScriptEntityKeyValues* pKV = m_pKeyValues;
    int nIndex = -1;
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        if (pKV->m_Keys[i] == token) {
            nIndex = i;
            break;
        }
    }
    const CScriptKVVariant* pVal = (nIndex >= 0) ? &pKV->m_Values[nIndex].m_Value : &g_EmptyScriptKVVariant;
    CScriptKVVariant temp;
    if (pVal->m_type == SCRIPT_KV_FIELD_INT64 || pVal->m_type == FIELD_UINT64) {
        double flVal;
        pVal->AssignTo(&flVal);
        temp.m_dValue = flVal;
        temp.m_type = FIELD_FLOAT64;
        temp.m_flags = 0;
        pVal = &temp;
    }
    return *pVal;
}

// src: str "CScriptPrecacheContext"
struct CPrecacheContextKeyValues {
    CScriptEntityKeyValues* m_pKeyValues; // +0x00
};

class CScriptPrecacheContext {
public:
    void* m_pResourceManifest;              // +0x00
    void* m_pEntityDesc;                    // +0x08
    void* m_pOwner;                         // +0x10
    void* m_pExtra;                         // +0x18
    CPrecacheContextKeyValues* m_pContext;  // +0x20

    CScriptKVVariant GetValue(const char* pszKey);
};

// src: str "CScriptPrecacheContext", "GetValue"; server.dll:0xb3d780 / client.dll:0xa6eef0
CScriptKVVariant CScriptPrecacheContext::GetValue(const char* pszKey) {
    CScriptKVStringToken token(pszKey);
    CScriptEntityKeyValues* pKV = m_pContext->m_pKeyValues;
    int nIndex = -1;
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        if (pKV->m_Keys[i] == token) {
            nIndex = i;
            break;
        }
    }
    const CScriptKVVariant* pVal = (nIndex >= 0) ? &pKV->m_Values[nIndex].m_Value : &g_EmptyScriptKVVariant;
    CScriptKVVariant temp;
    if (pVal->m_type == SCRIPT_KV_FIELD_INT64 || pVal->m_type == FIELD_UINT64) {
        double flVal;
        pVal->AssignTo(&flVal);
        temp.m_dValue = flVal;
        temp.m_type = FIELD_FLOAT64;
        temp.m_flags = 0;
        pVal = &temp;
    }
    return *pVal;
}
