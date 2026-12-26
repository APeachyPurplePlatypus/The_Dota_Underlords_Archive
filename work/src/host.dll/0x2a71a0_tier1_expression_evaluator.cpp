// src: Source 2 tier1/expressioncalculator.cpp CExpressionEvaluator & EvaluateConditional (verified via host.dll:0x2a71a0..0x2a7a7c, server.dll:0xbfda30..0xbfe310, client.dll:0xc22030..0xc22910 3-DLL mirrors)

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>

class IKeyValuesSystem {
public:
    virtual void RegisterSizeofKeyValues(int size) = 0;
    virtual void* AllocKeyValuesMemory(int size) = 0;
    virtual void FreeKeyValuesMemory(void* pMem) = 0;
    virtual int GetSymbolForString(const char* name, bool bCreate = true) = 0;
    virtual const char* GetStringForSymbol(int symbol) = 0;
    virtual void AddKeyValuesToMemoryLeakList(void* pMem, int name) = 0;
    virtual void RemoveKeyValuesFromMemoryLeakList(void* pMem) = 0;
    virtual void SetKeyValuesExpressionSymbol(const char* name, bool bValue) = 0;
    virtual bool GetKeyValuesExpressionSymbol(const char* name) = 0;
};

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) int Plat_GetOSType();
__declspec(dllimport) bool Plat_IsHighDPI();
__declspec(dllimport) IKeyValuesSystem* KeyValuesSystem();
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) int V_atoi(const char* str);
__declspec(dllimport) int V_vsnprintfWarnTrunc(char* pDest, int maxLenInCharacters, bool bQuietTruncation, const char* pFormat, va_list params);
}

class CFmtStrN256 {
public:
    virtual ~CFmtStrN256() {}
    CFmtStrN256(const char* pszFormat, ...);

    const char* Access() const { return m_szBuf; }

    bool m_bQuietTruncation;
    char m_szBuf[256];
    int m_nLength;
};

static_assert(sizeof(CFmtStrN256) == 0x110, "CFmtStrN256 size");

// host.dll:0x1b0790 (83 B)
CFmtStrN256::CFmtStrN256(const char* pszFormat, ...) {
    m_bQuietTruncation = false;
    va_list arg_ptr;
    va_start(arg_ptr, pszFormat);
    m_nLength = V_vsnprintfWarnTrunc(m_szBuf, 256, false, pszFormat, arg_ptr);
    va_end(arg_ptr);
}

typedef bool (*GetSymbolProc_t)(const char* pKey, void* pUserData);
typedef void (*SyntaxErrorProc_t)(const char* pReason, void* pUserData);

static void DefaultSyntaxErrorProc(const char*, void*) {}

// host.dll:0x2a71a0 (351 B)
static bool DefaultConditionalSymbolProc(const char* pKey, void*) {
    if (*pKey == '$') {
        pKey++;
    }
    if (V_stricmp_fast(pKey, "WIN32") == 0) {
        return true;
    }
    if (V_stricmp_fast(pKey, "WINDOWS") == 0) {
        return true;
    }
    if (V_stricmp_fast(pKey, "X360") == 0) {
        return false;
    }
    if (V_stricmp_fast(pKey, "PS3") == 0) {
        return false;
    }
    if (V_stricmp_fast(pKey, "OSX") == 0) {
        return false;
    }
    if (V_stricmp_fast(pKey, "LINUX") == 0) {
        return false;
    }
    if (V_stricmp_fast(pKey, "POSIX") == 0) {
        return false;
    }
    if (V_stricmp_fast(pKey, "WINXP") == 0) {
        return Plat_GetOSType() == 7;
    }
    if (V_stricmp_fast(pKey, "GAMECONSOLE") == 0) {
        return false;
    }
    if (V_stricmp_fast(pKey, "DEMO") == 0) {
        return false;
    }
    (void)V_stricmp_fast(pKey, "LOWVIOLENCE");
    if (V_stricmp_fast(pKey, "HIGHDPI") == 0) {
        return Plat_IsHighDPI();
    }
    return KeyValuesSystem()->GetKeyValuesExpressionSymbol(pKey);
}

enum Kind {
    CONDITIONAL = 0,
    NOT = 1,
    LITERAL = 2,
};

struct ExprNode {
    ExprNode* left;
    ExprNode* right;
    Kind kind;
    union {
        char cond;
        bool value;
    } data;
};

static_assert(sizeof(ExprNode) == 0x18, "ExprNode size");

class CExpressionEvaluator {
public:
    bool Evaluate(bool& result, const char* pInfixExpression,
                  GetSymbolProc_t pGetSymbolProc = nullptr,
                  SyntaxErrorProc_t pSyntaxErrorProc = nullptr,
                  void* pSymbolData = nullptr,
                  void* pErrorData = nullptr);

private:
    char GetNextToken();
    bool MakeTerm(ExprNode*& pTree);
    bool BuildExpression(ExprNode*& pTree);
    bool MakeFactor(ExprNode*& pTree);
    bool SimplifyNode(ExprNode*& pTree);
    void FreeTree(ExprNode*& pTree);

