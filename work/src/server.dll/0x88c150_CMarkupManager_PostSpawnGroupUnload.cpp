// src: RTTI - server.dll:0x88c150, CMarkupManager slot 17.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/markup_group.h"

void CMarkupManager::PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t&)
{
    if (--m_nFramesRemaining > 0)
        return;

    constexpr GroupHandle_t invalidGroup = UINT32_MAX;
    for (GroupHandle_t handle = FirstGroup(); handle != invalidGroup; handle = NextGroup(handle))
        delete m_Groups[handle].m_pGroup;

    ClearMarkupGroupTable(&m_GroupIndex);
}
