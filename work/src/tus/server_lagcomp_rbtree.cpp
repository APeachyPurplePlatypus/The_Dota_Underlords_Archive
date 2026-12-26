// src: RTTI (.?AVCLagCompensationManager@@ in server.dll, vtable 0xf5e030/0xf5dff0);
//      str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`.
// Authentic /GL LTCG unity group (COMMON.md LTCG rules 1-5):
//   - server.dll:0x8f74f0 (235 B) CLagCompensationManager::AddAdditionalEntity (sole shipped caller of 0x907170)
//   - server.dll:0x907170 (378 B) CUtlRBTree<CBaseHandle, uint16_t>::Insert(const CBaseHandle&, int nMode = 0)
// Under /GL + /LTCG, MSVC constant-propagates nMode = 0 from AddAdditionalEntity into Insert,
// omitting the third argument at the call site and producing the shipped [r14+rax+2] SIB and push rdi prologue.

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_lag_compensation.h"
#include "include/utlrbtree_insert_mode.h"

namespace {
inline CBaseHandle LagComp_GetRefEHandle(CBaseEntity* pEntity) {
    if (pEntity && pEntity->m_pEntity) {
        CEntityIdentity* pId = pEntity->m_pEntity;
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
} // namespace

// server.dll:0x8f74f0 (235 B)
void CLagCompensationManager::AddAdditionalEntity(CBaseEntity* pEntity) {
    CBaseHandle hEntity = LagComp_GetRefEHandle(pEntity);
    if (m_AdditionalEnts.Find(hEntity) == CUtlRBTree<CBaseHandle, uint16_t>::InvalidIndex()) {
        static_cast<CUtlRBTreeInsertable<CBaseHandle, uint16_t>&>(m_AdditionalEnts).Insert(hEntity, 0);
    }
}
