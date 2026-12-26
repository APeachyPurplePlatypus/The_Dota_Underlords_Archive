// Per-message-type Unregister of CGameMessageDelegateHook<T> (client.dll): removes the delegate bound to this hook from
// the game event system listener list for the hook message type, then destroys the hook (virtual slot 4, flags 1).
// Each message type has its own static message-type pointer (declared, not recovered).

struct IGameEventSystem { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void RemoveListener(void* pKey, void** pDelegate, void* pType); };
extern IGameEventSystem* g_pGameEventSystem;
struct CBinder;
void* BindDelegate(CBinder* p);
void DelegateThunk();

class CEntityMessageRemoveAllDecals_t;
class CUserMessageCloseCaptionDirect_t;
class CUserMessageCloseCaptionPlaceholder_t;
class CUserMessageCloseCaption_t;
class CUserMessageFade_t;
class CUserMessageRequestState_t;
class CUserMessageRumble_t;
class CUserMessageShake_t;
class CUserMessageVoiceMask_t;
class CUserMsg_ParticleManager_t;

template <class T>
class CGameMessageDelegateHook {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Destroy(int flags);
    char unk8[0x4c];
    bool m_bRegistered;
    static void* s_pMsgType;
    void Unregister()
    {
        if (m_bRegistered) {
            IGameEventSystem* pSys = g_pGameEventSystem;
            if (pSys) {
                void* delegate[2];
                delegate[1] = (void*)&DelegateThunk;
                delegate[0] = BindDelegate((CBinder*)this);
                pSys->RemoveListener(&unk8[0], delegate, s_pMsgType);
            }
        }
        m_bRegistered = false;
        Destroy(1);
    }
};

template <> void* CGameMessageDelegateHook<CEntityMessageRemoveAllDecals_t>::s_pMsgType;
template <> void* CGameMessageDelegateHook<CUserMessageCloseCaptionDirect_t>::s_pMsgType;
template <> void* CGameMessageDelegateHook<CUserMessageCloseCaptionPlaceholder_t>::s_pMsgType;
template <> void* CGameMessageDelegateHook<CUserMessageCloseCaption_t>::s_pMsgType;
template <> void* CGameMessageDelegateHook<CUserMessageFade_t>::s_pMsgType;
template <> void* CGameMessageDelegateHook<CUserMessageRequestState_t>::s_pMsgType;
template <> void* CGameMessageDelegateHook<CUserMessageRumble_t>::s_pMsgType;
template <> void* CGameMessageDelegateHook<CUserMessageShake_t>::s_pMsgType;
template <> void* CGameMessageDelegateHook<CUserMessageVoiceMask_t>::s_pMsgType;
template <> void* CGameMessageDelegateHook<CUserMsg_ParticleManager_t>::s_pMsgType;

// src: RTTI CGameMessageDelegateHook<CUserMsg_ParticleManager_t>, FUN_0071e9b0
template void CGameMessageDelegateHook<CUserMsg_ParticleManager_t>::Unregister();

// src: RTTI CGameMessageDelegateHook<CEntityMessageRemoveAllDecals_t>, FUN_007e2470
template void CGameMessageDelegateHook<CEntityMessageRemoveAllDecals_t>::Unregister();

// src: RTTI CGameMessageDelegateHook<CUserMessageRumble_t>, FUN_008356f0
template void CGameMessageDelegateHook<CUserMessageRumble_t>::Unregister();

// src: RTTI CGameMessageDelegateHook<CUserMessageShake_t>, FUN_008abd60
template void CGameMessageDelegateHook<CUserMessageShake_t>::Unregister();

// src: RTTI CGameMessageDelegateHook<CUserMessageFade_t>, FUN_008abfd0
template void CGameMessageDelegateHook<CUserMessageFade_t>::Unregister();

// src: RTTI CGameMessageDelegateHook<CUserMessageRequestState_t>, FUN_008b0410
template void CGameMessageDelegateHook<CUserMessageRequestState_t>::Unregister();

// src: RTTI CGameMessageDelegateHook<CUserMessageVoiceMask_t>, FUN_008b0670
template void CGameMessageDelegateHook<CUserMessageVoiceMask_t>::Unregister();

// src: RTTI CGameMessageDelegateHook<CUserMessageCloseCaption_t>, FUN_008b7d70
template void CGameMessageDelegateHook<CUserMessageCloseCaption_t>::Unregister();

// src: RTTI CGameMessageDelegateHook<CUserMessageCloseCaptionDirect_t>, FUN_008b7fe0
template void CGameMessageDelegateHook<CUserMessageCloseCaptionDirect_t>::Unregister();

// src: RTTI CGameMessageDelegateHook<CUserMessageCloseCaptionPlaceholder_t>, FUN_008b8240
template void CGameMessageDelegateHook<CUserMessageCloseCaptionPlaceholder_t>::Unregister();
