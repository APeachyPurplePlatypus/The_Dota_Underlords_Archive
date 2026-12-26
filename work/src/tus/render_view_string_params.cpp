// src: guess - string parameter storage in CRenderViewAux (+0x350, server.dll:0x4235b0).
// server.dll:0x423840 and client.dll:0x090190. The head owns two inline
// strings. Each overflow block ends with another pair of CUtlStrings.
#include "source2/tier1/utlstring.h"

void operator delete(void* p, size_t size) noexcept; // server.dll:0xb7f090, client.dll:0xacbeb0

class CRenderViewStringParams {
    struct Block {
        Block* m_pNext;
        unsigned m_nKeys[4];
        size_t m_nCount;
        CUtlString m_Values[2];
    };
    static_assert(sizeof(Block) == 0x30, "overflow block size");

    unsigned m_nKeys[4];
    CUtlString m_Values[2];
    size_t m_nCount;
    Block* m_pOverflow;

public:
    ~CRenderViewStringParams();
};

CRenderViewStringParams::~CRenderViewStringParams()
{
    while (m_pOverflow) {
        Block* next = m_pOverflow->m_pNext;
        delete m_pOverflow;
        m_pOverflow = next;
    }
    for (int i = 0; i < 2; ++i) {
        if (m_nKeys[i])
            m_Values[i].Purge();
    }
    memset(m_nKeys, 0, sizeof(m_nKeys));
    m_nCount = 0;
}
