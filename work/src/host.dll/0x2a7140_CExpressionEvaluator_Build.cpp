// src: host.dll:0x2a7140, 0x2a75a0 (Source 2 tier1/expressioncalculator.cpp CExpressionEvaluator::~CExpressionEvaluator & BuildExpression, 3-DLL shared, MSVC 14.29.30037 /Ob3)
// Boolean conditional expression evaluator destructor and recursive-descent expression builder.

#include <stddef.h>
#include <stdint.h>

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

typedef bool (*GetSymbolProc_t)(const char* pKey, void* pUserData);
typedef void (*SyntaxErrorProc_t)(const char* pReason, void* pUserData);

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
    ~CExpressionEvaluator();

private:
    char GetNextToken() {
        while (m_pExpression[m_CurPosition] == ' ' || m_pExpression[m_CurPosition] == '\t') {
            m_CurPosition++;
        }
        m_CurToken = m_pExpression[m_CurPosition++];
        return m_CurToken;
    }

    bool IsConditional(char c, bool& bValid) {
        if (c == '|' || c == '&') {
            char next = m_pExpression[m_CurPosition++];
            if ((m_CurToken & next) == m_CurToken) {
                bValid = true;
            } else if (m_pSyntaxErrorProc) {
                m_pSyntaxErrorProc(
                    CFmtStrN256("Bad expression operator: '%c%c', expected C style boolean expression operator.", c, next).Access(),
                    m_pErrorData);
                return false;
            }
            return true;
        }
        bValid = false;
        return true;
    }

    void FreeTree(ExprNode*& pTree);
    bool MakeFactor(ExprNode*& pTree);
    bool MakeTerm(ExprNode*& pTree) {
        bool bRet = MakeFactor(pTree);
        while (bRet && m_CurToken == '!') {
            ExprNode* pOld = pTree;
            pTree = new ExprNode;
            pTree->left = pOld;
            pTree->right = nullptr;
            pTree->kind = NOT;
            GetNextToken();
            bRet = MakeFactor(pTree->right);
        }
        return bRet;
    }
    bool BuildExpression(ExprNode*& pTree);

public:
    ExprNode* m_pExpressionTree;          // 0x00
    char m_CurToken;                      // 0x08
    const char* m_pExpression;            // 0x10
    int m_CurPosition;                    // 0x18
    char m_Identifier[128];               // 0x1c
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

CExpressionEvaluator::~CExpressionEvaluator() {
    if (m_pExpressionTree) {
        FreeTree(m_pExpressionTree->left);
        FreeTree(m_pExpressionTree->right);
        delete m_pExpressionTree;
        m_pExpressionTree = nullptr;
    }
}

bool CExpressionEvaluator::BuildExpression(ExprNode*& pTree) {
    if (!MakeTerm(pTree)) {
        return false;
    }
    bool bValid;
    for (;;) {
        if (!IsConditional(m_CurToken, bValid)) {
            return false;
        }
        if (!bValid) {
            return true;
        }
        char curToken = m_CurToken;
        ExprNode* pOld = pTree;
        pTree = new ExprNode;
        pTree->left = pOld;
        pTree->right = nullptr;
        pTree->kind = CONDITIONAL;
        pTree->data.cond = curToken;
        GetNextToken();
        if (!MakeTerm(pTree->right)) {
            return false;
        }
    }
}
