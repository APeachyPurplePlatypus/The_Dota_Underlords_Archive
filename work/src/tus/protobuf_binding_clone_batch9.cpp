// src: RTTI (`CProtobufBinding<CNetMessagePB<...>>::Clone`);
//      server.dll:0x41c200 (12x 186 B), 0x79ac00 (7x 176 B), 0x7a0630 (6x 197 B),
//      0x7a4ba0 (13x CEntityMessageScreenOverlay), 0x7a0090 (5x CUserMessageScreenTilt).
// PROVISIONAL: pasted-def (generated *.pb.cc copy ctors inlined pending /GL LTCG link)
// Uses real extracted work/protos/gen/*.pb.h + work/protos/tier0_new.h
// with proven reference-parameter local-pointer idiom from work/notes/pb-binding-clone-lever.md.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "gameevents.pb.h"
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

inline CEntityMsg::CEntityMsg(const CEntityMsg& from)
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL)
    , _has_bits_(from._has_bits_)
    , _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    target_entity_ = from.target_entity_;
}

inline CMsgVector::CMsgVector(const CMsgVector& from)
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL)
    , _has_bits_(from._has_bits_)
    , _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    ::memcpy(&x_, &from.x_,
        static_cast<size_t>(reinterpret_cast<char*>(&z_) -
        reinterpret_cast<char*>(&x_)) + sizeof(z_));
}

inline CMsgSosSetSoundEventParams::CMsgSosSetSoundEventParams(const CMsgSosSetSoundEventParams& from)
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL)
    , _has_bits_(from._has_bits_)
    , _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    packed_params_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_packed_params()) {
        packed_params_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.packed_params_);
    }
    soundevent_guid_ = from.soundevent_guid_;
}

inline CUserMessageHintText::CUserMessageHintText(const CUserMessageHintText& from)
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL)
    , _has_bits_(from._has_bits_)
    , _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    message_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_message()) {
        message_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.message_);
    }
}

inline CUserMessageShowMenu::CUserMessageShowMenu(const CUserMessageShowMenu& from)
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL)
    , _has_bits_(from._has_bits_)
    , _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    menustring_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
    if (from.has_menustring()) {
        menustring_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.menustring_);
    }
    ::memcpy(&validslots_, &from.validslots_,
        static_cast<size_t>(reinterpret_cast<char*>(&needmore_) -
        reinterpret_cast<char*>(&validslots_)) + sizeof(needmore_));
}

inline CEntityMessageScreenOverlay::CEntityMessageScreenOverlay(const CEntityMessageScreenOverlay& from)
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL)
    , _has_bits_(from._has_bits_)
    , _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    if (from.has_entity_msg()) {
        entity_msg_ = new ::CEntityMsg(*from.entity_msg_);
    } else {
        entity_msg_ = NULL;
    }
    start_effect_ = from.start_effect_;
}

inline CUserMessageScreenTilt::CUserMessageScreenTilt(const CUserMessageScreenTilt& from)
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL)
    , _has_bits_(from._has_bits_)
    , _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    if (from.has_angle()) {
        angle_ = new ::CMsgVector(*from.angle_);
    } else {
        angle_ = NULL;
    }
    ::memcpy(&command_, &from.command_,
        static_cast<size_t>(reinterpret_cast<char*>(&time_) -
        reinterpret_cast<char*>(&command_)) + sizeof(time_));
}

template class CBind_Clone<CMsgSosSetSoundEventParams>;
template class CBind_Clone<CUserMessageHintText>;
template class CBind_Clone<CUserMessageShowMenu>;
template class CBind_Clone<CEntityMessageScreenOverlay>;
template class CBind_Clone<CUserMessageScreenTilt>;
