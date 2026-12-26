// src: RTTI (`CProtobufBinding<CNetMessagePB<...>>::Clone`); Batch 10 cross-DLL twin sweep.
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

class KeyValues {
public:
    KeyValues* MakeCopy() const;
    void deleteThis();
};

template <typename T>
class CBaseCmdKeyValues : public T {
public:
    CBaseCmdKeyValues() : m_pKeyValues(nullptr) {}
    CBaseCmdKeyValues(const CBaseCmdKeyValues& other) : T(other), m_pKeyValues(nullptr) {
        if (other.m_pKeyValues) {
            SetKeyValues(other.m_pKeyValues->MakeCopy());
        }
    }
    ~CBaseCmdKeyValues() override {
        if (m_pKeyValues) {
            m_pKeyValues->deleteThis();
            m_pKeyValues = nullptr;
        }
    }
    void SetKeyValues(KeyValues* pKV);
    KeyValues* m_pKeyValues;
};


inline CMsgTEBaseBeam::CMsgTEBaseBeam(const CMsgTEBaseBeam& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  ::memcpy(&modelindex_, &from.modelindex_,
    static_cast<size_t>(reinterpret_cast<char*>(&flags_) -
    reinterpret_cast<char*>(&modelindex_)) + sizeof(flags_));
  // @@protoc_insertion_point(copy_constructor:CMsgTEBaseBeam)
}

inline CMsgVoiceAudio::CMsgVoiceAudio(const CMsgVoiceAudio& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  voice_data_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_voice_data()) {
    voice_data_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.voice_data_);
  }
  ::memcpy(&format_, &from.format_,
    static_cast<size_t>(reinterpret_cast<char*>(&uncompressed_sample_offset_) -
    reinterpret_cast<char*>(&format_)) + sizeof(uncompressed_sample_offset_));
  // @@protoc_insertion_point(copy_constructor:CMsgVoiceAudio)
}

inline CUserMessageCameraTransition_Transition_DataDriven::CUserMessageCameraTransition_Transition_DataDriven(const CUserMessageCameraTransition_Transition_DataDriven& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  filename_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_filename()) {
    filename_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.filename_);
  }
  attach_ent_index_ = from.attach_ent_index_;
  // @@protoc_insertion_point(copy_constructor:CUserMessageCameraTransition.Transition_DataDriven)
}

inline CUserMessageVGUIMenu_Keys::CUserMessageVGUIMenu_Keys(const CUserMessageVGUIMenu_Keys& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_name()) {
    name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.name_);
  }
  value_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_value()) {
    value_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.value_);
  }
  // @@protoc_insertion_point(copy_constructor:CUserMessageVGUIMenu.Keys)
}

inline CClientMsg_CustomGameEvent::CClientMsg_CustomGameEvent(const CClientMsg_CustomGameEvent& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  event_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_event_name()) {
    event_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.event_name_);
  }
  data_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_data()) {
    data_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.data_);
  }
  // @@protoc_insertion_point(copy_constructor:CClientMsg_CustomGameEvent)
}

inline CClientMsg_CustomGameEventBounce::CClientMsg_CustomGameEventBounce(const CClientMsg_CustomGameEventBounce& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  event_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_event_name()) {
    event_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.event_name_);
  }
  data_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_data()) {
    data_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.data_);
  }
  player_index_ = from.player_index_;
  // @@protoc_insertion_point(copy_constructor:CClientMsg_CustomGameEventBounce)
}

inline CUserMsg_CustomGameEvent::CUserMsg_CustomGameEvent(const CUserMsg_CustomGameEvent& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  event_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_event_name()) {
    event_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.event_name_);
  }
  data_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_data()) {
    data_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.data_);
  }
  // @@protoc_insertion_point(copy_constructor:CUserMsg_CustomGameEvent)
}

inline CUserMessageKeyHintText::CUserMessageKeyHintText(const CUserMessageKeyHintText& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0),
      messages_(from.messages_) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  // @@protoc_insertion_point(copy_constructor:CUserMessageKeyHintText)
}

inline CUserMessageTextMsg::CUserMessageTextMsg(const CUserMessageTextMsg& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0),
      param_(from.param_) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  dest_ = from.dest_;
  // @@protoc_insertion_point(copy_constructor:CUserMessageTextMsg)
}

inline ToolEvent_GetEntityInputsResult::ToolEvent_GetEntityInputsResult(const ToolEvent_GetEntityInputsResult& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0),
      input_list_(from.input_list_) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  // @@protoc_insertion_point(copy_constructor:ToolEvent_GetEntityInputsResult)
}

inline CUserMessageVGUIMenu::CUserMessageVGUIMenu(const CUserMessageVGUIMenu& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0),
      keys_(from.keys_) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_name()) {
    name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.name_);
  }
  show_ = from.show_;
  // @@protoc_insertion_point(copy_constructor:CUserMessageVGUIMenu)
}

