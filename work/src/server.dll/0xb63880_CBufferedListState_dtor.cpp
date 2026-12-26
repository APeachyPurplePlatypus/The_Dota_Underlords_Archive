// src: guess - CBufferStringGrowable + CUtlMemory state destructor (server.dll:0xb63880, 130 B, 2-DLL twin)

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlmemory.h"

class __declspec(dllimport) CBufferString {
public:
    void Purge(int nExpectedLength);
    ~CBufferString() { Purge(0); }

    int m_nLength;
    int m_nAllocated;
    union {
        char* m_pString;
        char m_szInline[88];
    };
};

struct BufferedVecState_t {
    CUtlMemory<uint32_t, int> m_Memory;
    int m_nSize;
    int m_nFlags;
    uint32_t* m_pElements;

    ~BufferedVecState_t() {
        m_nSize = 0;
        m_Memory.Purge();
        m_pElements = m_Memory.Base();
    }
};

class CBufferedListState {
public:
    uint64_t m_nHash;
    CBufferString m_Buffer;
    BufferedVecState_t m_Vec;

    ~CBufferedListState();
};

CBufferedListState::~CBufferedListState() {
}

static_assert(sizeof(CBufferString) == 0x60, "CBufferString size");
static_assert(offsetof(CBufferedListState, m_Buffer) == 0x08, "m_Buffer");
static_assert(offsetof(CBufferedListState, m_Vec) == 0x68, "m_Vec");
