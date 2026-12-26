// src: host.dll:0x1114b0 (protobuf_gcsdk_5fgcmessages_2eproto::AddDescriptorsImpl, 119 B)
// src: str "gcsdk_gcmessages.proto" + work/protos/gen/gcsdk_gcmessages.pb.cc lines 2731-2945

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

namespace protobuf_gcsdk_5fgcmessages_2eproto {

extern const char kDescriptor[];
void InitDefaults();
void protobuf_RegisterTypes(const ::std::string&);

void AddDescriptorsImpl() {
  InitDefaults();
  ::google::protobuf::DescriptorPool::InternalAddGeneratedFile(kDescriptor, 8135);
  ::google::protobuf::MessageFactory::InternalRegisterGeneratedFile(
      "gcsdk_gcmessages.proto", &protobuf_RegisterTypes);
  ::protobuf_steammessages_2eproto::AddDescriptors();
}

}  // namespace protobuf_gcsdk_5fgcmessages_2eproto
