// src: RTTI CCustomTextureToolCache, FUN_939d20
struct CCustomTextureToolCache {
    virtual void Destroy(int flags);
    char unk8[0x80];
    CCustomTextureToolCache *m_pNext;
    static void FreeAll();
};
static_assert(__builtin_offsetof(CCustomTextureToolCache, m_pNext) == 0x88, "layout");
CCustomTextureToolCache *g_pCustomTextureToolCacheHead;
void CCustomTextureToolCache::FreeAll()
{
    CCustomTextureToolCache *p = g_pCustomTextureToolCacheHead;
    g_pCustomTextureToolCacheHead = 0;
    while (p) {
        CCustomTextureToolCache *n = p->m_pNext;
        p->Destroy(1);
        p = n;
    }
}
