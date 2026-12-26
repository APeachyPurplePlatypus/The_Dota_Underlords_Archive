// flags: --profile valve --toolset 14.16; chained function
// src: RTTI CScreenSpaceEffectManager, FUN_890770
struct IScreenEffectListener { virtual void v0(); virtual void v1(); virtual void v2(); virtual void OnEvent(int a, int b, int c, int d); };
struct CListenerNode { void* unk0; IScreenEffectListener* m_pListener; CListenerNode* m_pNext; };
static_assert(__builtin_offsetof(CListenerNode, m_pListener) == 0x8, "layout");
static_assert(__builtin_offsetof(CListenerNode, m_pNext) == 0x10, "layout");
extern CListenerNode* g_pListeners;
class CScreenSpaceEffectManager {
public:
    void Broadcast(int a, int b, int c, int d);
};
void CScreenSpaceEffectManager::Broadcast(int a, int b, int c, int d)
{
    for (CListenerNode* p = g_pListeners; p; p = p->m_pNext) {
        if (p->m_pListener)
            p->m_pListener->OnEvent(a, b, c, d);
    }
}
