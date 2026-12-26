// src: RTTI CGCStorePurchaseInit_LineItem (host.dll @ 0x00c3a0, 97 B)
#include <google/protobuf/stubs/once.h>

namespace google { namespace protobuf {
struct Metadata {
    const void* descriptor;
    const void* reflection;
};
}} // namespace google::protobuf

extern google::protobuf::ProtobufOnceType protobuf_AssignDescriptorsOnce_once;
extern void protobuf_AssignDescriptors();
alignas(16) google::protobuf::Metadata file_level_metadata[2];

class CGCStorePurchaseInit_LineItem {
public:
    google::protobuf::Metadata GetMetadata() const;
};

google::protobuf::Metadata CGCStorePurchaseInit_LineItem::GetMetadata() const {
    google::protobuf::GoogleOnceInit(&protobuf_AssignDescriptorsOnce_once,
                                     &protobuf_AssignDescriptors);
    return file_level_metadata[0];
}
