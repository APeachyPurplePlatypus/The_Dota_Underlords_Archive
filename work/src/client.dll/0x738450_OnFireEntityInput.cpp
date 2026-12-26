// src: guess - tool event callback registered at client.dll:0x737b7c and 0x73807f.
// src: proto - gametoolevents.proto, ToolEvent_FireEntityInput.
#include "gametoolevents.pb.h"
#include "source2/variant.h"
#include "include/w193_entity_lookup.h"

// src: guess - 0xa668f0 interns the input name and forwards it to the entity identity.
bool EntityAcceptInput(CEntityInstance* entity, const char* name, CEntityInstance* activator,
                       CEntityInstance* caller, CVariant* value, int outputID);

class CToolGameEventHandler {
public:
    void OnFireEntityInput(const ToolEvent_FireEntityInput& msg);
};

void CToolGameEventHandler::OnFireEntityInput(const ToolEvent_FireEntityInput& msg)
{
    if (msg.clientsideentity() != true)
        return;

    CBaseHandle handle(static_cast<uint32_t>(msg.ehandle()));
    C_BaseEntity* entity = EntityFromHandle(handle);
    if (!entity)
        return;

    CVariant value(msg.input_param().c_str());
    EntityAcceptInput(entity, msg.input_name().c_str(), entity, entity, &value, -1);
}
