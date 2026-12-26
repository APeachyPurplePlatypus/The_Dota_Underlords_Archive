// src: RTTI (`CNetMessagePB<...>::CProtobufBinding::Copy`, leaders server.dll @ 0x41b110 [127 B],
//            0x7a05b0 [123 B], 0x0a13d0 [154 B], 0x774e60 [222 B], 0x79c930 [128 B], etc.)
// Reconstructed from extracted `work/protos/gen/*.pb.h` / `*.pb.cc` with verbatim protoc 3.5.1
// inline `Clear()` bodies and out-of-line `MergeFrom(const T&)`, matching all open Copy bindings.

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

class CNetMessage {
public:
    virtual ~CNetMessage() {}
};

class IProtobufBinding {
public:
    virtual void Copy(const CNetMessage* pSrc, CNetMessage* pDst) = 0;
};

template <typename T>
class CProtobufBinding : public IProtobufBinding {
public:
    void Copy(const CNetMessage* pSrc, CNetMessage* pDst) override {
        if (pSrc != pDst) {
            T* pDstMsg = reinterpret_cast<T*>(pDst);
            pDstMsg->Clear();
            pDstMsg->MergeFrom(*reinterpret_cast<const T*>(pSrc));
        }
    }
};

inline void CClientMsg_ClientUIEvent::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!data1_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*data1_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!data2_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*data2_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 28u) {
    ::memset(&event_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&client_ehandle_) -
        reinterpret_cast<char*>(&event_)) + sizeof(client_ehandle_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CClientMsg_CustomGameEvent::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!event_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*event_name_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!data_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*data_.UnsafeRawStringPointer())->clear();
    }
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CClientMsg_CustomGameEventBounce::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!event_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*event_name_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!data_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*data_.UnsafeRawStringPointer())->clear();
    }
  }
  player_index_ = 0;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMsg_CustomGameEvent::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!event_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*event_name_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!data_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*data_.UnsafeRawStringPointer())->clear();
    }
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgSosStartSoundEvent::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!packed_params_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*packed_params_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 62u) {
    ::memset(&soundevent_guid_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&start_time_) -
        reinterpret_cast<char*>(&soundevent_guid_)) + sizeof(start_time_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageSayText2::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 31u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!messagename_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*messagename_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!param1_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*param1_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000004u) {
      GOOGLE_DCHECK(!param2_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*param2_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000008u) {
      GOOGLE_DCHECK(!param3_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*param3_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000010u) {
      GOOGLE_DCHECK(!param4_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*param4_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 96u) {
    ::memset(&entityindex_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&chat_) -
        reinterpret_cast<char*>(&entityindex_)) + sizeof(chat_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void ToolEvent_FireEntityInput::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 3u) {
    if (cached_has_bits & 0x00000001u) {
      GOOGLE_DCHECK(!input_name_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*input_name_.UnsafeRawStringPointer())->clear();
    }
    if (cached_has_bits & 0x00000002u) {
      GOOGLE_DCHECK(!input_param_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
      (*input_param_.UnsafeRawStringPointer())->clear();
    }
  }
  if (cached_has_bits & 12u) {
    ::memset(&ehandle_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&clientsideentity_) -
        reinterpret_cast<char*>(&ehandle_)) + sizeof(clientsideentity_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageVoiceMask::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  gamerules_masks_.Clear();
  ban_masks_.Clear();
  mod_enable_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCrosshairAngle::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(angcrosshair_ != NULL);
    angcrosshair_->Clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageColoredText::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!text_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*text_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 62u) {
    ::memset(&color_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&context_team_id_) -
        reinterpret_cast<char*>(&color_)) + sizeof(context_team_id_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageShowMenu::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!menustring_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*menustring_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&validslots_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&needmore_) -
        reinterpret_cast<char*>(&validslots_)) + sizeof(needmore_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageCloseCaptionPlaceholder::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!string_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*string_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&duration_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&ent_index_) -
        reinterpret_cast<char*>(&duration_)) + sizeof(ent_index_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CUserMessageHudMsg::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!message_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*message_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 254u) {
    ::memset(&channel_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&fade_in_time_) -
        reinterpret_cast<char*>(&channel_)) + sizeof(fade_in_time_));
  }
  if (cached_has_bits & 1792u) {
    ::memset(&fade_out_time_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&fx_time_) -
        reinterpret_cast<char*>(&fade_out_time_)) + sizeof(fx_time_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CEntityMessageScreenOverlay::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(entity_msg_ != NULL);
    entity_msg_->Clear();
  }
  start_effect_ = false;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CSVCMsg_HLTVStatus::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(!master_.IsDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited()));
    (*master_.UnsafeRawStringPointer())->clear();
  }
  if (cached_has_bits & 14u) {
    ::memset(&clients_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&proxies_) -
        reinterpret_cast<char*>(&clients_)) + sizeof(proxies_));
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgTEEffectDispatch::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(effectdata_ != NULL);
    effectdata_->Clear();
  }
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CMsgTELargeFunnel::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(origin_ != NULL);
    origin_->Clear();
  }
  reversed_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

inline void CP2P_Voice::Clear() {
  ::google::protobuf::uint32 cached_has_bits = 0;
  // Prevent compiler warnings about cached_has_bits being unused
  (void) cached_has_bits;

  cached_has_bits = _has_bits_[0];
  if (cached_has_bits & 0x00000001u) {
    GOOGLE_DCHECK(audio_ != NULL);
    audio_->Clear();
  }
  broadcast_group_ = 0u;
  _has_bits_.Clear();
  _internal_metadata_.Clear();
}

CProtobufBinding<CClientMsg_ClientUIEvent> g_CopyBinding_0;
CProtobufBinding<CClientMsg_CustomGameEvent> g_CopyBinding_1;
CProtobufBinding<CClientMsg_CustomGameEventBounce> g_CopyBinding_2;
CProtobufBinding<CUserMsg_CustomGameEvent> g_CopyBinding_3;
CProtobufBinding<CMsgSosStartSoundEvent> g_CopyBinding_4;
CProtobufBinding<CUserMessageSayText2> g_CopyBinding_5;
CProtobufBinding<ToolEvent_FireEntityInput> g_CopyBinding_6;
CProtobufBinding<CUserMessageVoiceMask> g_CopyBinding_7;
CProtobufBinding<CUserMessageCrosshairAngle> g_CopyBinding_8;
CProtobufBinding<CUserMessageColoredText> g_CopyBinding_9;
CProtobufBinding<CUserMessageShowMenu> g_CopyBinding_10;
CProtobufBinding<CUserMessageCloseCaptionPlaceholder> g_CopyBinding_11;
CProtobufBinding<CUserMessageHudMsg> g_CopyBinding_12;
CProtobufBinding<CEntityMessageScreenOverlay> g_CopyBinding_13;
CProtobufBinding<CSVCMsg_HLTVStatus> g_CopyBinding_14;
CProtobufBinding<CMsgTEEffectDispatch> g_CopyBinding_15;
CProtobufBinding<CMsgTELargeFunnel> g_CopyBinding_16;
CProtobufBinding<CP2P_Voice> g_CopyBinding_17;
