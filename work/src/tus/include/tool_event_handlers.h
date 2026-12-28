#pragma once
// The answers of the game to the events of the tools (work/protos/gametoolevents.proto); the same text in both modules.
// src: RTTI .?AVToolEvent_GetEntityInputs@@, .?AVToolEvent_GetEntityInputsResult@@; registered at server.dll:0x75cff0 and 0x75d7c0
// The including source supplies: ToolEntity (the entity class of its module), IS_CLIENT_MODULE and ToolEntityFromHandle.
#include "../../../include/source2/entity_class_init.h"
#include "gametoolevents.pb.h"

// The inputs of the entity's class (server.dll:0xb32cf0) and of its script component. guess: name, after this callee
void CEntityIdentity_GetAllInputs(const CEntityIdentity* pIdentity, CUtlVector<const char*>& vecOut); // src: server.dll:0xb15600, client.dll:0xa6a7f0

class CToolGameEventHandler { // guess: name, as in server.dll:0x75e170
public:
    // Returns 0 when the other module has to answer. guess: name
    int OnGetEntityInputs(const ToolEvent_GetEntityInputs& msg, ToolEvent_GetEntityInputsResult& result);
};

// server.dll:0x75e240, client.dll:0x738520 (624 B)
int CToolGameEventHandler::OnGetEntityInputs(const ToolEvent_GetEntityInputs& msg, ToolEvent_GetEntityInputsResult& result) {
    if (msg.clientsideentity() != IS_CLIENT_MODULE)
        return 0;

    ToolEntity* pEntity = ToolEntityFromHandle(msg.ehandle());
    if (!pEntity) {
        result.clear_input_list();
        return 1;
    }

    CUtlVector<const char*> inputs;
    CEntityIdentity_GetAllInputs(pEntity->m_pEntity, inputs);
    int nInputs = inputs.Count();
    for (int i = 0; i < nInputs; i++)
        result.add_input_list(inputs[i]);
    return 1;
}
