// src: RTTI - CDevtestHierarchy, server.dll:0x380900 (slot 257)
#include "include/w31_entity_io_handlers.h"
#include "source2/server_devtest.h"

// src: guess - clear entity flag bit 27 and report the transition even if already clear.
void CDevtestHierarchy::AnimSlot257() {
    const uint32_t oldFlags = m_fFlags;
    const uint32_t newFlags = oldFlags & ~(1u << 27);
    if (oldFlags != newFlags) {
        NetworkStateChanged(offsetof(CBaseEntity, m_fFlags), -1, ChangeAccessorFieldPathIndex_t());
        m_fFlags = newFlags;
    }
    ServerEntityIOHandlersDetail::TriggerBrushOnFlagsChanged(this, oldFlags, m_fFlags);
}
