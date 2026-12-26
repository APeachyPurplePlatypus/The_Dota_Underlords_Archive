// src: steammessages_helprequest.steamworkssdk.pb.cc (protoc 3.5.1).
// AddDescriptorsImpl pairs this callback with the filename at 0x95159a.
// The once helper at 0x951490 calls AssignDescriptors (0x951380), which
// references the same metadata array at 0x95140b as RegisterTypes at 0x9514ee.
#include <google/protobuf/generated_message_reflection.h>

namespace protobuf_steammessages_5fhelprequest_2esteamworkssdk_2eproto {
extern ::google::protobuf::Metadata file_level_metadata[2];
void protobuf_AssignDescriptorsOnce();

void protobuf_RegisterTypes(const ::std::string&) {
    protobuf_AssignDescriptorsOnce();
    ::google::protobuf::internal::RegisterAllTypes(file_level_metadata, 2);
}
}  // namespace protobuf_steammessages_5fhelprequest_2esteamworkssdk_2eproto
