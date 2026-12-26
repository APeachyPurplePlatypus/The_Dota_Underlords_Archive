#pragma once
// src: str "VStringTokenSystem001" (interface table entry client.dll:0xcb7618, global 0x111bb50)
#include <stdint.h>

#include "../client_softbody_attr_executor.h" // RegisterStringToken and the lower-case hash
#include "../tier1_containers.h"              // CUtlStringToken

class IStringTokenSystem {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0;
    virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0;
    virtual const char* FindStringForToken(CUtlStringToken token) = 0; // slot 11 (+0x58), src: client.dll:0x83a440; guess: name
};

extern IStringTokenSystem* g_pStringTokenSystem; // src: client.dll:0x111bb50

// The registered string of a token, "<unknown>" without one. guess: name; expanded in client.dll:0x83a498 and 0x83ad8b
inline const char* GetStringForToken(CUtlStringToken token) {
    const char* pszString = g_pStringTokenSystem ? g_pStringTokenSystem->FindStringForToken(token) : "";
    return *pszString ? pszString : "<unknown>";
}

// The token of a string, 0 for an empty one. src: public Source 2 SDK tier1/utlstringtoken.h MakeStringToken; expanded in client.dll:0x83a620
inline CUtlStringToken MakeStringToken(const char* pszString) {
    enum { STRINGTOKEN_MURMURHASH_SEED = 0x31415926 };
    CUtlStringToken token;
    if (pszString && *pszString) {
        token.m_nHashCode = SoftbodyMurmurHash2LowerCase(pszString, STRINGTOKEN_MURMURHASH_SEED);
        if (g_bSoftbodyRegisterStringTokens)
            RegisterStringToken(token.m_nHashCode, pszString, 0, true);
    } else {
        token.m_nHashCode = 0;
    }
    return token;
}

// The same token, set to 0 first and hashed only for a string that is not empty. guess: name (a constructor of the token from a string
// would do the same). The shipped code has both forms: here the 0 is stored before the string is tested (server.dll:0x6f43c0, 0x722580),
// above it is stored in the branch of the empty string (server.dll:0x4353c0). Read which one a caller has before compiling it; with a
// string literal both give the same code.
inline CUtlStringToken StringTokenOrZero(const char* pszString) {
    enum { STRINGTOKEN_MURMURHASH_SEED = 0x31415926 };
    CUtlStringToken token;
    if (pszString && *pszString) {
        token.m_nHashCode = SoftbodyMurmurHash2LowerCase(pszString, STRINGTOKEN_MURMURHASH_SEED);
        if (g_bSoftbodyRegisterStringTokens)
            RegisterStringToken(token.m_nHashCode, pszString, 0, true);
    }
    return token;
}
