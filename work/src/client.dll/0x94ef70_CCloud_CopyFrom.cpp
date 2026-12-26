// src: RTTI (.?AVCCloud_UserFile@@, .?AVCCloud_GetFileDetails_Response@@);
//      disasm client.dll:0x94ef70 (218 B), client.dll:0x94f6a0 (263 B).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stdint.h>
#include <string.h>
#include <string>

namespace google {
namespace protobuf {

class Message {
public:
    virtual ~Message() = default;
    virtual void Clear() = 0;
    virtual void CopyFrom(const Message& from) = 0;
};

namespace internal {

extern void ClearUnknownFieldsSlow(void* pUnknown); // src: client.dll:0x9cb140

struct InternalMetadataWithArenaBase {
    uintptr_t m_Ptr;
    InternalMetadataWithArenaBase() : m_Ptr(0) {}
    inline bool HaveUnknownFields() const { return (m_Ptr & 1u) != 0; }
    inline void Clear() {
        if (HaveUnknownFields()) {
            void** ppContainer = reinterpret_cast<void**>(m_Ptr & ~static_cast<uintptr_t>(1));
            if (*ppContainer != nullptr) {
                ClearUnknownFieldsSlow(ppContainer);
            }
        }
    }
};

struct ArenaStringPtr {
    std::string* m_pPtr;
    inline void ClearToEmptyNoArena() {
        m_pPtr->clear();
    }
};

struct ReflectionOps {
    static void Merge(const Message& from, Message* to); // src: client.dll:0x9c8930
};

template <typename T>
inline T* DynamicCastToGenerated(const Message* from) {
    return dynamic_cast<T*>(from);
}

} // namespace internal
} // namespace protobuf
} // namespace google

class CCloud_UserFile : public google::protobuf::Message {
public:
    ~CCloud_UserFile() override = default;
    void Clear() override;
    void CopyFrom(const google::protobuf::Message& from) override;
    void MergeFrom(const CCloud_UserFile& from); // src: client.dll:0x94ee30

    google::protobuf::internal::InternalMetadataWithArenaBase m_InternalMetadata; // +0x08
    uint32_t m_HasBits[1];                                                        // +0x10
    uint32_t m_nCachedSize;                                                       // +0x14
    google::protobuf::internal::ArenaStringPtr m_Filename;                        // +0x18 (bit 0)
    google::protobuf::internal::ArenaStringPtr m_Url;                             // +0x20 (bit 1)
    uint64_t m_unFileSize;                                                        // +0x28 (bits 2..6: 32 B)
    uint64_t m_unTimestamp;                                                       // +0x30
    uint64_t m_unHContent;                                                        // +0x38
    uint64_t m_unSteamIdCreator;                                                  // +0x40
};
static_assert(sizeof(CCloud_UserFile) == 0x48, "CCloud_UserFile size");

inline void CCloud_UserFile::Clear() {
    uint32_t cached_has_bits = m_HasBits[0];
    if (cached_has_bits & 0x00000003u) {
        if (cached_has_bits & 0x00000001u) {
            m_Filename.ClearToEmptyNoArena();
        }
        if (cached_has_bits & 0x00000002u) {
            m_Url.ClearToEmptyNoArena();
        }
    }
    if (cached_has_bits & 0x0000007cu) {
        memset(&m_unFileSize, 0, static_cast<size_t>(
            reinterpret_cast<char*>(&m_unSteamIdCreator) -
            reinterpret_cast<char*>(&m_unFileSize)) + sizeof(m_unSteamIdCreator));
    }
    memset(m_HasBits, 0, sizeof(m_HasBits));
    m_InternalMetadata.Clear();
}

// client.dll:0x94ef70 (218 B)
void CCloud_UserFile::CopyFrom(const google::protobuf::Message& from) {
    if (&from == this) {
        return;
    }
    CCloud_UserFile::Clear();
    const CCloud_UserFile* source = google::protobuf::internal::DynamicCastToGenerated<const CCloud_UserFile>(&from);
    if (source == nullptr) {
        google::protobuf::internal::ReflectionOps::Merge(from, this);
    } else {
        MergeFrom(*source);
    }
}

class CCloud_GetFileDetails_Response : public google::protobuf::Message {
public:
    ~CCloud_GetFileDetails_Response() override = default;
    void Clear() override;
    void CopyFrom(const google::protobuf::Message& from) override;
    void MergeFrom(const CCloud_GetFileDetails_Response& from); // src: client.dll:0x94f4a0

    google::protobuf::internal::InternalMetadataWithArenaBase m_InternalMetadata; // +0x08
    uint32_t m_HasBits[1];                                                        // +0x10
    uint32_t m_nCachedSize;                                                       // +0x14
    CCloud_UserFile* m_pDetails;                                                  // +0x18 (bit 0)
};
static_assert(sizeof(CCloud_GetFileDetails_Response) == 0x20, "CCloud_GetFileDetails_Response size");

inline void CCloud_GetFileDetails_Response::Clear() {
    if (m_HasBits[0] & 0x00000001u) {
        m_pDetails->CCloud_UserFile::Clear();
    }
    memset(m_HasBits, 0, sizeof(m_HasBits));
    m_InternalMetadata.Clear();
}

// client.dll:0x94f6a0 (263 B)
void CCloud_GetFileDetails_Response::CopyFrom(const google::protobuf::Message& from) {
    if (&from == this) {
        return;
    }
    CCloud_GetFileDetails_Response::Clear();
    const CCloud_GetFileDetails_Response* source =
        google::protobuf::internal::DynamicCastToGenerated<const CCloud_GetFileDetails_Response>(&from);
    if (source == nullptr) {
        google::protobuf::internal::ReflectionOps::Merge(from, this);
    } else {
        MergeFrom(*source);
    }
}
