// src: RTTI (`CProtobufBinding<CNetMessagePB<...>>::Clone`); Batch 9b cross-DLL twin sweep.
// PROVISIONAL: pasted-def (generated *.pb.cc copy ctors inlined pending /GL LTCG link)
// Uses real extracted work/protos/gen/*.pb.h + work/protos/tier0_new.h
// with proven reference-parameter local-pointer idiom from work/notes/pb-binding-clone-lever.md.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "c_peer2peer_netmessages.pb.h"
#include "clientmessages.pb.h"
#include "gameevents.pb.h"
#include "gametoolevents.pb.h"
#include "netmessages.pb.h"
#include "networkbasetypes.pb.h"
#include "usermessages.pb.h"

template <typename T>
class CBind_Clone {
public:
    virtual ~CBind_Clone() {}
    T* Clone(const T& s);
};

template <typename T>
T* CBind_Clone<T>::Clone(const T& s) {
    T* p = new T(s);
    return p;
}

inline CMsgQAngle::CMsgQAngle(const CMsgQAngle& from)
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL)
    , _has_bits_(from._has_bits_)
    , _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    ::memcpy(&x_, &from.x_,
        static_cast<size_t>(reinterpret_cast<char*>(&z_) -
        reinterpret_cast<char*>(&x_)) + sizeof(z_));
}

inline CClientMsg_ClientUIEvent::CClientMsg_ClientUIEvent(const CClientMsg_ClientUIEvent& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    data1_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_data1()) {
        data1_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.data1_);
    }
    data2_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_data2()) {
        data2_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.data2_);
    }
    ::memcpy(&event_, &from.event_,
        static_cast<size_t>(reinterpret_cast<char*>(&client_ehandle_) -
        reinterpret_cast<char*>(&event_)) + sizeof(client_ehandle_));
}

inline CMsgSosStartSoundEvent::CMsgSosStartSoundEvent(const CMsgSosStartSoundEvent& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    packed_params_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_packed_params()) {
        packed_params_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.packed_params_);
    }
    ::memcpy(&soundevent_guid_, &from.soundevent_guid_,
        static_cast<size_t>(reinterpret_cast<char*>(&start_time_) -
        reinterpret_cast<char*>(&soundevent_guid_)) + sizeof(start_time_));
}

inline CMsgSosSetLibraryStackFields::CMsgSosSetLibraryStackFields(const CMsgSosSetLibraryStackFields& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    packed_fields_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_packed_fields()) {
        packed_fields_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.packed_fields_);
    }
    stack_hash_ = from.stack_hash_;
}

inline CUserMessageItemPickup::CUserMessageItemPickup(const CUserMessageItemPickup& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    itemname_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_itemname()) {
        itemname_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.itemname_);
    }
}

inline CUserMessageHudText::CUserMessageHudText(const CUserMessageHudText& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    message_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_message()) {
        message_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.message_);
    }
}

inline CUserMessageSayText2::CUserMessageSayText2(const CUserMessageSayText2& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    messagename_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_messagename()) {
        messagename_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.messagename_);
    }
    param1_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_param1()) {
        param1_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.param1_);
    }
    param2_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_param2()) {
        param2_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.param2_);
    }
    param3_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_param3()) {
        param3_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.param3_);
    }
    param4_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_param4()) {
        param4_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.param4_);
    }
    ::memcpy(&entityindex_, &from.entityindex_,
        static_cast<size_t>(reinterpret_cast<char*>(&chat_) -
        reinterpret_cast<char*>(&entityindex_)) + sizeof(chat_));
}

inline CUserMessageSayText::CUserMessageSayText(const CUserMessageSayText& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    text_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_text()) {
        text_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.text_);
    }
    ::memcpy(&playerindex_, &from.playerindex_,
        static_cast<size_t>(reinterpret_cast<char*>(&chat_) -
        reinterpret_cast<char*>(&playerindex_)) + sizeof(chat_));
}

inline CUserMessageColoredText::CUserMessageColoredText(const CUserMessageColoredText& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    text_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_text()) {
        text_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.text_);
    }
    ::memcpy(&color_, &from.color_,
        static_cast<size_t>(reinterpret_cast<char*>(&context_team_id_) -
        reinterpret_cast<char*>(&color_)) + sizeof(context_team_id_));
}

