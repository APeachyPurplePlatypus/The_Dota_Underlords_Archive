// src: RTTI CGCStorePurchaseInit_LineItem (host.dll @ 0x00b7e0..0x00b86c, 140 B across 5 chained .pdata chunks)
// Reconstructed scalar deleting destructor (MSVC 14.29 --profile valve).
#include <stdint.h>

namespace google { namespace protobuf {
class Arena;
class UnknownFieldSet {
public:
    void ClearAndFreeMemory();
    ~UnknownFieldSet() {
        if (fields_ != nullptr) {
            ClearAndFreeMemory();
        }
    }
    void* fields_;
};

namespace internal {
struct InternalMetadataWithArena {
    struct Container {
        UnknownFieldSet unknown_fields;
        Arena* arena;
    };

    uintptr_t ptr_;

    bool have_unknown_fields() const { return (ptr_ & 1) != 0; }

    template <typename U> U* PtrValue() const {
        return reinterpret_cast<U*>(ptr_ & ~uintptr_t(1));
    }

    Arena* arena() const {
        return have_unknown_fields() ? PtrValue<Container>()->arena : PtrValue<Arena>();
    }

    ~InternalMetadataWithArena() {
        if (have_unknown_fields() && arena() == nullptr) {
            delete PtrValue<Container>();
        }
        ptr_ = 0;
    }
};
} // namespace internal

class MessageLite {
public:
    virtual ~MessageLite() {}
};
}} // namespace google::protobuf

class CGCStorePurchaseInit_LineItem : public google::protobuf::MessageLite {
public:
    virtual ~CGCStorePurchaseInit_LineItem();

    google::protobuf::internal::InternalMetadataWithArena m_internalMetadata;
    uint32_t m_hasBits;
    mutable int m_cachedSize;
    uint32_t m_itemDefId;
    uint32_t m_quantity;
    uint32_t m_costInLocalCurrency;
    uint32_t m_purchaseType;
    uint64_t m_sourceReferenceId;
};

CGCStorePurchaseInit_LineItem::~CGCStorePurchaseInit_LineItem() {
}
