// src: RTTI (.?AV?$CUIEvent1@AEBUMatchStateTransition@@@panorama@@ in client.dll);
//      disasm client.dll:0x0870c0 (43 B, ??_G, sizeof == 0x30, Track B legacy src=None rebind);
//      reads frozen source2/panorama_event.h read-only.
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_event.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

struct MatchStateTransition {
    uint64_t m_nFromState;
    uint64_t m_nToState;
    uint64_t m_nReason;
};
static_assert(sizeof(MatchStateTransition) == 0x18, "MatchStateTransition size");

namespace panorama {
template <>
struct CUIEventArgTraits<const MatchStateTransition&> {
    using StorageType = MatchStateTransition;
    static const MatchStateTransition& ToArg(const MatchStateTransition& v) { return v; }
    static const MatchStateTransition& ToInit(const MatchStateTransition& v) { return v; }
    static void Clear(MatchStateTransition&) {}
};
} // namespace panorama

static_assert(sizeof(panorama::CUIEvent1<const MatchStateTransition&>) == 0x30, "CUIEvent1<const MatchStateTransition&> size");

template class panorama::CUIEvent1<const MatchStateTransition&>;
