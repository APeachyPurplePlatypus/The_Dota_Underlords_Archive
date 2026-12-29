// src: server.dll:0x18eba0 (747 B, 6 chained chunks); file
//      "C:\buildworker\dac_rel_win64\build\src\game\server\dac\dac_attack_records.cpp" line 90,
//      str "CDAC_AttackRecordManager::RemoveRecord", "m_AttackRecords[iVec] == pRecord",
//      "CDAC_AttackRecordManager::RemoveRecord - Tried to remove attack record that does not exist!\n".
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_handle_parts.h"
#include "source2/server_dac_attack_records.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/tier0/dbg.h"
#include "include/fire_modifier_event.h"

void CDAC_AttackRecordManager::RemoveRecord(CDAC_AttackRecord* pRecord)
{
    if (!pRecord)
        return;

    int iVec = UtlVectorFind(m_AttackRecords, pRecord);
    if (iVec == -1)
    {
        Warning("CDAC_AttackRecordManager::RemoveRecord - Tried to remove attack record that does not exist!\n");
        return;
    }

    {
        CModifierParams params;

        const CBaseEntity* pSource = EntityInstanceFromHandle(g_pEntityList, pRecord->m_hSource);
        if (pSource && pSource->m_pEntity)
        {
            const CEntityIdentity* pId = pSource->m_pEntity;
            params.hattacker.m_Index = EntityHandleParts_t(
                EntityHandleEntryIndex(CEntityHandle(pId->m_EHandle)),
                static_cast<int>(pId->m_EHandle >> CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) - static_cast<int>(pId->m_flags & 1u)).m_Index;
        }
        else
        {
            params.hattacker.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
        }

        const CBaseEntity* pTarget = EntityInstanceFromHandle(g_pEntityList, pRecord->m_hTarget);
        if (pTarget && pTarget->m_pEntity)
        {
            const CEntityIdentity* pId = pTarget->m_pEntity;
            params.htarget.m_Index = EntityHandleParts_t(
                EntityHandleEntryIndex(CEntityHandle(pId->m_EHandle)),
                static_cast<int>(pId->m_EHandle >> CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS) - static_cast<int>(pId->m_flags & 1u)).m_Index;
        }
        else
        {
            params.htarget.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
        }

        params.iRecord = pRecord->m_iRecord;
        FireModifierEvent(MODIFIER_EVENT_ON_ATTACK_RECORD_DESTROY, params);
    }

    AssertAt(m_AttackRecords[iVec] == pRecord,
             "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\dac_attack_records.cpp", 90);
    UtlVectorRemove(m_AttackRecords, iVec);
    delete pRecord;
}
