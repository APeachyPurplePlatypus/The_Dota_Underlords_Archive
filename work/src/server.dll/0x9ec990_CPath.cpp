// src: RTTI (.?AVCPathData@@, .?AVCPath@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x9ec990, 0xa30e50 via work/include/source2/server_nav_path.h).
// Reconstructed Source 2 server CPathData / CPath methods (2 RVAs / 88 B):
//   CPathData::scalar_deleting_dtor (0x9ec990, 43 B), CPath::ValidateOrInvalidate (0xa30e50, 45 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_nav_path.h"

// server.dll:0x9ec990 (scalar deleting dtor, 43 B)
CPathData::~CPathData() = default;

// server.dll:0xa30e50 (45 B)
bool CPath::ValidateOrInvalidate(bool bBypassCheck) {
    if (!bBypassCheck) {
        if (!m_bHasGoal || m_nPathState != 3) {
            Invalidate();
            return false;
        }
    }
    return true;
}
