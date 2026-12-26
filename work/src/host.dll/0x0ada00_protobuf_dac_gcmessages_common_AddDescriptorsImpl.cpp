// src: host.dll:0x0ada00 (protobuf_dac_5fgcmessages_5fcommon_2eproto::AddDescriptorsImpl, 184 B)
// src: str "dac_gcmessages_common.proto" + work/protos/gen/dac_gcmessages_common.pb.cc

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

namespace protobuf_econ_5fgcmessages_2eproto {
extern ::google::protobuf::ProtobufOnceType g_once;
void AddDescriptorsImpl();
inline void AddDescriptors() {
  ::google::protobuf::GoogleOnceInit(&g_once, &AddDescriptorsImpl);
}
}  // namespace protobuf_econ_5fgcmessages_2eproto

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {

extern const char kDescriptor[];
void InitDefaults();
void protobuf_RegisterTypes(const ::std::string&);

void AddDescriptorsImpl() {
  InitDefaults();
  ::google::protobuf::DescriptorPool::InternalAddGeneratedFile(kDescriptor, 7784);
  ::google::protobuf::MessageFactory::InternalRegisterGeneratedFile(
      "dac_gcmessages_common.proto", &protobuf_RegisterTypes);
  ::protobuf_steammessages_2eproto::AddDescriptors();
  ::protobuf_econ_5fgcmessages_2eproto::AddDescriptors();
}

}  // namespace protobuf_dac_5fgcmessages_5fcommon_2eproto
