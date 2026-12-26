// src: server.dll RTTI CNetMessagePB slot 12 and generated te.pb.cc.
// CopyFrom inlines both Clear bodies before the typed MergeFrom call.
#include <cstring>
#include "source2/protobuf_binding.h"
#include "te.pb.h"

void CMsgTEBaseBeam::Clear() {
    const auto bits = _has_bits_[0];
    if (bits & 255u) {
        std::memset(&modelindex_, 0, reinterpret_cast<char*>(&fadelength_) -
            reinterpret_cast<char*>(&modelindex_) + sizeof(fadelength_));
    }
    if (bits & 3840u) {
        std::memset(&amplitude_, 0, reinterpret_cast<char*>(&flags_) -
            reinterpret_cast<char*>(&amplitude_) + sizeof(flags_));
    }
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CMsgTEBeamRing::Clear() {
    const auto bits = _has_bits_[0];
    if (bits & 1u)
        base_->CMsgTEBaseBeam::Clear();
    if (bits & 6u)
        std::memset(&startentity_, 0, sizeof(startentity_) + sizeof(endentity_));
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CMsgTEBeamRing::CopyFrom(const CMsgTEBeamRing& from) {
    if (&from == this)
        return;
    CMsgTEBeamRing::Clear();
    MergeFrom(from);
}

template void CNetMessagePB<405, CMsgTEBeamRing, 5, 0, 1>::CProtobufBinding::Copy(
    const google::protobuf::Message*, google::protobuf::Message*);
