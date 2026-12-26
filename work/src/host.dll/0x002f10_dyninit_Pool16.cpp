// src: FUN_002f10
// file-scope dynamic initializer: a static memory pool of 250 blocks of 16 bytes, destroyed at exit.
class CMemoryPool {
public:
    CMemoryPool(int nBlockSize, int nInitialBlocks, int nAlignment, int nGrowMode, const char *pszName);
    ~CMemoryPool();
};
CMemoryPool g_Pool16(16, 250, 16, 2, 0);
