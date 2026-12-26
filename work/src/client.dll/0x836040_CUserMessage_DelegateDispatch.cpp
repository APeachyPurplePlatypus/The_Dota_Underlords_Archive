// src: RTTI CFunctor2<void(*)(CUtlDelegate<void(const T&)>, T), ...> (client.dll:0x8ac940)
//      and disasm client.dll:0x836040 (CUserMessageRumble), 0x8ac840 (CUserMessageShake),
//      0x8ac8c0 (CUserMessageFade), 0x8b0ac0 (CUserMessageRequestState), 0x8b85c0 (CUserMessageCloseCaption),
//      0x8b8640 (CUserMessageCloseCaptionDirect), 0x7250f0 (CUserMsg_ParticleManager),
//      0x835cc0 (CUserMessageCameraTransition), 0x8b0b40 (CUserMessageVoiceMask).
// Reconstructed Source 2 client user-message delegate dispatch thunks (linked with /GL + --protobuf-obj usermessages).

#include <stdint.h>
#include "usermessages.pb.h"

template <typename T>
struct CUserMessageDelegate {
    void* m_pObj;
    void (*m_pFn)(void*, const T&);
};

// src: guess - thunk invoked by CFunctor2 to dispatch a by-value protobuf user message to its CUtlDelegate handler.
template <typename T>
void DispatchUserMessageByVal(CUserMessageDelegate<T>* pDelegate, T msg) {
    pDelegate->m_pFn(pDelegate->m_pObj, msg);
}

template void DispatchUserMessageByVal<CUserMessageRumble>(CUserMessageDelegate<CUserMessageRumble>*, CUserMessageRumble);
template void DispatchUserMessageByVal<CUserMessageShake>(CUserMessageDelegate<CUserMessageShake>*, CUserMessageShake);
template void DispatchUserMessageByVal<CUserMessageFade>(CUserMessageDelegate<CUserMessageFade>*, CUserMessageFade);
template void DispatchUserMessageByVal<CUserMessageRequestState>(CUserMessageDelegate<CUserMessageRequestState>*, CUserMessageRequestState);
template void DispatchUserMessageByVal<CUserMessageCloseCaption>(CUserMessageDelegate<CUserMessageCloseCaption>*, CUserMessageCloseCaption);
template void DispatchUserMessageByVal<CUserMessageCloseCaptionDirect>(CUserMessageDelegate<CUserMessageCloseCaptionDirect>*, CUserMessageCloseCaptionDirect);
template void DispatchUserMessageByVal<CUserMsg_ParticleManager>(CUserMessageDelegate<CUserMsg_ParticleManager>*, CUserMsg_ParticleManager);
template void DispatchUserMessageByVal<CUserMessageCameraTransition>(CUserMessageDelegate<CUserMessageCameraTransition>*, CUserMessageCameraTransition);
template void DispatchUserMessageByVal<CUserMessageVoiceMask>(CUserMessageDelegate<CUserMessageVoiceMask>*, CUserMessageVoiceMask);
