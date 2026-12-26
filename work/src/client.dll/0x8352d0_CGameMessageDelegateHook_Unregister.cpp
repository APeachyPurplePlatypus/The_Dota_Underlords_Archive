// flags: --profile valve --toolset 14.16 (also 14.0, 14.29.30037); chained function, twins differ only in the message-type global
// src: RTTI CGameMessageDelegateHook<T>, FUN_8352d0
struct IGameEventSystem { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void RemoveListener(void* pKey, void** pDelegate, void* pType); };
extern IGameEventSystem* g_pGameEventSystem;
struct CBinder;
void* BindDelegate(CBinder* p);
void DelegateThunk();
struct CMsgType { int x; };
extern void* g_MsgType;
class CGameMessageDelegateHook {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Destroy(int flags);
    char unk8[0x4c];
    bool m_bRegistered;
    void Unregister();
};
static_assert(__builtin_offsetof(CGameMessageDelegateHook, m_bRegistered) == 0x54, "layout");
void CGameMessageDelegateHook::Unregister()
{
    if (m_bRegistered) {
        IGameEventSystem* pSys = g_pGameEventSystem;
        if (pSys) {
            void* delegate[2];
            delegate[1] = (void*)&DelegateThunk;
            delegate[0] = BindDelegate((CBinder*)this);
            pSys->RemoveListener(&unk8[0], delegate, g_MsgType);
        }
    }
    m_bRegistered = false;
    Destroy(1);
}
