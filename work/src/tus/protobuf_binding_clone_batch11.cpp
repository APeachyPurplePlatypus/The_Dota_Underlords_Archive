// src: RTTI (`CProtobufBinding<CNetMessagePB<...>>::Clone`); Batch 11 cross-DLL twin sweep.
// PROVISIONAL: pasted-def (generated *.pb.cc copy ctors inlined pending /GL LTCG link)
// Uses real extracted work/protos/gen/*.pb.h + work/protos/tier0_new.h
// with proven reference-parameter local-pointer idiom from work/notes/pb-binding-clone-lever.md.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "networkbasetypes.pb.h"
#include "te.pb.h"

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

inline CMsgTEEffectDispatch::CMsgTEEffectDispatch(const CMsgTEEffectDispatch& from)
  : ::google::protobuf::Message(),
      _internal_metadata_(NULL),
      _has_bits_(from._has_bits_),
      _cached_size_(0) {
  _internal_metadata_.MergeFrom(from._internal_metadata_);
  if (from.has_effectdata()) {
    effectdata_ = new ::CMsgEffectData(*from.effectdata_);
  } else {
    effectdata_ = NULL;
  }
}

template class CBind_Clone<CMsgTEEffectDispatch>;
