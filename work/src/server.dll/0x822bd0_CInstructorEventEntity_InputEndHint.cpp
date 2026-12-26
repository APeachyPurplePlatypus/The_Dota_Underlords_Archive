// src: schema CInstructorEventEntity, datadesc "InputEndHint" / "EndHint" at server.dll:0x82273d-0x822759.
#include "../../include/source2/server_instructor_event_entity.h"

void CInstructorEventEntity::InputEndHint(inputdata_t& inputdata)
{
    IHintGameEvent* event = g_pHintGameEventManager->CreateEvent(
        "instructor_close_lesson", false, &g_nCloseLessonEventCookie);
    if (!event)
        return;

    SetEventUserID(event, inputdata);
    const char* name = m_iszName.m_pString;
    event->SetString("hint_name", name ? name : "");
    int32_t entIndex;
    QueryEntIndex(&entIndex);
    event->SetInt("hint_entindex", entIndex);
    g_pHintGameEventManager->FireEvent(event, false);
}
