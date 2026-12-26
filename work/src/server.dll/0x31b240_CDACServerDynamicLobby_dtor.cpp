// src: RTTI .?AV?$CProtoBufSharedObject@VCSODACServerDynamicLobby@@$0GG@@GCSDK@@;
//      server.dll:0x31b240 (194 B, 5 chunks) scalar deleting destructor.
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
}} // namespace google::protobuf

struct RepeatedFieldUInt32 {
    struct Rep {
        void* m_pArena;
        uint32_t m_Elements[1];
    };

    int32_t m_nCurrentSize; // +0x00
    int32_t m_nTotalSize;   // +0x04
    Rep* m_pRep;            // +0x08

    ~RepeatedFieldUInt32() {
        if (m_pRep && !m_pRep->m_pArena) {
            size_t nBytes = static_cast<size_t>(m_nTotalSize) * sizeof(uint32_t) + offsetof(Rep, m_Elements);
            operator delete(m_pRep, nBytes);
        }
    }
};
static_assert(sizeof(RepeatedFieldUInt32) == 0x10, "RepeatedFieldUInt32 size");

namespace google { namespace protobuf {
class MessageLite {
public:
    virtual ~MessageLite() {}
};

class Message : public MessageLite {
public:
    ~Message() override {}
};
}} // namespace google::protobuf

class CSODACServerDynamicLobby : public google::protobuf::Message {
public:
    ~CSODACServerDynamicLobby() override {}
    google::protobuf::InternalMetadataWithArenaBase m_InternalMetadata; // +0x08
    uint64_t m_ullLobbyFields10;                                        // +0x10
    RepeatedFieldUInt32 m_vecIds;                                       // +0x18
    uint64_t m_ullLobbyFields28[2];                                     // +0x28..+0x37
};
static_assert(offsetof(CSODACServerDynamicLobby, m_vecIds) == 0x18, "m_vecIds");
static_assert(sizeof(CSODACServerDynamicLobby) == 0x38, "CSODACServerDynamicLobby size");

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

template class CProtoBufSharedObject<CSODACServerDynamicLobby, 0x66>;

} // namespace GCSDK