// src: RTTI client.dll 0x814150, CNetMessagePB binding slot 12.
// src: c_peer2peer_netmessages.pb.cc and netmessages.pb.cc. The binding
// inlines both message clears before the out-of-line typed MergeFrom.
#include <cstring>
#include "source2/protobuf_binding.h"
#include "c_peer2peer_netmessages.pb.h"

void CMsgVoiceAudio::Clear() {
    const auto bits = _has_bits_[0];
    if (bits & 1u)
        (*voice_data_.UnsafeRawStringPointer())->clear();
    if (bits & 62u) {
        const auto end = reinterpret_cast<char*>(&uncompressed_sample_offset_) +
                         sizeof(uncompressed_sample_offset_);
        std::memset(&format_, 0, end - reinterpret_cast<char*>(&format_));
    }
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CP2P_Voice::Clear() {
    if (_has_bits_[0] & 1u)
        audio_->CMsgVoiceAudio::Clear();
    broadcast_group_ = 0;
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CP2P_Voice::CopyFrom(const CP2P_Voice& from) {
    if (&from == this)
        return;
    CP2P_Voice::Clear();
    MergeFrom(from);
}

template void CNetMessagePB<257, CP2P_Voice, 6, 2, 0>::CProtobufBinding::Copy(
    const google::protobuf::Message*, google::protobuf::Message*);
