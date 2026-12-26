// src: public Source SDK game/shared/baseentity_shared.cpp (RegisterThinkContext); RunScriptThink runs the script function of a think context
#include <string.h>
#include "source2/server_entities.h"
#include "source2/variant.h"
#include "source2/vscript/script_scope.h"

#define NO_THINK_CONTEXT (-1)

inline int CBaseEntity::GetIndexForThinkContext(CUtlStringToken nContext) const {
    for (int i = 0; i < m_aThinkFunctions.Count(); i++) {
        // The public SDK CUtlStringToken::operator== compares the other token first
        if (nContext.m_nHashCode == m_aThinkFunctions[i].m_nContext.m_nHashCode)
            return i;
    }
    return NO_THINK_CONTEXT;
}

// server.dll:0x3a56c0 (388 B)
int CBaseEntity::RegisterThinkContext(CUtlStringToken nContext) {
    int iIndex = GetIndexForThinkContext(nContext);
    if (iIndex != NO_THINK_CONTEXT)
        return iIndex;

    thinkfunc_t sNewFunc;
    memset(&sNewFunc, 0, sizeof(sNewFunc));
    sNewFunc.m_nNextThinkTick = 0;
    sNewFunc.m_nContext = nContext;
    return m_aThinkFunctions.AddToTail(sNewFunc);
}

void CEntityInstance_AttachScriptInstance(CEntityInstance* pEnt, void* pArg); // server.dll:0xb18510

inline HSCRIPT GetScriptInstance(CEntityInstance* pEntity) {
    if (!pEntity->m_pEntity->m_nReserved28)
        CEntityInstance_AttachScriptInstance(pEntity, nullptr);
    return reinterpret_cast<HSCRIPT>(pEntity->m_pEntity->m_nReserved28);
}

bool VariantToFloat(const CVariant* pValue, float* pflResult); // server.dll:0x3c2130
extern ConVar sv_script_think_interval;                         // server.dll:0x1277000

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// Seconds until the next call that a think function returned: nothing, a string or false stops the thinking, true keeps the
// default interval. guess: name
inline float ScriptThinkInterval(CVariant& value) {
    float flInterval = -1.0f;
    if (value.m_type == FIELD_VOID)
        return -1.0f;
    if (value.m_type == FIELD_BOOLEAN) {
        if (value.m_bValue == false)
            return -1.0f;
        if (value.m_bValue == true)
            return sv_script_think_interval.GetFloat();
    } else if (value.m_type == FIELD_CSTRING || value.m_type == FIELD_STRING) {
        return -1.0f;
    }
    if (!VariantToFloat(&value, &flInterval))
        value.SetFloat(-1.0f);
    return flInterval;
}

// server.dll:0x3a5da0 (642 B)
void CBaseEntity::RunScriptThink(int nContextIndex) {
    HSCRIPT hFn = m_aThinkFunctions[nContextIndex].m_hFn;
    CUtlStringToken nContext = m_aThinkFunctions[nContextIndex].m_nContext;
    if (!hFn) {
        SetThink(nullptr, 0.0f, nContext, nullptr);
        return;
    }

    CVariant arg;
    AssignVariant(arg, GetScriptInstance(this));
    CVariant result;
    if (g_pScriptVM->ExecuteFunction(hFn, &arg, 1, &result, nullptr, true) != SCRIPT_DONE) {
        SetThink(nullptr, 0.0f, nContext, nullptr);
        return;
    }

    float flInterval = ScriptThinkInterval(result);
    if (flInterval >= 0.0f)
        SetThink(&CBaseEntity::ScriptThink, CurTime() + flInterval, nContext, hFn);
    else
        SetThink(nullptr, 0.0f, nContext, nullptr);
}
