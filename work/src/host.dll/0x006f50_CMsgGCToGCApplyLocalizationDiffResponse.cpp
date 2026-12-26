// src: RTTI CMsgGCToGCApplyLocalizationDiffResponse
#include <google/protobuf/stubs/once.h>
#include <google/protobuf/message.h>
#include <google/protobuf/generated_message_util.h>
#include <google/protobuf/metadata.h>
#include <cstddef>

struct IMemAlloc {
    virtual void* Alloc0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
};
__declspec(dllimport) extern IMemAlloc* g_pMemAlloc;

void* operator new(size_t n) { return g_pMemAlloc->Alloc(n); }

void protobuf_InitDefaults_CMsgGCToGCApplyLocalizationDiffResponse();

class CMsgGCToGCApplyLocalizationDiffResponse : public ::google::protobuf::Message {
public:
    CMsgGCToGCApplyLocalizationDiffResponse()
        : ::google::protobuf::Message(), _internal_metadata_(NULL), _has_bits_() {
        if (this != internal_default_instance()) {
            protobuf_InitDefaults_CMsgGCToGCApplyLocalizationDiffResponse();
        }
        SharedCtor();
    }

    static const CMsgGCToGCApplyLocalizationDiffResponse* internal_default_instance();

    void SharedCtor() {
        _cached_size_ = 0;
        success_ = false;
    }

    int GetCachedSize() const { return _cached_size_; }
    ::google::protobuf::Metadata GetMetadata() const { return ::google::protobuf::Metadata(); }

    CMsgGCToGCApplyLocalizationDiffResponse* New() const;

    CMsgGCToGCApplyLocalizationDiffResponse* New(::google::protobuf::Arena*) const {
        return New();
    }

private:
    ::google::protobuf::internal::InternalMetadataWithArena _internal_metadata_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool success_;
};

extern CMsgGCToGCApplyLocalizationDiffResponse _CMsgGCToGCApplyLocalizationDiffResponse_default_instance_;
inline const CMsgGCToGCApplyLocalizationDiffResponse*
CMsgGCToGCApplyLocalizationDiffResponse::internal_default_instance() {
    return &_CMsgGCToGCApplyLocalizationDiffResponse_default_instance_;
}

CMsgGCToGCApplyLocalizationDiffResponse* CMsgGCToGCApplyLocalizationDiffResponse::New() const {
    return new CMsgGCToGCApplyLocalizationDiffResponse;
}
