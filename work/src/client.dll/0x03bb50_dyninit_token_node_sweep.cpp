// FUN_03bb50 family (client.dll): file-scope dynamic initializers that link one static token node
// into a global list, hash its name to a string token and optionally register the token name.
// src: str "Dac"; str "Dac"
extern bool g_bRegisterStringTokens;
unsigned int MakeStringToken(const char* psz, unsigned int nSeed);
extern "C" __declspec(dllimport) void RegisterStringToken(unsigned int nToken, const char* psz, int a, bool b);
struct CTokenNode {
    void* m_pReserved;
    CTokenNode* m_pNext;
    void* m_pReserved1[2];
    unsigned int m_nToken;
    CTokenNode(const char* pszName);
};
extern CTokenNode* g_pTokenNodes;
inline CTokenNode::CTokenNode(const char* pszName) {
    m_pNext = g_pTokenNodes;
    g_pTokenNodes = this;
    unsigned int nToken = MakeStringToken(pszName, 0x31415926);
    if (g_bRegisterStringTokens) RegisterStringToken(nToken, pszName, 0, true);
    m_nToken = nToken;
}
static CTokenNode g_Node("Dac");
