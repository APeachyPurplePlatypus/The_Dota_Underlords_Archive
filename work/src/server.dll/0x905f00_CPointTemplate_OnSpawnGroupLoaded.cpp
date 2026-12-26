// src: RTTI (.?AVCPointTemplate@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_template.h);
//      callees (server.dll:0x770270 CUtlVector::InsertMultipleBefore, server.dll:0xb34c20 CEntityIOOutput::FireOutputInternal, server.dll:0x905ff0 CPointTemplate::ScriptGetSpawnedEntities);
//      global (server.dll:0x125e668 g_pScriptVM).
// src: guess - CPointTemplateSpawnNotify::OnSpawnGroupLoaded (server.dll:0x905f00, 239 B)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_point_template.h"
#include "source2/vscript/script_scope.h"

extern void InsertMultipleEntityHandlesBefore(CUtlVectorRaw* pDst, int nBefore, int nCount, const void* pSrc); // src: server.dll:0x770270

class CPointTemplateSpawnNotify : public CPointTemplate {
public:
    void OnSpawnGroupLoaded(uint32_t hSpawnGroup, const CUtlVectorRaw* pSpawnedEntities);
};

static inline ScriptStatus_t CallScriptFunction1(
    IScriptVM* pVM,
    HSCRIPT hFunction,
    HSCRIPT hScope,
    bool bWait,
    CVariant* pReturn,
    HSCRIPT arg1) {
    CVariant args[1];
    AssignVariant(args[0], arg1);
    return pVM->ExecuteFunction(hFunction, args, 1, pReturn, hScope, bWait);
}

void CPointTemplateSpawnNotify::OnSpawnGroupLoaded(uint32_t hSpawnGroup, const CUtlVectorRaw* pSpawnedEntities) {
    (void)hSpawnGroup;
    InsertMultipleEntityHandlesBefore(
        &m_SpawnedEntityHandles,
        m_SpawnedEntityHandles.m_Size,
        pSpawnedEntities->m_Size,
        pSpawnedEntities->m_Memory.m_pMemory);
    m_pOutputOnSpawned.FireOutput(this, this);
    if (m_ScriptSpawnCallback && m_ScriptCallbackScope) {
        CallScriptFunction1(
            g_pScriptVM,
            reinterpret_cast<HSCRIPT>(m_ScriptSpawnCallback),
            reinterpret_cast<HSCRIPT>(m_ScriptCallbackScope),
            true,
            nullptr,
            ScriptGetSpawnedEntities());
    }
}
