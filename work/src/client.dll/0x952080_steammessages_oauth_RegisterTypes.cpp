// src: steammessages_oauth.steamworkssdk.pb.cc (protoc 3.5.1).
// AddDescriptorsImpl pairs this callback with the OAuth filename at 0x95213a.
// The once helper at 0x952030 invokes AssignDescriptors, which references
// the same two-entry metadata array at 0x951fad.
#include <google/protobuf/generated_message_reflection.h>

namespace protobuf_steammessages_5foauth_2esteamworkssdk_2eproto {
extern ::google::protobuf::Metadata file_level_metadata[2];
void protobuf_AssignDescriptorsOnce();

void protobuf_RegisterTypes(const ::std::string&) {
    protobuf_AssignDescriptorsOnce();
    ::google::protobuf::internal::RegisterAllTypes(file_level_metadata, 2);
}
}  // namespace protobuf_steammessages_5foauth_2esteamworkssdk_2eproto