    bool IsIdentifierChar(char c) const {
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';
    }

public:
    ExprNode* m_pExpressionTree;   // 0x00
    char m_CurToken;               // 0x08
    const char* m_pExpression;     // 0x10
    int m_CurPosition;             // 0x18
    char m_Identifier[128];        // 0x1c
    GetSymbolProc_t m_pGetSymbolProc;     // 0xa0
    SyntaxErrorProc_t m_pSyntaxErrorProc; // 0xa8
    void* m_pSymbolData;                  // 0xb0
    void* m_pErrorData;                   // 0xb8
};

static_assert(offsetof(CExpressionEvaluator, m_CurToken) == 0x08, "m_CurToken");
static_assert(offsetof(CExpressionEvaluator, m_pExpression) == 0x10, "m_pExpression");
static_assert(offsetof(CExpressionEvaluator, m_CurPosition) == 0x18, "m_CurPosition");
static_assert(offsetof(CExpressionEvaluator, m_Identifier) == 0x1c, "m_Identifier");
static_assert(offsetof(CExpressionEvaluator, m_pGetSymbolProc) == 0xa0, "m_pGetSymbolProc");
static_assert(offsetof(CExpressionEvaluator, m_pSyntaxErrorProc) == 0xa8, "m_pSyntaxErrorProc");
static_assert(offsetof(CExpressionEvaluator, m_pSymbolData) == 0xb0, "m_pSymbolData");
static_assert(offsetof(CExpressionEvaluator, m_pErrorData) == 0xb8, "m_pErrorData");

inline char CExpressionEvaluator::GetNextToken() {
    while (m_pExpression[m_CurPosition] == ' ' || m_pExpression[m_CurPosition] == '\t') {
        m_CurPosition++;
    }
    m_CurToken = m_pExpression[m_CurPosition++];
    return m_CurToken;
}

// host.dll:0x2a7550 (75 B)
void CExpressionEvaluator::FreeTree(ExprNode*& pTree) {
    if (!pTree) {
        return;
    }
    FreeTree(pTree->left);
    FreeTree(pTree->right);
    delete pTree;
    pTree = nullptr;
}

// host.dll:0x2a79e0 (37 + 106 + 13 = 156 B)
bool CExpressionEvaluator::SimplifyNode(ExprNode*& pTree) {
    if (!pTree) {
        return false;
    }
    bool leftVal = SimplifyNode(pTree->left);
    bool rightVal = SimplifyNode(pTree->right);

    switch (pTree->kind) {
        case CONDITIONAL:
            if (pTree->data.cond == '&') {
                pTree->data.value = leftVal && rightVal;
            } else {
                pTree->data.value = leftVal || rightVal;
            }
            break;
        case NOT:
            pTree->data.value = !rightVal;
            break;
        case LITERAL:
            break;
    }
    pTree->kind = LITERAL;
    return pTree->data.value;
}

// host.dll:0x2a7300 (579 B)
bool CExpressionEvaluator::Evaluate(bool& result, const char* pInfixExpression,
                                    GetSymbolProc_t pGetSymbolProc,
                                    SyntaxErrorProc_t pSyntaxErrorProc,
                                    void* pSymbolData,
                                    void* pErrorData) {
    if (!pInfixExpression) {
        return false;
    }

    m_pGetSymbolProc = pGetSymbolProc ? pGetSymbolProc : DefaultConditionalSymbolProc;
    m_pSymbolData = pSymbolData;
    m_pSyntaxErrorProc = pSyntaxErrorProc ? pSyntaxErrorProc : DefaultSyntaxErrorProc;
    m_pErrorData = pErrorData;

    char szBuffer[512];
    if (pInfixExpression[0] == '[') {
        size_t len = strlen(pInfixExpression);
        if (static_cast<unsigned int>(len + 1) > sizeof(szBuffer)) {
            return false;
        }
        _V_strncpy(szBuffer, pInfixExpression + 1, static_cast<int>(len));
        int nEnd = static_cast<int>(len - 2);
        if (szBuffer[nEnd] == ']') {
            szBuffer[nEnd] = '\0';
        }
        if (m_pSyntaxErrorProc && (strchr(szBuffer, '[') || strchr(szBuffer, ']'))) {
            m_pSyntaxErrorProc(
                CFmtStrN256("Bad expression syntax: '%s', expected a single matching pair of enclosing braces.", pInfixExpression).Access(),
                m_pErrorData);
            return false;
        }
        pInfixExpression = szBuffer;
    }

    m_pExpression = pInfixExpression;
    m_pExpressionTree = nullptr;
    m_CurPosition = 0;
    m_CurToken = '\0';
    GetNextToken();

    bool bSuccess = BuildExpression(m_pExpressionTree);
    if (bSuccess) {
        result = SimplifyNode(m_pExpressionTree);
    }
    FreeTree(m_pExpressionTree);
    m_pExpressionTree = nullptr;
    return bSuccess;
}
