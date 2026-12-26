#pragma once
// src: RTTI (.?AVCRopeKeyframeAlias_move_rope@@ in server.dll);
//      reads frozen server_rope_keyframe.h read-only.
// Standalone Source 2 server rope keyframe operations header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_rope_keyframe.h"

namespace ServerRopeNavObsDetail {

void RopeUpdateThink(CRopeKeyframe* pSelf); // src: server.dll:0x932940

} // namespace ServerRopeNavObsDetail

class CRopeKeyframeAliasOps : public CRopeKeyframeAlias_move_rope {
public:
    int32_t PreThinkUpdate(); // server.dll:0x932c50 (25 B)
};
static_assert(sizeof(CRopeKeyframeAliasOps) == sizeof(CRopeKeyframeAlias_move_rope), "CRopeKeyframeAliasOps size");
