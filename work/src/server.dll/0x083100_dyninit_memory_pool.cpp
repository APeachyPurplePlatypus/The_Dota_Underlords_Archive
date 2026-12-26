// FUN_083100 family (server.dll): file-scope dynamic initializers constructing a static
// memory pool (block size, blocks per blob, grow mode, ...) and tail-calling atexit.
// src: str "SoundCommand_t CUtlMemoryPool"
class CUtlMemoryPool {
public:
    CUtlMemoryPool(int nBlockSize, int nBlocksPerBlob, int nGrowMode, int nType, const char* pszAllocOwner);
    ~CUtlMemoryPool();
};
class CUtlFixedPool {
public:
    CUtlFixedPool(int nSize, int nA, int nB, bool bFlag);
    ~CUtlFixedPool();
};
extern const char g_szPoolName[];
static CUtlMemoryPool g_SoundCommandPool(0x20, 0x20, 8, 1, g_szPoolName);
static CUtlMemoryPool g_PoolB(0x10, 10, 8, 1, 0);
static CUtlMemoryPool g_PoolC(0x10, 0xfa, 0x10, 2, 0);
static CUtlFixedPool g_PoolD(0x1000, 0, 0, false);
