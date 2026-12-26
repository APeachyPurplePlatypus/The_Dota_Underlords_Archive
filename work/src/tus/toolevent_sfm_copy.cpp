// src: RTTI (CNetMessagePB<-1, ToolEvent_SFMToolActiveStateChanged, 11, 1, 0>::CProtobufBinding::Copy);
//      disasm server.dll:0x41cc00 (41 B + chained chunks = 159 B total), client.dll:0x2f0a90.
// Uses real extracted work/protos/gen/gametoolevents.pb.h + work/protos/tier0_new.h.

#include <stddef.h>
#include <stdint.h>
#include "gametoolevents.pb.h"

class CNetMessage {
public:
    virtual ~CNetMessage() {}
};

template <typename T>
struct CProtobufBindingCopyOp {
    virtual ~CProtobufBindingCopyOp() {}
    void Copy(const T& src, T& dst);
};

template <typename T>
void CProtobufBindingCopyOp<T>::Copy(const T& src, T& dst) {
    if (&src == &dst)
        return;
    dst.Clear();
    dst.MergeFrom(src);
}

inline void ToolEvent_SFMToolActiveStateChanged::Clear() {
    isactive_ = false;
    _has_bits_.Clear();
    _internal_metadata_.Clear();
}

inline void ToolEvent_SFMToolActiveStateChanged::MergeFrom(
    const ToolEvent_SFMToolActiveStateChanged& from) {
    _internal_metadata_.MergeFrom(from._internal_metadata_);
    if (from.has_isactive()) {
        set_isactive(from.isactive());
    }
}

template class CProtobufBindingCopyOp<ToolEvent_SFMToolActiveStateChanged>;