inline CUserMessageSayTextChannel::CUserMessageSayTextChannel(const CUserMessageSayTextChannel& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    text_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_text()) {
        text_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.text_);
    }
    ::memcpy(&player_, &from.player_,
        static_cast<size_t>(reinterpret_cast<char*>(&channel_) -
        reinterpret_cast<char*>(&player_)) + sizeof(channel_));
}

inline CUserMessageSendAudio::CUserMessageSendAudio(const CUserMessageSendAudio& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    soundname_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_soundname()) {
        soundname_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.soundname_);
    }
    stop_ = from.stop_;
}

inline CUserMessageCloseCaptionPlaceholder::CUserMessageCloseCaptionPlaceholder(const CUserMessageCloseCaptionPlaceholder& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    string_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_string()) {
        string_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.string_);
    }
    ::memcpy(&duration_, &from.duration_,
        static_cast<size_t>(reinterpret_cast<char*>(&ent_index_) -
        reinterpret_cast<char*>(&duration_)) + sizeof(ent_index_));
}

inline CUserMessageHudMsg::CUserMessageHudMsg(const CUserMessageHudMsg& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    message_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_message()) {
        message_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.message_);
    }
    ::memcpy(&channel_, &from.channel_,
        static_cast<size_t>(reinterpret_cast<char*>(&fx_time_) -
        reinterpret_cast<char*>(&channel_)) + sizeof(fx_time_));
}

inline CSVCMsg_HLTVStatus::CSVCMsg_HLTVStatus(const CSVCMsg_HLTVStatus& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    master_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_master()) {
        master_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.master_);
    }
    ::memcpy(&clients_, &from.clients_,
        static_cast<size_t>(reinterpret_cast<char*>(&proxies_) -
        reinterpret_cast<char*>(&clients_)) + sizeof(proxies_));
}

inline CUserMessageCrosshairAngle::CUserMessageCrosshairAngle(const CUserMessageCrosshairAngle& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    if (from.has_angcrosshair()) {
        angcrosshair_ = new ::CMsgQAngle(*from.angcrosshair_);
    } else {
        angcrosshair_ = NULL;
    }
}

inline CMsgSource1LegacyListenEvents::CMsgSource1LegacyListenEvents(const CMsgSource1LegacyListenEvents& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0),
      eventarraybits_(from.eventarraybits_) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    playerslot_ = from.playerslot_;
}

inline CP2P_TextMessage::CP2P_TextMessage(const CP2P_TextMessage& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    text_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_text()) {
        text_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.text_);
    }
}

inline ToolEvent_FireEntityInput::ToolEvent_FireEntityInput(const ToolEvent_FireEntityInput& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    input_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_input_name()) {
        input_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.input_name_);
    }
    input_param_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_input_param()) {
        input_param_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.input_param_);
    }
    ::memcpy(&ehandle_, &from.ehandle_,
        static_cast<size_t>(reinterpret_cast<char*>(&clientsideentity_) -
        reinterpret_cast<char*>(&ehandle_)) + sizeof(clientsideentity_));
}

inline SpawnEntityToolEvent::SpawnEntityToolEvent(const SpawnEntityToolEvent& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    entity_keyvalues_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_entity_keyvalues()) {
        entity_keyvalues_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.entity_keyvalues_);
    }
    clientsideentity_ = from.clientsideentity_;
}

template class CBind_Clone<CClientMsg_ClientUIEvent>;
template class CBind_Clone<CMsgSosStartSoundEvent>;
template class CBind_Clone<CMsgSosSetLibraryStackFields>;
template class CBind_Clone<CUserMessageItemPickup>;
template class CBind_Clone<CUserMessageHudText>;
template class CBind_Clone<CUserMessageSayText2>;
template class CBind_Clone<CUserMessageSayText>;
template class CBind_Clone<CUserMessageColoredText>;
template class CBind_Clone<CUserMessageSayTextChannel>;
template class CBind_Clone<CUserMessageSendAudio>;
template class CBind_Clone<CUserMessageCloseCaptionPlaceholder>;
template class CBind_Clone<CUserMessageHudMsg>;
template class CBind_Clone<CSVCMsg_HLTVStatus>;
template class CBind_Clone<CUserMessageCrosshairAngle>;
template class CBind_Clone<CMsgSource1LegacyListenEvents>;
template class CBind_Clone<CP2P_TextMessage>;
template class CBind_Clone<ToolEvent_FireEntityInput>;
template class CBind_Clone<SpawnEntityToolEvent>;
