// src: RTTI CFunctor2<void(*)(CUtlDelegate<void(const CUserMessageCloseCaptionPlaceholder_t&)>,
//      CUserMessageCloseCaptionPlaceholder_t), ...> (client.dll:0x8b8e70) and
//      disasm client.dll:0x8b86c0 (41 B, sibling of 0x8b85c0 and 0x8b8640).
// src: guess - DispatchUserMessageByVal<CUserMessageCloseCaptionPlaceholder_t> (invokes CUtlDelegate and destroys by-value message)

#include <stdint.h>
#include "usermessages.pb.h"

template <typename T>
struct CUserMessageDelegate {
    void* m_pObj;
    void (*m_pFn)(void*, const T&);
};

template <int MsgId, typename PB_OBJECT_TYPE, int nGroup, bool bReliable, bool bUnk5>
class CNetMessagePB : public PB_OBJECT_TYPE {
public:
    ~CNetMessagePB() override {}
};

template <int MsgId, typename PB_OBJECT_TYPE, bool bReliable>
class CUserMessagePB : public CNetMessagePB<MsgId, PB_OBJECT_TYPE, 13, bReliable, true> {};

class CUserMessageCloseCaptionPlaceholder_t : public CUserMessagePB<142, CUserMessageCloseCaptionPlaceholder, true> {};

template <typename T>
void DispatchUserMessageByVal(CUserMessageDelegate<T>* pDelegate, T msg) {
    pDelegate->m_pFn(pDelegate->m_pObj, msg);
}

template void DispatchUserMessageByVal<CUserMessageCloseCaptionPlaceholder_t>(
    CUserMessageDelegate<CUserMessageCloseCaptionPlaceholder_t>*,
    CUserMessageCloseCaptionPlaceholder_t);
