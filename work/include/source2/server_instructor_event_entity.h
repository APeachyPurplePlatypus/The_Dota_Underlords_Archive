#pragma once
// src: schema server.dll CInstructorEventEntity, base CPointEntity.
#include "server_env_instructor_hint.h"

extern uint32_t g_nStartLessonEventCookie; // src: server.dll:0x12b571c
extern uint32_t g_nCloseLessonEventCookie; // src: server.dll:0x12b5718

class CInstructorEventEntity : public CPointEntity {
public:
    void InputShowHint(inputdata_t& inputdata); // server.dll:0x822a90
    void InputEndHint(inputdata_t& inputdata); // src: str "InputEndHint" at server.dll:0x82273d

    CUtlSymbolLarge m_iszName;
    CUtlSymbolLarge m_iszHintTargetEntity;
    CHandle<CBasePlayer> m_hTargetPlayer; // src: guess - player handle resolved at 0x822d20

private:
    // src: guess - server.dll:0x822d10 sets "userid" from the target player or activator.
    void SetEventUserID(IHintGameEvent* event, inputdata_t& inputdata);
};
static_assert(offsetof(CInstructorEventEntity, m_iszName) == 0x440, "CInstructorEventEntity m_iszName");
static_assert(offsetof(CInstructorEventEntity, m_hTargetPlayer) == 0x450, "CInstructorEventEntity m_hTargetPlayer");
static_assert(sizeof(CInstructorEventEntity) == 0x458, "CInstructorEventEntity size");
