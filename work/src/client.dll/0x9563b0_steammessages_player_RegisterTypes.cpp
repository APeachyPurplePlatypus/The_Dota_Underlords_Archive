// src: steammessages_player.steamworkssdk.pb.cc (protoc 3.5.1).
// AddDescriptorsImpl pairs this callback at 0x9563ea with the player proto.
// AssignDescriptorsOnce (0x956360) invokes AssignDescriptors (0x956240),
// which references the same metadata array at 0x9562e4.
#include <google/protobuf/generated_message_reflection.h>

namespace protobuf_steammessages_5fplayer_2esteamworkssdk_2eproto {
extern ::google::protobuf::Metadata file_level_metadata[38];
void protobuf_AssignDescriptorsOnce();

void protobuf_RegisterTypes(const ::std::string&) {
    protobuf_AssignDescriptorsOnce();
    ::google::protobuf::internal::RegisterAllTypes(file_level_metadata, 38);
}
}  // namespace protobuf_steammessages_5fplayer_2esteamworkssdk_2eproto
