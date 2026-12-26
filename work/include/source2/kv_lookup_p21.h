#pragma once
// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp;
//      RTTI (.?AVCKeyValuesDumpContextAsDevMsg@@ in client.dll);
//      imp:tier0.dll!KeyValuesSystem, tier0.dll!DevMsg, tier0.dll!Msg;
//      str "}\n", "%s";
//      verified against server.dll:0xbdf8e0..0xbe8260 & client.dll:0xbfc660..0xc05310 (paired KeyValues ops)
//      and client.dll:0xbfef70..0xbff040 (CKeyValuesDumpContextAsDevMsg).
// Standalone Source 2 Tier1 KeyValues lookup, setter & DevMsg dump context declarations
// (reads frozen tier1/keyvalues.h 100% read-only; zero frozen-header edits, zero opaque filler, zero ODR dupes).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <malloc.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/keyvalues.h"

extern "C" {
__declspec(dllimport) void DevMsg(int nLevel, const char* pMsg, ...); // src: imp:tier0.dll!DevMsg
__declspec(dllimport) void Msg(const char* pMsg, ...);                // src: imp:tier0.dll!Msg
}

// CKeyValuesSymbol: now declared in tier1/keyvalues.h (i8, 2026-11-28)

// src: server.dll:0xbdfc60..0xbe8260 / client.dll:0xbfc930..0xc05310 (paired Tier1 KeyValues lookup/set ops)
#pragma pack(push, 4)
class CKeyValuesLookupOps : public CKeyValuesTier1 {
public:
    CKeyValuesLookupOps* FindKeyBySymbolCreate(int nKeySymbol);                               // src: server.dll:0xbdfd10
    CKeyValuesLookupOps* FindKeyInternal(const char* pszKeyName, int* pOutSym, bool bCreate); // src: server.dll:0xbe0480
    void SetStringValue(const char* pszValue);                                                // src: server.dll:0xbe19e0
    bool LoadFromBufferEx(const char* pszResource, const char* pszBuf, const char* pszPathID,
                          int nBufLen, bool bFlagA, bool bFlagB);                             // src: server.dll:0xbe6b40

    void SetIntBySymbol(int nKeySymbol, int nValue);                                          // src: server.dll:0xbdfc60 / client.dll:0xbfc930 (173 B x2)
    bool ForwardLoadFromBuffer(const char* pszPathID, int nBufLen, bool bFlagB, bool bFlagA); // src: server.dll:0xbe7990 / client.dll:0xc04a40 (41 B x2)

    static CKeyValuesLookupOps* FindKeySafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, bool bCreate); // src: server.dll:0xbe03b0 / client.dll:0xbfd230 (53 B x2)
    static int GetDataTypeSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName);                            // src: server.dll:0xbe0830 / client.dll:0xbfd6b0 (59 B x2)
    static bool IsEmptySafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName);                               // src: server.dll:0xbe1e30 / client.dll:0xbfed30 (77 B x2)
    static void SetFloatSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, float flValue);               // src: server.dll:0xbe7f40 / client.dll:0xc04ff0 (205 B x2)
    static void SetIntSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, int nValue);                    // src: server.dll:0xbe8010 / client.dll:0xc050c0 (203 B x2)
    static void SetPtrSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, void* pValue);                  // src: server.dll:0xbe8150 / client.dll:0xc05200 (204 B x2)
    static void SetStringSafe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, const char* pszValue);       // src: server.dll:0xbe8220 / client.dll:0xc052d0 (61 B x2)
    static void SetUint64Safe(CKeyValuesLookupOps* pSelf, const char* pszKeyName, uint64_t nValue);            // src: server.dll:0xbe8260 / client.dll:0xc05310 (204 B x2)
};
#pragma pack(pop)
static_assert(sizeof(CKeyValuesLookupOps) == sizeof(CKeyValuesTier1), "CKeyValuesLookupOps size");

// src: RTTI (.?AVCKeyValuesDumpContextAsDevMsg@@ in client.dll:0xe448c0)
class CKeyValuesDumpContextAsDevMsg {
public:
    virtual bool KvBeginKey(CKeyValuesTier1* pVal, int nIndentLevel);   // slot 0 (+0x00)
    virtual bool KvWriteValue(CKeyValuesTier1* pVal, int nIndentLevel); // slot 1 (+0x08)
    virtual bool KvEndKey(CKeyValuesTier1* pVal, int nIndentLevel);     // slot 2 (+0x10), client.dll:0xbfef70 (63 B, exact-refs)
    virtual bool KvWriteIndent(int nIndentLevel);                       // slot 3 (+0x18), client.dll:0xbfefb0 (137 B, exact-refs)
    virtual bool KvWriteText(const char* pszText);                      // slot 4 (+0x20), client.dll:0xbff040 (54 B, exact-refs)

    int m_nDevLevel; // +0x08
};
static_assert(offsetof(CKeyValuesDumpContextAsDevMsg, m_nDevLevel) == 0x08, "CKeyValuesDumpContextAsDevMsg::m_nDevLevel");
