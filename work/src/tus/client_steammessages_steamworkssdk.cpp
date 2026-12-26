// src: the six steamworkssdk proto files whose serialized descriptors client.dll embeds (0xec2950 player, 0xec6690
//      publishedfile, 0xec8b60 unified_base, ...). work/protos/steammessages_*.steamworkssdk.proto are their texts: protoc
//      3.5.1 turns each back into the embedded bytes. Below is the protoc output; its only change is a #line with the shipped file name. Link-time build (/GL): the
//      AddDescriptors function of unified_base is expanded into the AddDescriptorsImpl functions of the others.
#include <string>

namespace std {
extern template basic_string<char>& basic_string<char>::assign(const char*, size_t); // src: client.dll:0x090ff0, one copy for all users
}

#include "steammessages_unified_base.steamworkssdk.pb.cc"
#include "steammessages_cloud.steamworkssdk.pb.cc"
#include "steammessages_helprequest.steamworkssdk.pb.cc"
#include "steammessages_oauth.steamworkssdk.pb.cc"
#include "steammessages_player.steamworkssdk.pb.cc"
#include "steammessages_publishedfile.steamworkssdk.pb.cc"
