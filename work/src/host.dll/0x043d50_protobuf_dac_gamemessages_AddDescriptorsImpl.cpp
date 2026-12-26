// src: host.dll:0x043d50 (protobuf_dac_5fgamemessages_2eproto::AddDescriptorsImpl, 246 B)
// src: str "dac_gamemessages.proto" + work/protos/gen/dac_gamemessages.pb.cc lines 5636-6420

#include <google/protobuf/stubs/once.h>
#include <google/protobuf/descriptor.h>
#include <google/protobuf/message.h>

namespace protobuf_steammessages_2eproto {
extern ::google::protobuf::ProtobufOnceType g_once;
void AddDescriptorsImpl();
inline void AddDescriptors() {
  ::google::protobuf::GoogleOnceInit(&g_once, &AddDescriptorsImpl);
}
}  // namespace protobuf_steammessages_2eproto

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
extern ::google::protobuf::ProtobufOnceType g_once;
void AddDescriptorsImpl();
inline void AddDescriptors() {
  ::google::protobuf::GoogleOnceInit(&g_once, &AddDescriptorsImpl);
}
}  // namespace protobuf_dac_5fgcmessages_5fcommon_2eproto

namespace protobuf_usermessages_2eproto {
extern ::google::protobuf::ProtobufOnceType g_once;
void AddDescriptorsImpl();
inline void AddDescriptors() {
  ::google::protobuf::GoogleOnceInit(&g_once, &AddDescriptorsImpl);
}
}  // namespace protobuf_usermessages_2eproto

namespace protobuf_dac_5fgamemessages_2eproto {

extern const char kDescriptor[];
void InitDefaults();
void protobuf_RegisterTypes(const ::std::string&);

void AddDescriptorsImpl() {
  InitDefaults();
  ::google::protobuf::DescriptorPool::InternalAddGeneratedFile(kDescriptor, 30909);
  ::google::protobuf::MessageFactory::InternalRegisterGeneratedFile(
      "dac_gamemessages.proto", &protobuf_RegisterTypes);
  ::protobuf_steammessages_2eproto::AddDescriptors();
  ::protobuf_dac_5fgcmessages_5fcommon_2eproto::AddDescriptors();
  ::protobuf_usermessages_2eproto::AddDescriptors();
}

}  // namespace protobuf_dac_5fgamemessages_2eproto
