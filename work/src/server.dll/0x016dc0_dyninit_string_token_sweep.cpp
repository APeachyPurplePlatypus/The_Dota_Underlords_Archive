// src: str "ItemID" (FUN_016dc0 family, server.dll: file-scope string-token initializers)
// hashes a name with a fixed seed, and registers it with vstdlib when token tracking is on.
extern "C" __declspec(dllimport) void RegisterStringToken(unsigned int nToken, const char* pszName, int nFlags, bool bAdd);
unsigned int HashStringToken(const char* pszName, unsigned int nSeed);
extern bool g_bTrackStringTokens;
extern const char g_szTokenName[];
class CStringToken {
public:
    CStringToken(const char* pszName) {
        m_nToken = HashStringToken(pszName, 0x31415926);
        if (g_bTrackStringTokens)
            RegisterStringToken(m_nToken, pszName, 0, true);
    }
    unsigned int m_nToken;
};
static CStringToken g_Token(g_szTokenName);

// variant that also keeps the name pointer (FUN_0935a0)
class CStringTokenNamed {
public:
    CStringTokenNamed(const char* pszName) {
        m_nToken = HashStringToken(pszName, 0x31415926);
        if (g_bTrackStringTokens)
            RegisterStringToken(m_nToken, pszName, 0, true);
        m_pszName = pszName;
    }
    unsigned int m_nToken;
    const char* m_pszName;
};
static CStringTokenNamed g_TokenNamed(g_szTokenName);
