// src: RTTI - client.dll CSVCMsg_VoiceData vftable 0xdfbf90, slot 2.
// src: schema - netmessages.proto, voice audio and its routing fields.
#include "pb_tier0_new.h"
#include "netmessages.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstddef>
#include <cstring>

namespace protobuf_netmessages_2eproto {
// Callback 0x4fb060 constructs the default instance at 0x113df78.
void InitDefaultsCSVCMsg_VoiceData()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCSVCMsg_VoiceDataImpl);
}
}

CSVCMsg_VoiceData::CSVCMsg_VoiceData()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_netmessages_2eproto::InitDefaultsCSVCMsg_VoiceData();

    _cached_size_ = 0;
    constexpr size_t fieldBytes = offsetof(CSVCMsg_VoiceData, tick_) + sizeof(tick_)
                                - offsetof(CSVCMsg_VoiceData, audio_);
    std::memset(&audio_, 0, fieldBytes);
}

CSVCMsg_VoiceData* CSVCMsg_VoiceData::New(google::protobuf::Arena* arena) const
{
    auto* voice = new CSVCMsg_VoiceData;
    if (arena)
        arena->Own(voice);
    return voice;
}
