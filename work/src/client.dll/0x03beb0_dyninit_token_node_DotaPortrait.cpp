// client.dll 0x03beb0 (95 B): file-scope dynamic initializer of one static token node, same shape as the
// FUN_03bb50 family (0x03bb50_dyninit_token_node_sweep.cpp) but its own static: the node at .data 0x10b3730 named "DotaPortrait".
// src: str "DotaPortrait" @ 0xd484b8; imp:vstdlib.dll!RegisterStringToken; FUN_bf8b40 (MakeStringToken)
extern bool g_bRegisterStringTokens;
unsigned int MakeStringToken(const char* psz, unsigned int nSeed); // src: FUN_bf8b40
extern "C" __declspec(dllimport) void RegisterStringToken(unsigned int nToken, const char* psz, int a, bool b); // src: imp:vstdlib.dll!RegisterStringToken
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
// guess: variable name; the node object is .data 0x10b3730
static CTokenNode g_DotaPortraitNode("DotaPortrait");
