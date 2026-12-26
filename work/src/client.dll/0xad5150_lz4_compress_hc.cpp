// src: str/const - LZ4_compress_HC (official lz4hc.h v1.8.3 streamHC size 262200 = 0x40038, default level 9; calls extStateHC 0xad5200)
#include <stdint.h>

extern "C" {
__declspec(dllimport) void* MemAlloc_AllocFunc(size_t nSize);
__declspec(dllimport) void MemAlloc_FreeFunc(void* pMem);
}

#define LZ4HC_HASH_LOG 15
#define LZ4HC_HASHTABLESIZE (1 << LZ4HC_HASH_LOG)
#define LZ4HC_MAXD (1 << 16)
#define LZ4HC_CLEVEL_DEFAULT 9
#define LZ4_STREAMHCSIZE 262200
#define LZ4_STREAMHCSIZE_SIZET (LZ4_STREAMHCSIZE / sizeof(size_t))

struct LZ4HC_CCtx_internal {
    uint32_t hashTable[LZ4HC_HASHTABLESIZE];
    uint16_t chainTable[LZ4HC_MAXD];
    const uint8_t* end;
    const uint8_t* base;
    const uint8_t* dictBase;
    uint32_t dictLimit;
    uint32_t lowLimit;
    uint32_t nextToUpdate;
    short compressionLevel;
    uint8_t favorDecSpeed;
    uint8_t dirty;
    const LZ4HC_CCtx_internal* dictCtx;
};

union LZ4_streamHC_u {
    size_t table[LZ4_STREAMHCSIZE_SIZET];
    LZ4HC_CCtx_internal internal_donotuse;
};

extern int LZ4_compress_HC_extStateHC(void* stateHC, const char* src, char* dst, int srcSize, int maxDstSize, int compressionLevel);

static inline void LZ4_initStreamHC_internal(LZ4_streamHC_u* state) {
    state->internal_donotuse.end = (const uint8_t*)(uintptr_t)-1;
    state->internal_donotuse.base = 0;
    state->internal_donotuse.dictCtx = 0;
    state->internal_donotuse.dirty = 0;
    state->internal_donotuse.favorDecSpeed = 0;
    state->internal_donotuse.compressionLevel = LZ4HC_CLEVEL_DEFAULT;
}

// client.dll:0xad5150 (168 B), server.dll:0xb88330 (168 B)
int LZ4_compress_HC(const char* src, char* dst, int srcSize, int maxDstSize, int compressionLevel) {
    LZ4_streamHC_u* state = (LZ4_streamHC_u*)MemAlloc_AllocFunc(sizeof(LZ4_streamHC_u));
    int cSize = 0;
    if (state) {
        LZ4_initStreamHC_internal(state);
        cSize = LZ4_compress_HC_extStateHC(state, src, dst, srcSize, maxDstSize, compressionLevel);
    }
    MemAlloc_FreeFunc(state);
    return cSize;
}
