// src: RTTI (.?AVCRopeKeyframeAlias_move_rope@@ in server.dll);
//      reads frozen server_rope_keyframe.h read-only.
// Reconstructed Source 2 server rope keyframe method (1 RVA / 25 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_rope_nav_obs_ops.h"

using namespace ServerRopeNavObsDetail;

// server.dll:0x932c50 (25 B) - CRopeKeyframeAlias_move_rope::PreThinkUpdate
int32_t CRopeKeyframeAliasOps::PreThinkUpdate() {
    if ((m_RopeFlags & 0x10u) != 0) {
        RopeUpdateThink(this);
    }
    return 0;
}
