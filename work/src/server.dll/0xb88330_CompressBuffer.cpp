// src: guess - CompressBuffer wrapper (allocates 0x40038-byte compressor state with default level 9)
//      imp:tier0.dll!MemAlloc_AllocFunc, imp:tier0.dll!MemAlloc_FreeFunc
//      (server.dll:0xb88330, client.dll:0xad5150, 168 B, 2-DLL twin)
#include <new>
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void* MemAlloc_AllocFunc(size_t nSize);
extern "C" __declspec(dllimport) void MemAlloc_FreeFunc(void* pMem);

struct CompressorState_t {
    uint8_t m_aHashTable[0x40000];
    int64_t m_nCurPos;
    int64_t m_nBasePos;
    uint64_t m_nStateA;
    uint64_t m_nStateB;
    uint32_t m_nStateC;
    uint16_t m_nLevel;
    uint16_t m_nFlags;
    void* m_pUserData;
    uint64_t m_nTail;

    CompressorState_t()
        : m_nCurPos(-1)
        , m_nBasePos(0)
        , m_pUserData(nullptr) {
        m_nFlags = 0;
        m_nLevel = 9;
    }

    int Compress(const void* pSrc, void* pDst, int nSrcLen, int nDstLen, int nLevel);
};

static_assert(sizeof(CompressorState_t) == 0x40038, "CompressorState_t must be 0x40038 bytes");

int CompressBuffer(const void* pSrc, void* pDst, int nSrcLen, int nDstLen, int nLevel) {
    CompressorState_t* pState = static_cast<CompressorState_t*>(MemAlloc_AllocFunc(sizeof(CompressorState_t)));
    int nRet = 0;
    if (pState) {
        new (pState) CompressorState_t();
        nRet = pState->Compress(pSrc, pDst, nSrcLen, nDstLen, nLevel);
    }
    MemAlloc_FreeFunc(pState);
    return nRet;
}