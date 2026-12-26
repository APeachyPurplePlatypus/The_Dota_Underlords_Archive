// src: RTTI CGCStorePurchaseInit_LineItem (host.dll @ 0x00bc30, 173 B)
// Field names recovered from embedded proto descriptor in host.dll.
#include <stdint.h>

namespace google { namespace protobuf {
namespace io { class CodedOutputStream; }
class UnknownFieldSet;
namespace internal {
struct InternalMetadataWithArena {
    uintptr_t ptr_;
    bool have_unknown_fields() const { return (ptr_ & 1) != 0; }
    const UnknownFieldSet& unknown_fields() const {
        return *reinterpret_cast<const UnknownFieldSet*>(ptr_ & ~uintptr_t(1));
    }
};
struct WireFormatLite {
    static void WriteUInt32(int field_number, uint32_t value, io::CodedOutputStream* output);
    static void WriteUInt64(int field_number, uint64_t value, io::CodedOutputStream* output);
};
struct InternalWireFormat {
    static void SerializeUnknownFields(const UnknownFieldSet& unknown_fields,
                                       io::CodedOutputStream* output);
};
} // namespace internal
}} // namespace google::protobuf

class CGCStorePurchaseInit_LineItem {
public:
    virtual ~CGCStorePurchaseInit_LineItem() {}
    void SerializeWithCachedSizes(google::protobuf::io::CodedOutputStream* output) const;

    google::protobuf::internal::InternalMetadataWithArena m_internalMetadata;
    uint32_t m_hasBits;
    mutable int m_cachedSize;
    uint32_t m_itemDefId;
    uint32_t m_quantity;
    uint32_t m_costInLocalCurrency;
    uint32_t m_purchaseType;
    uint64_t m_sourceReferenceId;
};

void CGCStorePurchaseInit_LineItem::SerializeWithCachedSizes(
    google::protobuf::io::CodedOutputStream* output) const {
    uint32_t hasBits = m_hasBits;
    if (hasBits & 0x00000001u) {
        google::protobuf::internal::WireFormatLite::WriteUInt32(1, m_itemDefId, output);
    }
    if (hasBits & 0x00000002u) {
        google::protobuf::internal::WireFormatLite::WriteUInt32(2, m_quantity, output);
    }
    if (hasBits & 0x00000004u) {
        google::protobuf::internal::WireFormatLite::WriteUInt32(3, m_costInLocalCurrency, output);
    }
    if (hasBits & 0x00000008u) {
        google::protobuf::internal::WireFormatLite::WriteUInt32(4, m_purchaseType, output);
    }
    if (hasBits & 0x00000010u) {
        google::protobuf::internal::WireFormatLite::WriteUInt64(5, m_sourceReferenceId, output);
    }
    if (m_internalMetadata.have_unknown_fields()) {
        google::protobuf::internal::InternalWireFormat::SerializeUnknownFields(
            m_internalMetadata.unknown_fields(), output);
    }
}
