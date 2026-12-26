// src: schema - econ_gcmessages.proto, CMsgGCToGCGrantAccountRolledItems.items (field 2).
// Typed MergeFrom and copy paths both merge the field at +0x18. New allocates a
// 0x70-byte Item. The similar 0x68-byte message loops use different handlers.
#include "econ_gcmessages.pb.h"

namespace google {
namespace protobuf {
using RolledItem = ::CMsgGCToGCGrantAccountRolledItems_Item;
// The generated code calls both handlers out of line.
extern template void internal::GenericTypeHandler<RolledItem>::Merge(const RolledItem&, RolledItem*);
extern template RolledItem* internal::GenericTypeHandler<RolledItem>::New(Arena*);

namespace internal {
template <>
void RepeatedPtrFieldBase::MergeFrom<GenericTypeHandler<RolledItem>>(
    const RepeatedPtrFieldBase& other) {
  if (other.size() == 0) return;

  void** source = other.rep_->elements;
  const int count = other.size();
  void** destination = InternalExtend(count);
  const int reusable = rep_->allocated_size - current_size_;
  MergeFromInnerLoop<GenericTypeHandler<RolledItem>>(destination, source, count, reusable);

  const int size = current_size_ + count;
  current_size_ = size;
  if (rep_->allocated_size < size) rep_->allocated_size = size;
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google
