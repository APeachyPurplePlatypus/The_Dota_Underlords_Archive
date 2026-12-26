// src: RTTI CGameMsg_k_EMsgNetBufferRemoved
#include <google/protobuf/descriptor.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"

extern "C" __declspec(dllimport) void LoggingSystem_Log(int channel, int severity, const char* fmt, ...);
extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channel, int severity);
extern int g_GameMsgChannel;

inline CMsgNetBufferRemoved::CMsgNetBufferRemoved()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgNetBufferRemoved();
  }
  SharedCtor();
}
inline void CMsgNetBufferRemoved::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&net_buffer_type_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&net_buffer_id_) -
      reinterpret_cast<char*>(&net_buffer_type_)) + sizeof(net_buffer_id_));
}
inline CMsgNetBufferRemoved::~CMsgNetBufferRemoved() { SharedDtor(); }
inline void CMsgNetBufferRemoved::SharedDtor() {}

class CGameMsg_k_EMsgNetBufferRemoved {
public:
  virtual void v0();
  virtual void v1();
  virtual void OnMessage(const CMsgNetBufferRemoved& msg);
  void Dispatch(int unused, const void* data, int size);
};

void CGameMsg_k_EMsgNetBufferRemoved::Dispatch(int unused, const void* data, int size) {
  CMsgNetBufferRemoved msg;
  if (!msg.ParseFromArray(data, size)) {
    if (LoggingSystem_IsChannelEnabled(g_GameMsgChannel, 2)) {
      LoggingSystem_Log(g_GameMsgChannel, 2, "Failed to parse message %s from provided network data of %u bytes\n", msg.GetDescriptor()->name().c_str(), size);
    }
  } else {
    OnMessage(msg);
  }
}
