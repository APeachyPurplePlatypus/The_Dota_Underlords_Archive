// src: RTTI server.dll 0x7a5ac0 and client.dll 0x7975e0, CProtobufBinding slot 12.
// src: networkbasetypes.proto and usermessages.proto. All three Clear calls
// inline into Copy, while the typed MergeFrom stays out of line.
#include <cstring>
#include "source2/protobuf_binding.h"
#include "usermessages.pb.h"

void CMsgVector::Clear() {
    if (_has_bits_[0] & 7u)
        std::memset(&x_, 0, sizeof(x_) + sizeof(y_) + sizeof(z_));
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CEntityMsg::Clear() {
    target_entity_ = 0;
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CEntityMessageDoSpark::Clear() {
    const auto bits = _has_bits_[0];
    if (bits & 3u) {
        if (bits & 1u)
            origin_->CMsgVector::Clear();
        if (bits & 2u)
            entity_msg_->CEntityMsg::Clear();
    }
    if (bits & 0xfcu) {
        std::memset(&entityindex_, 0, sizeof(entityindex_) + sizeof(radius_) + sizeof(color_) +
                                      sizeof(beams_) + sizeof(thick_) + sizeof(duration_));
    }
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

// src: guess - binding slot 12 implements the typed CopyFrom sequence.
template <>
void CNetMessagePB<140, CEntityMessageDoSpark, 13, 1, 1>::CProtobufBinding::Copy(
    const google::protobuf::Message* source, google::protobuf::Message* destination) {
    if (source == destination)
        return;
    auto* spark = static_cast<CEntityMessageDoSpark*>(destination);
    spark->CEntityMessageDoSpark::Clear();
    spark->MergeFrom(*static_cast<const CEntityMessageDoSpark*>(source));
}

template void CNetMessagePB<140, CEntityMessageDoSpark, 13, 1, 1>::CProtobufBinding::Copy(
    const google::protobuf::Message*, google::protobuf::Message*);
