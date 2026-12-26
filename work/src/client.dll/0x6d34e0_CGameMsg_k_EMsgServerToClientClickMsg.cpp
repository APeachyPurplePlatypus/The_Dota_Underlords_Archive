// src: RTTI CGameMsg_k_EMsgServerToClientClickMsg
#include <google/protobuf/descriptor.h>
#include "../../protos/tier0_new.h"
#include "../../protos/gen/dac_gamemessages.pb.h"

extern "C" __declspec(dllimport) void LoggingSystem_Log(int channel, int severity, const char* fmt, ...);
extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channel, int severity);
extern int g_GameMsgChannel;

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgServerToClientClickMsgImpl();
inline void InitDefaultsCMsgServerToClientClickMsg() {
  static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
  ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgServerToClientClickMsgImpl);
}
}
inline CMsgServerToClientClickMsg::CMsgServerToClientClickMsg()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgServerToClientClickMsg();
  }
  SharedCtor();
}
inline void CMsgServerToClientClickMsg::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&click_type_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&click_z_) -
      reinterpret_cast<char*>(&click_type_)) + sizeof(click_z_));
}
inline CMsgServerToClientClickMsg::~CMsgServerToClientClickMsg() { SharedDtor(); }
inline void CMsgServerToClientClickMsg::SharedDtor() {}

class CGameMsg_k_EMsgServerToClientClickMsg {
public:
  virtual void v0();
  virtual void v1();
  virtual void OnMessage(const CMsgServerToClientClickMsg& msg);
  void Dispatch(int unused, const void* data, int size);
};

void CGameMsg_k_EMsgServerToClientClickMsg::Dispatch(int unused, const void* data, int size) {
  CMsgServerToClientClickMsg msg;
  if (!msg.ParseFromArray(data, size)) {
    if (LoggingSystem_IsChannelEnabled(g_GameMsgChannel, 2)) {
      LoggingSystem_Log(g_GameMsgChannel, 2, "Failed to parse message %s from provided network data of %u bytes\n", msg.GetDescriptor()->name().c_str(), size);
    }
  } else {
    OnMessage(msg);
  }
}
