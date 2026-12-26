// src: RTTI - CUserMessageVoiceMask binding, slot 10 in server.dll and client.dll.
#include "source2/tier0_memalloc.h"
#include "source2/protobuf_binding_clone.h"
#include <google/protobuf/repeated_field.h>

// Reserve is shared out of line (server.dll 0x20e2d0), as intended by repeated_field.h.
extern template void google::protobuf::RepeatedField<google::protobuf::uint32>::Reserve(int);

#include "../../protos/gen/usermessages.pb.cc"

template <> google::protobuf::Message*
CNetMessagePB<128, CUserMessageVoiceMask, 13, 1, 1>::CProtobufBinding::Clone(
    const google::protobuf::Message* pSrc) {
    std::unique_ptr<CUserMessageVoiceMask> copy(new CUserMessageVoiceMask(*static_cast<const CUserMessageVoiceMask*>(pSrc)));
    return copy.release();
}
