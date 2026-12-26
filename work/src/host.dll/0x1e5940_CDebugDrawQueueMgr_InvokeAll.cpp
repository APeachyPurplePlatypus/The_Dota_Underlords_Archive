// src: RTTI CDebugDrawQueueMgr (host.dll:0x1e5940, invoke each registered callback)
struct CCallback { void* m_pCtx; void (*m_pFn)(void*, void*); };
class CDebugDrawQueueMgr {
public:
    char unk0[0x28];
    int m_nCallbacks;
    int unk2c;
    CCallback* m_pCallbacks;
    void InvokeAll(void* pArg);
};
static_assert(__builtin_offsetof(CDebugDrawQueueMgr, m_pCallbacks) == 0x30, "layout");
static_assert(__builtin_offsetof(CDebugDrawQueueMgr, m_nCallbacks) == 0x28, "layout");
static_assert(__builtin_offsetof(CDebugDrawQueueMgr, unk2c) == 0x2c, "layout");
static_assert(__builtin_offsetof(CDebugDrawQueueMgr, m_pCallbacks) == 0x30, "layout");
void CDebugDrawQueueMgr::InvokeAll(void* pArg) {
    for (int i = 0; i < m_nCallbacks; i++) {
        CCallback& cb = m_pCallbacks[i];
        cb.m_pFn(cb.m_pCtx, pArg);
    }
}
