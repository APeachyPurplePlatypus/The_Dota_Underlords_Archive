// src: str "Bad expression token: %c" (server.dll:0xbfe070, host.dll:0x2a77e0, client.dll:0xc22670)
// tier1 expression evaluator (Source SDK exprevaluator.cpp lineage): CExpressionEvaluator::MakeFactor with the
// IsIdentifierOrConstant helper inlined (both branches end in the shared "i < MAX_IDENTIFIER_LEN - 1" test).
// Class layout as in work/src/host.dll/0x2a71a0_tier1_expression_evaluator.cpp and 0x2a7140_CExpressionEvaluator_Build.cpp.
// Recipe: tier1 area, 14.29.30037 valve /fp:fast.
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier1/kv3_textparser.h" // CFmtStrN256 (public/tier1/fmtstr.h)

extern "C" __declspec(dllimport) int V_atoi(const char* str);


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

#define MAX_IDENTIFIER_LEN 128

// tier1 strtools-style character classes (char overloads; the shipped code tests A-Z, a-z, 0-9 in this order).
inline bool V_isdigit(char c) { return c >= '0' && c <= '9'; }
inline bool V_isalpha(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
inline bool V_isalnum(char c) { return V_isalpha(c) || V_isdigit(c); }

class CExpressionEvaluator {
private:
    char GetNextToken() {
        while (m_pExpression[m_CurPosition] == ' ' || m_pExpression[m_CurPosition] == '\t') {
            m_CurPosition++;
        }
        m_CurToken = m_pExpression[m_CurPosition++];
        return m_CurToken;
    }
    bool IsNotOp(char token) const { return token == '!'; }
    bool IsIdentifierOrConstant();
    bool BuildExpression(ExprNode*& pTree);
public:
    bool MakeFactor(ExprNode*& pTree);

    ExprNode* m_pExpressionTree;          // 0x00
    char m_CurToken;                      // 0x08
    const char* m_pExpression;            // 0x10
    int m_CurPosition;                    // 0x18
    char m_Identifier[MAX_IDENTIFIER_LEN]; // 0x1c
    GetSymbolProc_t m_pGetSymbolProc;     // 0xa0
    SyntaxErrorProc_t m_pSyntaxErrorProc; // 0xa8
    void* m_pSymbolData;                  // 0xb0
    void* m_pErrorData;                   // 0xb8
};
static_assert(offsetof(CExpressionEvaluator, m_Identifier) == 0x1c, "m_Identifier");
static_assert(offsetof(CExpressionEvaluator, m_pGetSymbolProc) == 0xa0, "m_pGetSymbolProc");
static_assert(offsetof(CExpressionEvaluator, m_pErrorData) == 0xb8, "m_pErrorData");

// Stores a $identifier or a decimal constant starting at the current token into m_Identifier.
inline bool CExpressionEvaluator::IsIdentifierOrConstant() {
    bool success = false;
    if (m_CurToken == '$') {
        int i = 0;
        m_Identifier[i++] = m_CurToken;
        while ((V_isalnum(m_pExpression[m_CurPosition]) || m_pExpression[m_CurPosition] == '_') && i < MAX_IDENTIFIER_LEN) {
            m_Identifier[i] = m_pExpression[m_CurPosition];
            m_CurPosition++;
            i++;
        }
        if (i < MAX_IDENTIFIER_LEN - 1) {
            m_Identifier[i] = '\0';
            success = true;
        }
    } else if (V_isdigit(m_CurToken)) {
        int i = 0;
        m_Identifier[i++] = m_CurToken;
        while (V_isdigit(m_pExpression[m_CurPosition]) && i < MAX_IDENTIFIER_LEN) {
            m_Identifier[i] = m_pExpression[m_CurPosition];
            m_CurPosition++;
            i++;
        }
        if (i < MAX_IDENTIFIER_LEN - 1) {
            m_Identifier[i] = '\0';
            success = true;
        }
    }
    return success;
}

// server.dll:0xbfe070 (500 B)
bool CExpressionEvaluator::MakeFactor(ExprNode*& pTree) {
    if (m_CurToken == '(') {
        GetNextToken();
        if (!BuildExpression(pTree)) {
            return false;
        }
    } else if (IsIdentifierOrConstant()) {
        pTree = new ExprNode;
        pTree->left = nullptr;
        pTree->right = nullptr;
        pTree->kind = LITERAL;
        if (V_isdigit(m_Identifier[0])) {
            pTree->data.value = V_atoi(m_Identifier) != 0;
        } else {
            pTree->data.value = m_pGetSymbolProc(m_Identifier, m_pSymbolData);
        }
    } else if (IsNotOp(m_CurToken)) {
        return true;
    } else {
        if (m_pSyntaxErrorProc) {
            m_pSyntaxErrorProc(CFmtStrN256("Bad expression token: %c", m_CurToken).Access(), m_pErrorData);
        }
        return false;
    }
    GetNextToken();
    return true;
}
