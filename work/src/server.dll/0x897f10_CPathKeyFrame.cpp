// src: RTTI (.?AVCPathKeyFrame@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_path_keyframe.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPathKeyFrame method (1 RVA / 161 B):
//   Activate (0x897f10, 161 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_path_keyframe.h"

namespace {
// forceinline: CEntityByNameIterator lookup helper inlined into CPathKeyFrame::Activate (server.dll:0x897f10)
__forceinline CBaseEntity* KeyFrame_FindByName(CBaseEntity* pSearchingEnt, const char* pszName) {
    CKeyFrameByNameIterator iter(nullptr, &pszName, pSearchingEnt, nullptr, nullptr, nullptr, 0);
    return iter.Next();
}
} // namespace

// server.dll:0x897f10 (161 B)
void CPathKeyFrame::Activate(int nActivateType) {
    CBaseEntity::Activate(nActivateType);
    CBaseEntity* pEnt = KeyFrame_FindByName(this, m_iNextKey);
    CPathKeyFrame* pNext = dynamic_cast<CPathKeyFrame*>(pEnt);
    m_pNextKey = pNext;
    if (pNext) {
        pNext->m_pPrevKey = this;
    }
    Server_PathKeyFrameLink(this);
}
