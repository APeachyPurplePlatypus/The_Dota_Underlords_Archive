// src: RTTI - server.dll 0x41b190, CNetMessagePB<208, CMsgSosStartSoundEvent, 4, 1, 1>::CProtobufBinding.
// Include the generated definitions so the binding can inline the message copy constructor.
#include "source2/tier0_memalloc.h"
#include <memory>
#include "source2/protobuf_binding.h"
#include "../../protos/gen/gameevents.pb.cc"

template <int ID, class T, int G, int R, int U>
google::protobuf::Message* CNetMessagePB<ID, T, G, R, U>::CProtobufBinding::Clone(
    const google::protobuf::Message* pSrc) {
    auto clone = std::make_unique<T>(*static_cast<const T*>(pSrc));
    return clone.release();
}

template google::protobuf::Message*
CNetMessagePB<208, CMsgSosStartSoundEvent, 4, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message*);
