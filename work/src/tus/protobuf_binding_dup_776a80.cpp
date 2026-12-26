// src: RTTI (`CProtobufBinding<CNetMessagePB<..., DestroyAllEntitiesToolEvent, ...>>::Clone`);
//      server.dll:0x776a80 (10x 132 B = 1,320 B cross-DLL twin family).
// PROVISIONAL: pasted-def (generated gametoolevents.pb.cc copy ctor inlined pending /GL LTCG link)
// Uses real extracted work/protos/gen/gametoolevents.pb.h + work/protos/tier0_new.h
// with proven reference-parameter local-pointer idiom from work/notes/pb-binding-clone-lever.md.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "gametoolevents.pb.h"

class CNetMessage {
public:
    virtual ~CNetMessage() {}
};

template <typename T>
class CBind_Clone {
public:
    virtual ~CBind_Clone() {}
    T* Clone(const T& s);
};

template <typename T>
T* CBind_Clone<T>::Clone(const T& s) {
    T* p = new T(s);
    return p;
}

inline DestroyAllEntitiesToolEvent::DestroyAllEntitiesToolEvent(const DestroyAllEntitiesToolEvent& from)
    : ::google::protobuf::Message()
    , _internal_metadata_(NULL)
    , _has_bits_(from._has_bits_)
    , _cached_size_(0) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
}

template class CBind_Clone<DestroyAllEntitiesToolEvent>;
