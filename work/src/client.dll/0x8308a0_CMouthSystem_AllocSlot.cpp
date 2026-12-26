// src: RTTI (.?AVCMouthSystem@@ in client.dll, inherits CUtlSlot at +0x00), neighbor 0x830a00;
//      client.dll:0x8308a0 (346 B, 4ch): CMouthSystem::AllocSlot(CEntityHandle) (guess: method name).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlsignalslot.h"
#include "source2/tier1/utlvector.h"

// src: public Source 2 SDK basehandle.h (4 B entity handle; INVALID_EHANDLE_INDEX == 0xFFFFFFFF)
struct CEntityHandle {
    uint32_t m_Index = 0xFFFFFFFFu;
    bool IsValid() const { return m_Index != 0xFFFFFFFFu; }
};
static_assert(sizeof(CEntityHandle) == 4, "CEntityHandle size");

// src: guess - 16 B mouth slot entry stored in CMouthSystem::m_vecEntries (client.dll:0x8308a0, 0x830a00)
struct CMouthEntry {
    CEntityHandle m_hEntity;  // +0x00
    int32_t m_nNextFree = -1; // +0x04
    int32_t m_nData = 0;      // +0x08
    bool m_bActive = false;   // +0x0c
};
static_assert(sizeof(CMouthEntry) == 0x10, "CMouthEntry size");

class CMouthSystem : public CUtlSlot {
public:
    uint16_t AllocSlot(CEntityHandle hEntity);

    CUtlVector<CMouthEntry> m_vecEntries; // +0x38
    int32_t m_nFreeHead;                  // +0x50
};
static_assert(offsetof(CMouthSystem, m_vecEntries) == 0x38, "m_vecEntries offset");
static_assert(offsetof(CMouthSystem, m_nFreeHead) == 0x50, "m_nFreeHead offset");

// src: RTTI (.?AVCMouthSystem@@); client.dll:0x8308a0 (346 B, 4ch)
uint16_t CMouthSystem::AllocSlot(CEntityHandle hEntity) {
    if (!hEntity.IsValid())
        return 0;

    int32_t nIndex;
    if (m_nFreeHead >= 0) {
        nIndex = m_nFreeHead;
        m_nFreeHead = m_vecEntries[nIndex].m_nNextFree;
    } else {
        nIndex = m_vecEntries.AddToTail();
    }

    CMouthEntry& entry = m_vecEntries[nIndex];
    entry = CMouthEntry();
    entry.m_hEntity = hEntity;
    return static_cast<uint16_t>(nIndex + 1);
}
