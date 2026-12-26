// src: RTTI (`??_7CSceneEntity@@6B@`, `.?AVCBaseEntity@@`, `.?AVCBaseFlex@@`);
//      schema (`work/schemas/server.dll.json`: `CSceneEntity` 0x8e0, `m_iszSceneFile` @ +0x448,
//      `m_iszResumeSceneFile` @ +0x450, `m_OnCompletion` @ +0x558, `m_bCompletedEarly` @ +0x882,
//      `m_bGenerated` @ +0x885, `CBaseFlex::m_flAllowResponsesEndTime` @ +0x820);
//      str (`"AnimGraph Controller event on actor w/ no AnimGraph..\n"`,
//           `"Scene '%s' with two stop point events!\n"`);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log.
// Compiler recipes for individual matches are recorded in data/matches.
// Reconstructed Source 2 CSceneEntity translation unit (sceneentity.cpp).

#include "../../include/source2/server_entities.h"

extern int LOG_CHOREO; // server.dll:0x1286438

class IChoreoEventTiming {
public:
    virtual void TimeSlot0();
    virtual void TimeSlot1();
    virtual float GetDuration(); // slot 2 (+0x10)
};

class CChoreoEvent {
public:
    void* m_pVTable;            // +0x00
    CChoreoScene* m_pScene;     // +0x08
    IChoreoEventTiming m_Timer; // +0x10

    bool HasSceneEventFlag() const; // src: guess - server.dll:0xb05770 reads bit 7 of the event byte at +0x1e1
    const char* GetParameters(); // server.dll:0xb048f0
};
static_assert(offsetof(CChoreoEvent, m_Timer) == 0x10, "CChoreoEvent::m_Timer");

struct CSceneHelpers {
    static void PrecacheSceneFile(const char* pszScene);                                                                               // server.dll:0x6eab60
    static void AddSceneEvent(CBaseFlex* pActor, CChoreoScene* pScene, CChoreoEvent* pEvent, bool bRestoring, bool bFlag);             // server.dll:0x3aeda0
    static void StartSpeakEvent(CBaseFlex* pActor, CChoreoScene* pScene, void* pExtra, CChoreoEvent* pEvent, CSceneEntity* pEntity);   // server.dll:0x7e74d0
    static void SetAnimGraphParam(CBaseFlex* pActor, const char* pszParam);                                                            // server.dll:0x6f5c70
};

// server.dll:0x93bbc0 (89 B)
void CSceneEntity::Precache() {
    BasePrecache();
    if (!m_bGenerated) {
        const char* pszScene = m_iszSceneFile.m_pString;
        if (pszScene) {
            if (m_iszResumeSceneFile.m_pString) {
                CSceneHelpers::PrecacheSceneFile(m_iszResumeSceneFile.m_pString);
                pszScene = m_iszSceneFile.m_pString;
            }
            CSceneHelpers::PrecacheSceneFile(pszScene ? pszScene : "");
        }
    }
}

// server.dll:0x93c350 (178 B)
void CSceneEntity::DispatchStartStopPoint() {
    if (m_bCompletedEarly) {
        if (LoggingSystem_IsChannelEnabled(LOG_CHOREO, LS_ASSERT)) {
            LoggingSystem_Log(LOG_CHOREO, LS_ASSERT, "Scene '%s' with two stop point events!\n",
                              m_iszSceneFile.m_pString ? m_iszSceneFile.m_pString : "");
        }
    } else {
        m_bCompletedEarly = true;
        m_OnCompletion.FireOutput(this, this);
    }
}

// server.dll:0x93c4e0 (31 B)
void CSceneEntity::DispatchStartFireTrigger(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent) {
    CSceneHelpers::AddSceneEvent(pActor, pScene, pEvent, false, false);
}

// server.dll:0x93c690 (30 B)
void CSceneEntity::DispatchStartSpeak(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent, void* pExtra) {
    CSceneHelpers::StartSpeakEvent(pActor, pScene, pExtra, pEvent, this);
}

// server.dll:0x93c6b0 (117 B)
void CSceneEntity::DispatchStartAnimGraphController(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent) {
    (void)pScene;
    if (pActor->IsAnimatingModel()) {
        CSceneHelpers::SetAnimGraphParam(pActor, pEvent->GetParameters());
        return;
    }
    if (LoggingSystem_IsChannelEnabled(LOG_CHOREO, LS_WARNING)) {
        LoggingSystem_Log(LOG_CHOREO, LS_WARNING, "AnimGraph Controller event on actor w/ no AnimGraph..\n");
    }
}

// server.dll:0x93dcf0 (118 B), CSceneEntity vtable slot 235
// src: guess - forward the event flag and the entity's restore state to the actor.
void CSceneEntity::DispatchStartFlaggedEvent(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent) {
    bool bFlag = false;
    if (pEvent->HasSceneEventFlag()) {
        bFlag = true;
    }
    CSceneHelpers::AddSceneEvent(pActor, pScene, pEvent, m_bRestoring, bFlag);
}

// server.dll:0x93dd70 (120 B)
void CSceneEntity::DispatchStartPermitResponses(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent) {
    (void)pScene;
    float flCurTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    pActor->m_flAllowResponsesEndTime = pEvent->m_Timer.GetDuration() + flCurTime;
}

// server.dll:0x9417f0 (73 B)
CBaseFlex* CSceneEntity::FindNamedActor(const char* pszName) {
    CBaseEntity* pEnt = FindNamedEntity(pszName, nullptr, true, false);
    if (pEnt) {
        CBaseFlex* pFlex = dynamic_cast<CBaseFlex*>(pEnt);
        if (pFlex) {
            return pFlex;
        }
    }
    return nullptr;
}
