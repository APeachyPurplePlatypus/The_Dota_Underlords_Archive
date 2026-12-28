// src: RTTI and str of the messages, see include/tool_event_handlers.h (the bodies). The answers of the client to the events of the tools.
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_entity_handle_lookup.h"
#include "../../include/source2/client_info_visibility_box.h"

typedef C_BaseEntity ToolEntity;
const bool IS_CLIENT_MODULE = true;
inline C_BaseEntity* ToolEntityFromHandle(int nHandle) { // guess: name
    return ClientEntityFromHandle(CEntityHandle(static_cast<uint32_t>(nHandle)));
}
#include "include/tool_event_handlers.h"