inline CMsgTEBeamEnts::CMsgTEBeamEnts(const CMsgTEBeamEnts& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  if (from.has_base()) {
    base_ = new ::CMsgTEBaseBeam(*from.base_);
  } else {
    base_ = NULL;
  }
  ::memcpy(&startentity_, &from.startentity_,
    static_cast<size_t>(reinterpret_cast<char*>(&endentity_) -
    reinterpret_cast<char*>(&startentity_)) + sizeof(endentity_));
  // @@protoc_insertion_point(copy_constructor:CMsgTEBeamEnts)
}

inline CMsgTEBeamRing::CMsgTEBeamRing(const CMsgTEBeamRing& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  if (from.has_base()) {
    base_ = new ::CMsgTEBaseBeam(*from.base_);
  } else {
    base_ = NULL;
  }
  ::memcpy(&startentity_, &from.startentity_,
    static_cast<size_t>(reinterpret_cast<char*>(&endentity_) -
    reinterpret_cast<char*>(&startentity_)) + sizeof(endentity_));
  // @@protoc_insertion_point(copy_constructor:CMsgTEBeamRing)
}

inline CUserMessageCameraTransition::CUserMessageCameraTransition(const CUserMessageCameraTransition& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  if (from.has_params_data_driven()) {
    params_data_driven_ = new ::CUserMessageCameraTransition_Transition_DataDriven(*from.params_data_driven_);
  } else {
    params_data_driven_ = NULL;
  }
  ::memcpy(&camera_type_, &from.camera_type_,
    static_cast<size_t>(reinterpret_cast<char*>(&duration_) -
    reinterpret_cast<char*>(&camera_type_)) + sizeof(duration_));
  // @@protoc_insertion_point(copy_constructor:CUserMessageCameraTransition)
}

inline CCLCMsg_VoiceData::CCLCMsg_VoiceData(const CCLCMsg_VoiceData& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  if (from.has_audio()) {
    audio_ = new ::CMsgVoiceAudio(*from.audio_);
  } else {
    audio_ = NULL;
  }
  ::memcpy(&xuid_, &from.xuid_,
    static_cast<size_t>(reinterpret_cast<char*>(&tick_) -
    reinterpret_cast<char*>(&xuid_)) + sizeof(tick_));
  // @@protoc_insertion_point(copy_constructor:CCLCMsg_VoiceData)
}

inline CP2P_Voice::CP2P_Voice(const CP2P_Voice& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  if (from.has_audio()) {
    audio_ = new ::CMsgVoiceAudio(*from.audio_);
  } else {
    audio_ = NULL;
  }
  broadcast_group_ = from.broadcast_group_;
  // @@protoc_insertion_point(copy_constructor:CP2P_Voice)
}

inline CSVCMsg_VoiceData::CSVCMsg_VoiceData(const CSVCMsg_VoiceData& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  if (from.has_audio()) {
    audio_ = new ::CMsgVoiceAudio(*from.audio_);
  } else {
    audio_ = NULL;
  }
  ::memcpy(&client_, &from.client_,
    static_cast<size_t>(reinterpret_cast<char*>(&tick_) -
    reinterpret_cast<char*>(&client_)) + sizeof(tick_));
  // @@protoc_insertion_point(copy_constructor:CSVCMsg_VoiceData)
}

inline CMsgSource1LegacyGameEventList::CMsgSource1LegacyGameEventList(const CMsgSource1LegacyGameEventList& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0),
      descriptors_(from.descriptors_) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  // @@protoc_insertion_point(copy_constructor:CMsgSource1LegacyGameEventList)
}

inline CMsgSource1LegacyGameEvent::CMsgSource1LegacyGameEvent(const CMsgSource1LegacyGameEvent& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0),
      keys_(from.keys_) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  event_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (from.has_event_name()) {
    event_name_.AssignWithDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited(), from.event_name_);
  }
  eventid_ = from.eventid_;
  // @@protoc_insertion_point(copy_constructor:CMsgSource1LegacyGameEvent)
}

template class CBind_Clone<CBaseCmdKeyValues<CClientMsg_CustomGameEvent>>;
template class CBind_Clone<CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>>;
template class CBind_Clone<CBaseCmdKeyValues<CUserMsg_CustomGameEvent>>;
template class CBind_Clone<CUserMessageKeyHintText>;
template class CBind_Clone<CUserMessageTextMsg>;
template class CBind_Clone<ToolEvent_GetEntityInputsResult>;
template class CBind_Clone<CUserMessageVGUIMenu>;
template class CBind_Clone<CMsgTEBeamEnts>;
template class CBind_Clone<CMsgTEBeamRing>;
template class CBind_Clone<CUserMessageCameraTransition>;
template class CBind_Clone<CCLCMsg_VoiceData>;
template class CBind_Clone<CP2P_Voice>;
template class CBind_Clone<CSVCMsg_VoiceData>;
template class CBind_Clone<CMsgSource1LegacyGameEventList>;
template class CBind_Clone<CMsgSource1LegacyGameEvent>;
