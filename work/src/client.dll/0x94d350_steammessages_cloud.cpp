// src: str - steammessages_cloud.steamworkssdk.proto
// src: guess - protoc 3.5.1 descriptor assignment pattern, as in netmessages.pb.cc.
#include <google/protobuf/generated_message_reflection.h>
#include <google/protobuf/stubs/once.h>

// src: guess - the client shares the out-of-line string assignment at 0x090ff0.
namespace std {
extern template basic_string<char>& basic_string<char>::assign(const char*, size_t);
}

namespace protobuf_steammessages_5fcloud_2esteamworkssdk_2eproto {
namespace pb = ::google::protobuf;

struct TableStruct {
    static const pb::uint32 offsets[];
};
extern const pb::internal::MigrationSchema schemas[];
extern const pb::Message* const file_default_instances[];
extern pb::Metadata file_level_metadata[];

void AddDescriptorsImpl();

void protobuf_AssignDescriptors() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    pb::GoogleOnceInit(&once, &AddDescriptorsImpl);
    pb::internal::AssignDescriptors(
        "steammessages_cloud.steamworkssdk.proto", schemas, file_default_instances,
        TableStruct::offsets, nullptr, file_level_metadata, nullptr, nullptr);
}
}  // namespace protobuf_steammessages_5fcloud_2esteamworkssdk_2eproto
