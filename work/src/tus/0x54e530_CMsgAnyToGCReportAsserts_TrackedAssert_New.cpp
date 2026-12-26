// src: RTTI - server.dll vftable 0xe96db8, slot 3.
// src: schema - dac_gcmessages_common.proto, CMsgAnyToGCReportAsserts.TrackedAssert.
// Callback 0x54fca0 constructs and registers the default instance at 0x1264d30.
#include "pb_tier0_new.h"
#include "../../protos/gen/dac_gcmessages_common.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
void InitDefaultsCMsgAnyToGCReportAsserts_TrackedAssert() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgAnyToGCReportAsserts_TrackedAssertImpl);
}
}

CMsgAnyToGCReportAsserts_TrackedAssert::CMsgAnyToGCReportAsserts_TrackedAssert()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fcommon_2eproto::InitDefaultsCMsgAnyToGCReportAsserts_TrackedAssert();

    _cached_size_ = 0;
    const auto* empty = &google::protobuf::internal::GetEmptyStringAlreadyInited();
    filename_.UnsafeSetDefault(empty);
    sample_msg_.UnsafeSetDefault(empty);
    sample_stack_.UnsafeSetDefault(empty);
    function_name_.UnsafeSetDefault(empty);
    condition_.UnsafeSetDefault(empty);
    ::memset(&line_number_, 0, sizeof(line_number_) + sizeof(times_fired_));
}

CMsgAnyToGCReportAsserts_TrackedAssert*
CMsgAnyToGCReportAsserts_TrackedAssert::New(google::protobuf::Arena* arena) const {
    auto* report = new CMsgAnyToGCReportAsserts_TrackedAssert;
    if (arena)
        arena->Own(report);
    return report;
}
