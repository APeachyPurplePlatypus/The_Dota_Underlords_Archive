// src: RTTI client.dll 0x814e40, CCLCMsg_VoiceData binding slot 12.
// src: netmessages.proto and the generated message field order and presence bits.
#include <cstring>
#include "source2/protobuf_binding.h"
#include "netmessages.pb.h"

void CMsgVoiceAudio::Clear() {
    const auto bits = _has_bits_[0];
    if (bits & 1u)
        (*voice_data_.UnsafeRawStringPointer())->clear();
    if (bits & 0x3eu) {
        std::memset(&format_, 0, sizeof(format_) + sizeof(sequence_bytes_) + sizeof(section_number_) +
                                 sizeof(sample_rate_) + sizeof(uncompressed_sample_offset_));
    }
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CCLCMsg_VoiceData::Clear() {
    const auto bits = _has_bits_[0];
    if (bits & 1u)
        audio_->CMsgVoiceAudio::Clear();
    if (bits & 6u)
        std::memset(&xuid_, 0, sizeof(xuid_) + sizeof(tick_));
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

void CCLCMsg_VoiceData::CopyFrom(const CCLCMsg_VoiceData& source) {
    if (&source == this)
        return;
    CCLCMsg_VoiceData::Clear();
    MergeFrom(source);
}

template void CNetMessagePB<22, CCLCMsg_VoiceData, 6, 0, 0>::CProtobufBinding::Copy(
    const google::protobuf::Message*, google::protobuf::Message*);
