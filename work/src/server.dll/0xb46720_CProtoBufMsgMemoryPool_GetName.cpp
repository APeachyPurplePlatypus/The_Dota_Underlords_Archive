// src: RTTI GCSDK::CProtoBufMsgMemoryPool<T> for the 14 message types below (vtable slot 1 = GetName; type per address read
//      from the complete-object locator of the vtable that holds the function: work/cal/leg2/pool_types.json).
//      server.dll 0xb46720..0xb46d50 + 0xb53410, client.dll 0xa8ea80..0xa8f0b0 + 0xa982d0 (129 B each).
//      The message classes are the generated ones (work/protos/gen/gcsdk_gcmessages.pb.h, steammessages.pb.h).
// Reconstructed authentic C++ for `CProtoBufMsgMemoryPool<T>::GetName()` when `T::default_instance()`
// is linked out-of-line (unlike 0x372e40 where `GoogleOnceInit` inlines).

#include <string>
#include <google/protobuf/message.h>

#include "gcsdk_gcmessages.pb.h"
#include "steammessages.pb.h"

class CUtlString {
public:
    CUtlString() : m_pString(nullptr) {}
    CUtlString(const char* pString) : m_pString(nullptr) { Set(pString); }
    void Set(const char* pValue);
    char* m_pString;
};

namespace GCSDK {

class CProtoBufMsgMemoryPoolBase {
public:
    virtual ~CProtoBufMsgMemoryPoolBase();
    virtual CUtlString GetName() = 0;
};

template <typename PB_OBJECT_TYPE>
class CProtoBufMsgMemoryPool : public CProtoBufMsgMemoryPoolBase {
public:
    CUtlString GetName() override {
        return CUtlString(PB_OBJECT_TYPE::default_instance().GetTypeName().c_str());
    }
};

} // namespace GCSDK

template class GCSDK::CProtoBufMsgMemoryPool<CGCMsgCompressedMsgToClient>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgClientHello>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgClientWelcome>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgConnectionStatus>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgGCClientPing>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgGCToClientPollConvarRequest>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgGCToClientPollConvarResponse>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgProtoBufHeader>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSOCacheSubscribed>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSOCacheSubscribedUpToDate>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSOCacheSubscriptionRefresh>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSOCacheUnsubscribed>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSOMultipleObjects>;
template class GCSDK::CProtoBufMsgMemoryPool<CMsgSOSingleObject>;
