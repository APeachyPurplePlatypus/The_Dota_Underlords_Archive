// src: RTTI CFunctor2<void(*)(CUtlDelegate<void(const T&)>, T), CUtlDelegate<void(const T&)>, T, CRefCounted1<CFunctor,
//      CRefCountServiceBase<1, CRefMT>>> for the message types below.
// Deleting destructors: client.dll:0x837220, 0x8aca60, 0x8acaf0, 0x8b90a0, 0x8b9130, 0x8b9050, 0x8b0db0,
//                       0x7e9af0, 0x8372b0, 0x72d450, 0x8b0ce0
// operator():           client.dll:0x837130, 0x8ac940, 0x8ac9d0, 0x8b8f30, 0x8b8fc0, 0x8b8e70, 0x8b0c50
// Link-time build (/GL): the generated message destructors and constructors of usermessages.pb.cc are expanded here.
#include <stddef.h>
#include <stdint.h>
#include "usermessages.pb.h"
#include "../../include/source2/tier1/functors.h"

template <typename T>
class CUtlDelegate;

// src: public SDK tier1/utldelegateimpl.h (the copy takes the function first)
template <typename R, typename... Args>
class CUtlDelegate<R(Args...)> {
public:
    CUtlDelegate(const CUtlDelegate& rhs) {
        m_pFunction = rhs.m_pFunction;
        m_pthis = rhs.m_pthis;
    }

    void* m_pthis;
    R (*m_pFunction)(void*, Args...);
};

// src: RTTI (.?AVCUserMessage*_t@@ and its bases); the ids and the last arguments are in the mangled names.
template <int MsgId, typename PB_OBJECT_TYPE, int nGroup, bool bReliable, bool bUnk5> // guess: names of the last three
class CNetMessagePB : public PB_OBJECT_TYPE {
public:
    ~CNetMessagePB() override {} // src: client.dll:0x8b7480 (netmessagepb_dtor_instances.cpp)
};

template <int MsgId, typename PB_OBJECT_TYPE, bool bReliable>
class CUserMessagePB : public CNetMessagePB<MsgId, PB_OBJECT_TYPE, 13, bReliable, true> {};

class CUserMessageRumble_t : public CUserMessagePB<116, CUserMessageRumble, true> {};
class CUserMessageFade_t : public CUserMessagePB<106, CUserMessageFade, true> {};
class CUserMessageShake_t : public CUserMessagePB<120, CUserMessageShake, true> {};
class CUserMessageCloseCaptionDirect_t : public CUserMessagePB<103, CUserMessageCloseCaptionDirect, true> {};
class CUserMessageCloseCaption_t : public CUserMessagePB<102, CUserMessageCloseCaption, true> {};
class CUserMessageCloseCaptionPlaceholder_t : public CUserMessagePB<142, CUserMessageCloseCaptionPlaceholder, true> {};
class CUserMessageRequestState_t : public CUserMessagePB<114, CUserMessageRequestState, true> {};
class CUserMessageCameraTransition_t : public CUserMessagePB<143, CUserMessageCameraTransition, true> {};
class CUserMessageVoiceMask_t : public CUserMessagePB<128, CUserMessageVoiceMask, true> {};
class CUserMsg_ParticleManager_t : public CUserMessagePB<145, CUserMsg_ParticleManager, true> {};

// src: RTTI .?AV?$CEntityMessagePB@$0IK@VCEntityMessageRemoveAllDecals@@$00@@ and its bases
template <int MsgId, typename PB_OBJECT_TYPE, bool bReliable>
class CEntityMessagePB : public CUserMessagePB<MsgId, PB_OBJECT_TYPE, bReliable> {};
class CEntityMessageRemoveAllDecals_t : public CEntityMessagePB<138, CEntityMessageRemoveAllDecals, true> {};

#define INSTANTIATE_USER_MESSAGE_FUNCTOR(T) \
    template class CFunctor2<void (*)(CUtlDelegate<void(const T&)>, T), CUtlDelegate<void(const T&)>, T, CFunctorBase_t>

INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMessageRumble_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMessageFade_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMessageShake_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMessageCloseCaptionDirect_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMessageCloseCaption_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMessageCloseCaptionPlaceholder_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMessageRequestState_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CEntityMessageRemoveAllDecals_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMessageCameraTransition_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMsg_ParticleManager_t);
INSTANTIATE_USER_MESSAGE_FUNCTOR(CUserMessageVoiceMask_t);
