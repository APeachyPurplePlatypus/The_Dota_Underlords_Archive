// src: steammessages_publishedfile.steamworkssdk.proto and protobuf 3.5.1 repeated_field.h.
// GetDetails_Response (0x97391a) and GetUserFiles_Response (0x975fd0) both merge
// repeated PublishedFileDetails. The element constructor is at 0x96d2a0.
#include "steammessages_publishedfile.steamworkssdk.pb.h"

namespace google {
namespace protobuf {
namespace internal {

template void RepeatedPtrFieldBase::MergeFromInnerLoop<
    RepeatedPtrField<PublishedFileDetails>::TypeHandler>(void**, void**, int, int);

}  // namespace internal
}  // namespace protobuf
}  // namespace google
