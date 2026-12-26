// src: host.dll:0x00b760 (protobuf_base_5fgcmessages_2eproto::AddDescriptorsImpl, 119 B)
// src: str "base_gcmessages.proto" + work/protos/gen/base_gcmessages.pb.cc lines 3051-3304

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

namespace protobuf_base_5fgcmessages_2eproto {

extern const char kDescriptor[];
void InitDefaults();
void protobuf_RegisterTypes(const ::std::string&);

void AddDescriptorsImpl() {
  InitDefaults();
  ::google::protobuf::DescriptorPool::InternalAddGeneratedFile(kDescriptor, 9737);
  ::google::protobuf::MessageFactory::InternalRegisterGeneratedFile(
      "base_gcmessages.proto", &protobuf_RegisterTypes);
  ::protobuf_steammessages_2eproto::AddDescriptors();
}

}  // namespace protobuf_base_5fgcmessages_2eproto
