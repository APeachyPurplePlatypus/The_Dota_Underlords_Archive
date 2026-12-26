// src: guess - Record entity handle into CEntity2SaveRestore vector (server.dll:0x729990, client.dll:0x6ee0a0)
#include <cstdint>
#include "source2/entity_common.h"
#include "source2/tier1/utlvector.h"

static CEntityHandle RefEHandleOf(const CEntityInstance* pEnt) {
    CEntityIdentity* pId = pEnt->m_pEntity;
    if (pId) {
        uint32_t nHandle = pId->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                          static_cast<int32_t>(pId->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        return CBaseHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
    }
    return CBaseHandle();
}

class CEntity2SaveRestoreHost {
public:
    uint64_t m_headerSlot;
    CUtlVector<CEntityHandle> m_vecHandles;

    void RecordEntity(CEntityInstance* pEnt) {
        if (pEnt) {
            CEntityHandle h = RefEHandleOf(pEnt);
            m_vecHandles.AddToTail(h);
        }
    }
};

void ForceRecordEntity(CEntity2SaveRestoreHost* p, CEntityInstance* pEnt) { p->RecordEntity(pEnt); }
