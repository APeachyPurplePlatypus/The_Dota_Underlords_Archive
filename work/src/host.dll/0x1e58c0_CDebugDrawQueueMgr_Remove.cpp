// src: RTTI CDebugDrawQueueMgr (host.dll:0x1e58c0, CUtlVector::FindAndFastRemove of a registered callback entry)
struct CCallback {
    void* m_pCtx; void* m_pFn;
    bool operator==(const CCallback& o) const { return m_pCtx == o.m_pCtx && m_pFn == o.m_pFn; }
};
class CDebugDrawQueueMgr {
public:
    char unk0[0x28];
    int m_nCallbacks;
    int unk2c;
    CCallback* m_pCallbacks;
    int Find(const CCallback& e) const {
        for (int i = 0; i < m_nCallbacks; i++)
            if (m_pCallbacks[i] == e) return i;
        return -1;
    }
    void FastRemove(int i) {
        if (i != m_nCallbacks - 1)
            m_pCallbacks[i] = m_pCallbacks[m_nCallbacks - 1];
        m_nCallbacks--;
    }
    void Remove(const CCallback& e);
};
static_assert(__builtin_offsetof(CDebugDrawQueueMgr, m_pCallbacks) == 0x30, "layout");
static_assert(__builtin_offsetof(CDebugDrawQueueMgr, m_nCallbacks) == 0x28, "layout");
static_assert(__builtin_offsetof(CDebugDrawQueueMgr, unk2c) == 0x2c, "layout");
static_assert(__builtin_offsetof(CDebugDrawQueueMgr, m_pCallbacks) == 0x30, "layout");
void CDebugDrawQueueMgr::Remove(const CCallback& e) {
    int i = Find(e);
    if (i != -1) FastRemove(i);
}
