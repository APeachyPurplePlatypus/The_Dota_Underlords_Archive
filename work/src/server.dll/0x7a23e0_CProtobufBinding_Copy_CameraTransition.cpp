// src: RTTI server.dll 0x7a23e0, client.dll 0x794110, CProtobufBinding slot 12.
// src: usermessages.proto and generated usermessages.pb.cc. The binding inlines
// both Clear implementations and calls the typed MergeFrom out of line.
#include <cstring>
#include "source2/protobuf_binding.h"
#include "usermessages.pb.h"

void CUserMessageCameraTransition_Transition_DataDriven::Clear() {
    if (_has_bits_[0] & 1u)
        (*filename_.UnsafeRawStringPointer())->clear();
    attach_ent_index_ = 0;
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CUserMessageCameraTransition::Clear() {
    const auto bits = _has_bits_[0];
    if (bits & 1u)
        params_data_driven_->Transition_DataDriven::Clear();
    if (bits & 6u) {
        std::memset(&camera_type_, 0, sizeof(camera_type_) + sizeof(duration_));
    }
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CUserMessageCameraTransition::CopyFrom(const CUserMessageCameraTransition& from) {
    if (&from == this)
        return;
    CUserMessageCameraTransition::Clear();
    MergeFrom(from);
}

template void CNetMessagePB<143, CUserMessageCameraTransition, 13, 1, 1>::CProtobufBinding::Copy(
    const google::protobuf::Message*, google::protobuf::Message*);
