// src: RTTI - server.dll 0x79b0f0, CNetMessagePB<114, CUserMessageRequestState, 13, 1, 1>::CProtobufBinding.
// Include the generated definitions so the binding can inline the message copy constructor.
#include "source2/tier0_memalloc.h"
#include <memory>
#include "source2/protobuf_binding.h"
#include "../../protos/gen/usermessages.pb.cc"

template <int ID, class T, int G, int R, int U>
google::protobuf::Message* CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::Clone(
    const google::protobuf::Message* pSrc) {
    auto clone = std::make_unique<T>(*static_cast<const T*>(pSrc));
    return clone.release();
}

template google::protobuf::Message*
CNetMessagePB<114, CUserMessageRequestState, 13, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
