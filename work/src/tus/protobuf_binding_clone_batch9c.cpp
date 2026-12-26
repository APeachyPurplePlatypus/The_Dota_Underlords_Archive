// src: RTTI (`CProtobufBinding<CNetMessagePB<...>>::Clone`); Batch 9c cross-DLL twin sweep.
// PROVISIONAL: pasted-def (generated *.pb.cc copy ctors inlined pending /GL LTCG link)
// Uses real extracted work/protos/gen/*.pb.h + work/protos/tier0_new.h
// with proven reference-parameter local-pointer idiom from work/notes/pb-binding-clone-lever.md.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "gametoolevents.pb.h"
#include "networkbasetypes.pb.h"
#include "te.pb.h"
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

inline CEntityMessageRemoveAllDecals::CEntityMessageRemoveAllDecals(const CEntityMessageRemoveAllDecals& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    if (from.has_entity_msg()) {
        entity_msg_ = new ::CEntityMsg(*from.entity_msg_);
    } else {
        entity_msg_ = NULL;
    }
    remove_decals_ = from.remove_decals_;
}

inline CMsgTEGlowSprite::CMsgTEGlowSprite(const CMsgTEGlowSprite& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    if (from.has_origin()) {
        origin_ = new ::CMsgVector(*from.origin_);
    } else {
        origin_ = NULL;
    }
    ::memcpy(&scale_, &from.scale_,
        static_cast<size_t>(reinterpret_cast<char*>(&brightness_) -
        reinterpret_cast<char*>(&scale_)) + sizeof(brightness_));
}

inline CMsgTELargeFunnel::CMsgTELargeFunnel(const CMsgTELargeFunnel& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    if (from.has_origin()) {
        origin_ = new ::CMsgVector(*from.origin_);
    } else {
        origin_ = NULL;
    }
    reversed_ = from.reversed_;
}

inline CMsgTEPlayerDecal::CMsgTEPlayerDecal(const CMsgTEPlayerDecal& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    if (from.has_origin()) {
        origin_ = new ::CMsgVector(*from.origin_);
    } else {
        origin_ = NULL;
    }
    ::memcpy(&player_, &from.player_,
        static_cast<size_t>(reinterpret_cast<char*>(&entity_) -
        reinterpret_cast<char*>(&player_)) + sizeof(entity_));
}

inline CMsgTESmoke::CMsgTESmoke(const CMsgTESmoke& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    if (from.has_origin()) {
        origin_ = new ::CMsgVector(*from.origin_);
    } else {
        origin_ = NULL;
    }
    scale_ = from.scale_;
}

inline CUserMessageGameTitle::CUserMessageGameTitle(const CUserMessageGameTitle& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
}

inline CUserMessageRequestState::CUserMessageRequestState(const CUserMessageRequestState& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
}

inline CUserMessageResetHUD::CUserMessageResetHUD(const CUserMessageResetHUD& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
}

inline RestartMapToolEvent::RestartMapToolEvent(const RestartMapToolEvent& from)
    : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
}

template class CBind_Clone<CEntityMessageRemoveAllDecals>;
template class CBind_Clone<CMsgTEGlowSprite>;
template class CBind_Clone<CMsgTELargeFunnel>;
template class CBind_Clone<CMsgTEPlayerDecal>;
template class CBind_Clone<CMsgTESmoke>;
template class CBind_Clone<CUserMessageGameTitle>;
template class CBind_Clone<CUserMessageRequestState>;
template class CBind_Clone<CUserMessageResetHUD>;
template class CBind_Clone<RestartMapToolEvent>;
