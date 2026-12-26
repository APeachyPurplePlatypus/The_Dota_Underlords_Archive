// src: str "Unexpected game mode %s specified for challenge restriction" (0x1911f0, shares static map 0x12c90a0)
//      imp vstdlib.dll!RegisterStringToken
//      src: guess - CChallengeParamRegistrar::CChallengeParamRegistrar(uint16_t, const char*) (server.dll:0x20eaa0, 287 B)
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge.h"

extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszStr, const char* pszEnd, bool bStore);
uint32_t MurmurHash2LowerCase(const char* pString, uint32_t seed);
extern bool g_bUpdateStringTokenDatabase;

struct CChallengeStringToken {
    uint32_t m_nHashCode;

    CChallengeStringToken() : m_nHashCode(0) {}
    explicit CChallengeStringToken(const char* pszString) : m_nHashCode(0) {
        if (pszString && pszString[0] != '\0') {
            uint32_t nHash = MurmurHash2LowerCase(pszString, 0x31415926u);
            m_nHashCode = nHash;
            if (g_bUpdateStringTokenDatabase) {
                RegisterStringToken(nHash, pszString, nullptr, true);
            }
        }
    }
    bool operator==(const CChallengeStringToken& other) const { return m_nHashCode == other.m_nHashCode; }
};

template <>
struct HashFunctor<CChallengeStringToken> {
    uint32_t operator()(const CChallengeStringToken& key) const { return HashIntMix32(key.m_nHashCode); }
};

template <>
int CUtlHashMapLarge<CChallengeStringToken, uint16_t>::Insert(const CChallengeStringToken& key,
                                                              const uint16_t& insert);

static CUtlHashMapLarge<CChallengeStringToken, uint16_t>& GetChallengeParamMap() {
    static CUtlHashMapLarge<CChallengeStringToken, uint16_t> s_Map;
    return s_Map;
}

class CChallengeParamRegistrar {
public:
    CChallengeParamRegistrar(uint16_t nParamID, const char* pszName);
};

CChallengeParamRegistrar::CChallengeParamRegistrar(uint16_t nParamID, const char* pszName) {
    CChallengeStringToken token(pszName);
    GetChallengeParamMap().Insert(token, nParamID);
}
