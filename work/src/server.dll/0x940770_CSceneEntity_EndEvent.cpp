#include "source2/server_entities.h"
#include "source2/choreo_scene.h"
#include "source2/tier1/utlsymbol.h"

// src: RTTI - CSceneEntity, IChoreoEventCallback slot 1 (server.dll:0x940770)
void CSceneEntity::EndEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event)
{
    if (!V_stricmp_fast(event->GetName(), "NULL"))
        return;

    CBaseFlex* actor = nullptr;
    if (CChoreoActor* choreoActor = event->GetActor())
        actor = FindNamedActor(choreoActor);

    ScenePrintf("%s : %8.2f:  finish %s [%s]\n", m_iszSceneFile.String(), currenttime,
                event->GetDescription().Get(), CChoreoEvent::NameForType(event->GetType()));

    switch (event->GetType())
    {
    case CChoreoEvent::EXPRESSION:
        if (actor && !m_bMultiplayer)
            DispatchEndExpression(scene, actor, event);
        break;

    case CChoreoEvent::SPEAK:
        if (actor)
            DispatchStartFlaggedEvent(scene, actor, event);
        break;

    case CChoreoEvent::FLEXANIMATION:
        if (actor && !m_bMultiplayer)
            DispatchEndFlexAnimation(scene, actor, event);
        break;

    case CChoreoEvent::LOOKAT:
        if (actor && !m_bMultiplayer)
            DispatchEndLookAt(scene, actor, event);
        break;

    case CChoreoEvent::GESTURE:
        if (actor)
            DispatchEndGesture(scene, actor, event);
        break;

    case CChoreoEvent::GENERIC:
        if (event->GetParameters())
        {
            const char* parameters = event->GetParameters();
            if (!_V_strncmp(parameters, "debugtext", sizeof("debugtext") - 1))
                break;
        }
        if (actor)
            DispatchEndGeneric(scene, actor, event);
        break;

    case CChoreoEvent::SEQUENCE:
        if (actor)
            DispatchEndSequence(scene, actor, event);
        break;

    case CChoreoEvent::FACE:
        if (actor && !m_bMultiplayer)
            DispatchEndFace(scene, actor, event);
        break;

    case CChoreoEvent::MOVETO:
        if (actor && !m_bMultiplayer)
            DispatchEndMoveTo(scene, actor, event);
        break;

    case CChoreoEvent::SUBSCENE:
        if (!m_bMultiplayer)
        {
            if (CChoreoScene* subScene = event->GetSubScene())
                subScene->ResetSimulation();
        }
        break;

    case CChoreoEvent::INTERRUPT:
        if (!m_bMultiplayer)
            DispatchEndInterrupt(scene, event);
        break;

    case CChoreoEvent::PERMITRESPONSES:
        if (!m_bMultiplayer)
            DispatchEndPermitResponses(scene, actor, event);
        break;

    case CChoreoEvent::ANIMGRAPHCONTROLLER:
        if (actor)
            DispatchEndAnimGraphController(scene, actor, event);
        break;
    }
}
