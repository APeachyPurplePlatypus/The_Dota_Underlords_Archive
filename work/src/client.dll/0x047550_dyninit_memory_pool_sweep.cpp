// FUN_083100 family (client.dll): file-scope dynamic initializers constructing a static
// memory pool (block size, blocks per blob, grow mode, type, owner name) and queuing its dtor.
// src: str "CClientAlphaProperty CUtlMemoryPool"
class CUtlMemoryPool {
public:
    CUtlMemoryPool(int nBlockSize, int nBlocksPerBlob, int nGrowMode, int nType, const char* pszAllocOwner);
    ~CUtlMemoryPool();
};
static CUtlMemoryPool g_Pool0(0, 1000, 8, 2, 0);
static CUtlMemoryPool g_Pool1(24, 512, 8, 2, "pool1");
static CUtlMemoryPool g_Pool2(24, 2730, 8, 2, 0);
static CUtlMemoryPool g_Pool3(40, 1638, 8, 2, 0);
static CUtlMemoryPool g_Pool4(48, 1024, 16, 2, "CClientAlphaProperty CUtlMemoryPool");
static CUtlMemoryPool g_Pool5(144, 64, 8, 1, "pool5");
static CUtlMemoryPool g_Pool6(184, 20, 8, 2, 0);
static CUtlMemoryPool g_Pool7(240, 128, 8, 1, 0);
