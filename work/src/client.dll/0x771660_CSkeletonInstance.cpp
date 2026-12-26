#include "source2/skeleton_instance_ops_g14.h"
#include <string.h>

// src: guess - client 0x771660 and server 0x78c130 reset the second mask.
// Slot 12's companion reset (client 0x771610) uses the preceding dword
// and the first mask, 0x30 bytes earlier in CModelState.
void CSkeletonInstanceOps::ResetSecondaryModelMask()
{
    // The schema span includes the two dwords after CNetworkedIKContext (0x50).
    constexpr size_t secondaryState = 0x50 + sizeof(uint32_t);
    static_assert(offsetof(CSkeletonInstance, m_NetworkedIKContext) + secondaryState == 0x464, "secondary state");
    static_assert(offsetof(CSkeletonInstance, m_modelState.m_SecondPose) == 0x1b0, "secondary mask");

    const uint32_t state = 0;
    memcpy(&m_NetworkedIKContext[secondaryState], &state, sizeof(state));
    if (GetModelMaskWords(&m_modelState.m_SecondPose))
        ClearModelMask(&m_modelState.m_SecondPose);
    v13(); // slot 13, reports the changed secondary model mask
}
