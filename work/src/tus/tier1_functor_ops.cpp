// src: public/tier1/functors.h (CRefCounted1::Release, CFunctor2::operator(), CFunctor3::operator());
//      server.dll:0x209900 (59 B exact-refs), 0x1fd3e0 (87 B);
//      client.dll:0x226f30 (59 B exact-refs), 0x7e98f0 (72 B exact-refs),
//                 0x8371d0 (72 B exact-refs), 0x8b0c00 (72 B), 0x72d400 (78 B exact-refs).
#include "source2/tier1/functor_refcounted.h"

int CFunctorRefCounted::Release() {
    IRefCountedFunctor& ref = *this;
    long nRef = _InterlockedExchangeAdd(&ref.m_nRefCount, -1) - 1;
    if (nRef == 0) {
        if (ref.OnFinalRelease()) {
            delete &ref;
        }
        return 0;
    }
    return static_cast<int>(nRef);
}

void CFunctor3KV3::Invoke() {
    m_pfnCallback(m_pKV, m_ID, m_sName);
}

template class CFunctor2UserMsg<CEntityMessageRemoveAllDecals_t>;
template class CFunctor2UserMsg<CUserMessageCameraTransition_t>;
template class CFunctor2UserMsg<CUserMessageVoiceMask_t>;
template class CFunctor2UserMsg<CUserMsg_ParticleManager_t>;
