// src: RTTI .?AV?$CProtoBufSharedObject@VCSOEconGameAccountClient@@$06@GCSDK@@;
//      client.dll:0x920c20 (162 B, 5 chunks) scalar deleting destructor.
// Canonical protobuf_gen recipe: 14.29.30037 --profile valve /Ob3 /Iwork/include.
// (Also matches 100% byte-identically on 14.29.30148 /Ob3 /fp:fast and /Ob3 /d2OptimizeMagicStatics- /fp:fast.)
#include <stddef.h>
#include <stdint.h>

void __cdecl operator delete(void* pMem, size_t nSize) noexcept;

namespace google { namespace protobuf {
class UnknownFieldSet {
public:
    ~UnknownFieldSet() {
        if (m_pUnknownFields) {
            ClearFallback();
        }
    }

private:
    void ClearFallback();

    void* m_pUnknownFields; // +0x00
    void* m_pArena;         // +0x08
    friend class InternalMetadataWithArenaBase;
};
static_assert(sizeof(UnknownFieldSet) == 0x10, "UnknownFieldSet size");

class InternalMetadataWithArenaBase {
public:
    ~InternalMetadataWithArenaBase() {
        if (have_unknown_fields() && arena() == nullptr) {
            delete PtrValue<UnknownFieldSet>();
        }
        m_ptr = nullptr;
    }

    bool have_unknown_fields() const {
        return (reinterpret_cast<uintptr_t>(m_ptr) & 1) == 1;
    }

    void* arena() const {
        if (have_unknown_fields()) {
            return PtrValue<UnknownFieldSet>()->m_pArena;
        }
        return m_ptr;
    }

    template <typename T>
    T* PtrValue() const {
        return reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(m_ptr) & ~static_cast<uintptr_t>(1));
    }

private:
    void* m_ptr; // +0x00
};

class MessageLite {
public:
    virtual ~MessageLite() {}
};

class Message : public MessageLite {
public:
    ~Message() override {}
};
}} // namespace google::protobuf

class CSOEconGameAccountClient : public google::protobuf::Message {
public:
    ~CSOEconGameAccountClient() override {}
    google::protobuf::InternalMetadataWithArenaBase m_InternalMetadata; // +0x08
    uint64_t m_ullAccountFields[4];                                     // +0x10..+0x2f
};
static_assert(sizeof(CSOEconGameAccountClient) == 0x30, "CSOEconGameAccountClient size");

namespace GCSDK {

class CSharedObject {
public:
    virtual ~CSharedObject() {}
};

class CProtoBufSharedObjectBase : public CSharedObject {
public:
    ~CProtoBufSharedObjectBase() override {}
};

template <typename T, int N>
class CProtoBufSharedObject : public CProtoBufSharedObjectBase {
public:
    CProtoBufSharedObject();
    ~CProtoBufSharedObject() override {}

    T m_Object; // +0x08
};

template <typename T, int N>
CProtoBufSharedObject<T, N>::CProtoBufSharedObject() {}

template class CProtoBufSharedObject<CSOEconGameAccountClient, 7>;

} // namespace GCSDK